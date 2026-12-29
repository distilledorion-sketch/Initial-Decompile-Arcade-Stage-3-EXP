// IDAS_PC: see idas_scene.h
#include <array>
#include <unordered_set>
#include "idas_scene.h"
#include <xxhash.h>
#include <cmath>
#include <algorithm>

IdasRecorder idasRecorder;
std::recursive_mutex idasGpu;
std::atomic<int> idasWanted{0};
bool idasThreaded;
std::mutex idasReadyLock;
std::condition_variable idasReadyNew;
std::shared_ptr<IdasScene> idasReady;
double idasStepTime, idasAt = 1;
long idasStep;

enum { Vs, Ps, Layout, Vb, Blend, Depth, Raster, VsCb, PsCb, Srv, Smp, Topology, Viewport, Scissor, DrawI, DrawN, Targets, ClearColor, ClearDepth };

IdasScene::~IdasScene()
{
	for (IUnknown *p : refs)
		p->Release();
}

// ---- Recording ------------------------------------------------------------------------------------------------------------------------------------

void IdasRecorder::unused(const char *what)
{
	ERROR_LOG(RENDERER, "The recorder does not know %s", what);
	verify(false);
}

void IdasRecorder::begin(ID3D11Device *device, const rend_context& ctx)
{
	this->device = device;
	this->ctx = &ctx;
	LARGE_INTEGER n0;
	QueryPerformanceCounter(&n0);
	began = n0.QuadPart;
	if (scene)
		scene.reset();
	scene = std::make_shared<IdasScene>();
	scene->ops.reserve(8192);
	scene->refs.reserve(1024);
	scene->polys.reserve(2048);
	scene->polys.emplace_back();
	memset(&scene->polys[0], 0, sizeof(IdasPoly));
	scene->mats = ctx.matrices;
	const size_t n = ctx.matrices.size();
	scene->keys.assign(n, 0);
	scene->weight.assign(n, 0);
	now = 0;
	partOf.assign(ctx.verts.size(), ~0u);
	volumePartOf.assign(ctx.modtrig.size() * 3, ~0u);
	index.clear();
	extra.clear();
	twins.clear();
	known.clear();
	joins = false;
	written.clear();
	if (constants.size() > 3000)
		constants.clear();	// scenes hold on to what they use
	memset(&want, 0, sizeof(want));
	memset(&have, 0, sizeof(have));
}

void IdasRecorder::forget()
{
	constants.clear();
	written.clear();
	scene.reset();
}

IdasOp& IdasRecorder::op(int kind, int slot, void *p)
{
	joins = false;
	scene->ops.push_back({ (u8)kind, (u8)slot, 0, 0, 0, 0, p, nullptr });
	return scene->ops.back();
}

u32 IdasRecorder::keep(const void *p, size_t n)
{
	const u32 at = (u32)scene->data.size();
	scene->data.insert(scene->data.end(), (const u8 *)p, (const u8 *)p + n);
	return at;
}

ID3D11Buffer *IdasRecorder::real(ID3D11Buffer *b)
{
	if (b == nullptr)
		return nullptr;
	auto it = written.find(b);
	return it == written.end() ? b : it->second;
}

HRESULT IdasRecorder::Map(ID3D11Resource *r, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE *m)
{
	D3D11_BUFFER_DESC desc;
	((ID3D11Buffer *)r)->GetDesc(&desc);
	scratch.assign(desc.ByteWidth, 0);
	m->pData = scratch.data();
	m->RowPitch = m->DepthPitch = desc.ByteWidth;
	return S_OK;
}

void IdasRecorder::Unmap(ID3D11Resource *r, UINT)
{
	D3D11_BUFFER_DESC desc;
	((ID3D11Buffer *)r)->GetDesc(&desc);
	const XXH128_hash_t h = XXH3_128bits_withSeed(scratch.data(), scratch.size(), desc.BindFlags * 0x10001ull + desc.ByteWidth);
	ComPtr<ID3D11Buffer>& b = constants[{ h.low64, h.high64 }];
	if (!b)
	{
		desc.Usage = D3D11_USAGE_IMMUTABLE;
		desc.CPUAccessFlags = 0;
		D3D11_SUBRESOURCE_DATA d{ scratch.data() };
		device->CreateBuffer(&desc, &d, &b.get());
	}
	written[r] = b;
}

void IdasRecorder::VSSetConstantBuffers(UINT slot, UINT n, ID3D11Buffer *const *b)
{
	for (UINT i = 0; i < n; i++)
		want.vscb[slot + i] = b[i];
}
void IdasRecorder::PSSetConstantBuffers(UINT slot, UINT n, ID3D11Buffer *const *b)
{
	for (UINT i = 0; i < n; i++)
		want.pscb[slot + i] = b[i];
}
void IdasRecorder::PSSetShaderResources(UINT slot, UINT n, ID3D11ShaderResourceView *const *v)
{
	for (UINT i = 0; i < n && slot + i < std::size(want.srv); i++)
		want.srv[slot + i] = v[i];
}
void IdasRecorder::PSSetSamplers(UINT slot, UINT n, ID3D11SamplerState *const *s)
{
	for (UINT i = 0; i < n; i++)
		want.sampler[slot + i] = s[i];
}
void IdasRecorder::IASetVertexBuffers(UINT slot, UINT n, ID3D11Buffer *const *b, const UINT *stride, const UINT *offset)
{
	want.stride = stride[0];
}

void IdasRecorder::flush()
{
	auto set = [&](auto State::*m, int kind) {
		if (want.*m != have.*m)
		{
			have.*m = want.*m;
			op(kind, 0, want.*m);
			scene->hold(want.*m);
		}
	};
	set(&State::vs, Vs);
	set(&State::ps, Ps);
	set(&State::layout, Layout);
	set(&State::blend, Blend);
	set(&State::raster, Raster);
	if (want.depth != have.depth || want.ref != have.ref)
	{
		op(Depth, 0, want.depth).a = want.ref;
		scene->hold(want.depth);
		have.depth = want.depth;
		have.ref = want.ref;
	}
	if (want.stride != have.stride)
	{
		op(Vb).a = want.stride;
		have.stride = want.stride;
	}
	for (int i = 0; i < 3; i++)
	{
		if (ID3D11Buffer *b = real(want.vscb[i]); b != have.vscb[i])
		{
			op(VsCb, i, b);
			scene->hold(b);
			have.vscb[i] = b;
		}
		if (ID3D11Buffer *b = real(want.pscb[i]); b != have.pscb[i])
		{
			op(PsCb, i, b);
			scene->hold(b);
			have.pscb[i] = b;
		}
	}
	for (int i = 0; i < 8; i++)
	{
		if (want.srv[i] != have.srv[i])
		{
			op(Srv, i, want.srv[i]);
			scene->hold(want.srv[i]);
			have.srv[i] = want.srv[i];
		}
		if (want.sampler[i] != have.sampler[i])
		{
			op(Smp, i, want.sampler[i]);
			scene->hold(want.sampler[i]);
			have.sampler[i] = want.sampler[i];
		}
	}
	if (want.topology != have.topology)
	{
		op(Topology).a = want.topology;
		have.topology = want.topology;
	}
	if (memcmp(&want.viewport, &have.viewport, sizeof(want.viewport)))
	{
		const u32 at = keep(&want.viewport, sizeof(want.viewport));
		op(Viewport).a = at;
		have.viewport = want.viewport;
	}
	if (memcmp(&want.scissor, &have.scissor, sizeof(want.scissor)))
	{
		const u32 at = keep(&want.scissor, sizeof(want.scissor));
		op(Scissor).a = at;
		have.scissor = want.scissor;
	}
}

void IdasRecorder::DrawIndexed(UINT count, UINT first, INT base)
{
	flush();
	scene->parts++;
	const size_t from = index.size();
	if (joins && want.topology == D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)
		index.push_back(~0u);
	const u32 me = now;
	for (const u32 *p = &ctx->idx[first], *end = p + count; p < end; p++)
	{
		u32 v = *p;
		if (v != ~0u)
		{
			u32& owner = partOf[v];
			if (owner == ~0u)
				owner = me;
			else if (owner != me)
			{
				auto [it, fresh] = twins.try_emplace((u64)v << 32 | me, (u32)(ctx->verts.size() + extra.size()));
				if (fresh)
				{
					extra.push_back(ctx->verts[v]);
					extraPart.push_back(me);
				}
				v = it->second;
			}
		}
		index.push_back(v);
	}
	if (joins)
		scene->ops.back().a += (u32)(index.size() - from);
	else
	{
		IdasOp& o = op(DrawI);
		o.a = count;
		o.b = (u32)from;
		scene->draws++;
	}
	joins = true;
}
void IdasRecorder::Draw(UINT count, UINT first)
{
	flush();
	if (want.stride == 3 * sizeof(float))
		for (u32 i = first; i < first + count; i++)
			if (volumePartOf[i] == ~0u)
				volumePartOf[i] = now;
	IdasOp& o = op(DrawN);
	o.a = count;
	o.b = first;
	scene->draws++;
	scene->parts++;
}

void IdasRecorder::OMSetRenderTargets(UINT n, ID3D11RenderTargetView *const *v, ID3D11DepthStencilView *d)
{
	OMSetRenderTargetsAndUnorderedAccessViews(n, v, d, 0, 0, nullptr, nullptr);
}
void IdasRecorder::OMSetRenderTargetsAndUnorderedAccessViews(UINT n, ID3D11RenderTargetView *const *v, ID3D11DepthStencilView *d, UINT first, UINT m,
		ID3D11UnorderedAccessView *const *u, const UINT *counts)
{
	flush();	// what is no longer read must be let go before it is drawn into
	struct { UINT n, first, m, counts[3]; ID3D11UnorderedAccessView *u[3]; } e{ n, first, m };
	if (u != nullptr && m != D3D11_KEEP_UNORDERED_ACCESS_VIEWS)
		for (UINT i = 0; i < m && i < 3; i++)
		{
			e.u[i] = u[i];
			e.counts[i] = counts[i];
			scene->hold(u[i]);
		}
	ID3D11RenderTargetView *one = n > 0 && n != D3D11_KEEP_RENDER_TARGETS_AND_DEPTH_STENCIL && v != nullptr ? v[0] : nullptr;
	scene->hold(one);
	scene->hold(d);
	scene->data.resize((scene->data.size() + 7) & ~(size_t)7);
	const u32 at = keep(&e, sizeof(e));
	IdasOp& o = op(Targets, 0, one);
	o.q = d;
	o.a = at;
	for (auto& s : have.srv)	// Windows may have taken some of them away now
		s = (ID3D11ShaderResourceView *)-1;
}
void IdasRecorder::ClearRenderTargetView(ID3D11RenderTargetView *v, const FLOAT c[4])
{
	const u32 at = keep(c, 16);
	op(ClearColor, 0, v).a = at;
	scene->hold(v);
}
void IdasRecorder::ClearDepthStencilView(ID3D11DepthStencilView *v, UINT flags, FLOAT depth, UINT8 stencil)
{
	IdasOp& o = op(ClearDepth, stencil, v);
	o.a = flags;
	memcpy(&o.b, &depth, 4);
	scene->hold(v);
}

void IdasRecorder::part(const PolyParam& pp, u32 number)
{
	auto [it, fresh] = known.try_emplace(&pp, (int)scene->polys.size());
	now = it->second;
	if (!fresh)
		return;
	IdasPoly p{};
	p.mv = pp.mvMatrix;
	p.normal = pp.normalMatrix;
	p.proj = pp.projMatrix;
	p.lights = std::max(0, pp.lightModel);
	for (int i = 0; i < 2; i++)
	{
		p.envMapping[i] = pp.envMapping[i];
		p.gloss[i] = pp.glossCoef[i];
		p.constantColor[i] = pp.constantColor[i];
	}
	p.bumpMapping = pp.pcw.Texture == 1 && pp.tcw.PixelFmt == PixelBumpMap;
	p.number = number;
	p.nearPlane = pp.nearPlane;
	p.moved = -1;
	// With transparency sorted by triangles, the see-through parts name their points directly, all others by the list
	const bool direct = !ctx->sortedTriangles.empty() && &pp >= ctx->global_param_tr.data() && &pp < ctx->global_param_tr.data() + ctx->global_param_tr.size();
	auto point = [&](u32 i) { return direct ? i : i < ctx->idx.size() ? ctx->idx[i] : ~0u; };
	// Snow, smoke and dust are many small squares in one part: v0 v1 v2 v3 | v3 w0 | w0 w1 w2 w3 | ...
	auto squares = [&] {
		const bool through = &pp >= ctx->global_param_tr.data() && &pp < ctx->global_param_tr.data() + ctx->global_param_tr.size();
		if (!through || pp.count > 20000)
			return false;
		u32 doubled = 0;	// one in six is the seam to the square before, another one that to the next
		const Vertex *last = nullptr;
		for (u32 i = pp.first; i < pp.first + pp.count; i++)
		{
			const u32 k = point(i);
			const Vertex *v = k < ctx->verts.size() ? &ctx->verts[k] : nullptr;
			doubled += v && last && v->x == last->x && v->y == last->y && v->z == last->z;
			last = v;
		}
		return doubled * 4 >= pp.count;
	};
	if (pp.count >= 3 && (pp.count <= 256 || squares()))	// the game may build such a small part anew in every step (light on the road, smoke). Then its points move
	{
		u32 lo = ~0u, hi = 0;
		for (u32 i = pp.first; i < pp.first + pp.count; i++)
			if (const u32 v = point(i); v < ctx->verts.size())
			{
				lo = std::min(lo, v);
				hi = std::max(hi, v);
			}
		if (lo <= hi && hi - lo < std::max(256u, pp.count))
		{
			const u32 what[4] { pp.tcw.full, pp.tsp.full, pp.isp.full, pp.count };
			scene->small_.push_back({ XXH3_64bits(what, sizeof(what)) + hi - lo, (int)scene->polys.size(), p.mv, (int)lo, (int)(hi - lo + 1), (int)scene->points.size(), 0, false, XXH3_64bits(what, 12) });
			for (u32 v = lo; v <= hi; v++)
				scene->points.push_back({ { ctx->verts[v].x, ctx->verts[v].y, ctx->verts[v].z }, { ctx->verts[v].u, ctx->verts[v].v } });
			auto& e = scene->small_.back();
			e.where = XXH3_64bits(&scene->points[e.at], e.n * sizeof(scene->points[0])) ^ e.key;
		}
	}
	scene->polys.push_back(p);
	const int m = pp.mvMatrix;
	scene->weight[m] += pp.count;
	if (const u32 one = point(pp.first), two = pp.count ? point(pp.first + std::min(pp.count - 1, 2u)) : ~0u; scene->keys[m] == 0 && one < ctx->verts.size() && two < ctx->verts.size())
	{
		const Vertex& a = ctx->verts[one];
		const Vertex& b = ctx->verts[two];
		struct { u32 count, tcw, tsp, clip; float v[10]; } k{ pp.count, pp.tcw.full, pp.tsp.full, pp.tileclip, { a.x, a.y, a.z, a.u, a.v, b.x, b.y, b.z, b.u, b.v } };
		scene->keys[m] = XXH3_64bits(&k, sizeof(k)) | 1;
	}
}
void IdasRecorder::part(int mv, int proj, u32 number)
{
	IdasPoly p{};
	p.number = number;
	p.moved = -1;
	p.mv = p.normal = mv;
	p.proj = proj;
	now = (int)scene->polys.size();
	scene->polys.push_back(p);
}
void IdasRecorder::volumePoints(u32 first, u32 count)
{
	for (u32 i = first; i < first + count && i < volumePartOf.size(); i++)
		if (volumePartOf[i] == ~0u)
			volumePartOf[i] = now;
}
void IdasRecorder::plainPart(u32 number)
{
	auto [it, fresh] = known.try_emplace((const void *)((size_t)number << 1 | 1), (int)scene->polys.size());
	now = it->second;
	if (!fresh)
		return;
	IdasPoly p{};
	p.number = number;
	p.moved = -1;
	scene->polys.push_back(p);
}

static void buffer(ID3D11Device *device, UINT bind, std::initializer_list<std::pair<const void *, size_t>> from, ComPtr<ID3D11Buffer>& b)
{
	static std::vector<u8> all;
	size_t n = 0, k = 0;
	for (auto& f : from)
	{
		n += f.second;
		k += f.second != 0;
	}
	if (n == 0)
		return;
	const void *data = from.begin()->first;
	if (k > 1)
	{
		all.clear();
		all.reserve(n);
		for (auto& f : from)
			all.insert(all.end(), (const u8 *)f.first, (const u8 *)f.first + f.second);
		data = all.data();
	}
	D3D11_BUFFER_DESC desc{ (UINT)n, D3D11_USAGE_IMMUTABLE, bind };
	D3D11_SUBRESOURCE_DATA d{ data };
	device->CreateBuffer(&desc, &d, &b.get());
}
static void structured(ID3D11Device *device, const void *data, size_t size, size_t n, ComPtr<ID3D11Buffer>& b, ComPtr<ID3D11ShaderResourceView>& v)
{
	static const u8 nothing[4096] = {};
	if (n == 0)
	{
		data = nothing;
		n = 1;
	}
	D3D11_BUFFER_DESC desc{ (UINT)(size * n), D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, (UINT)size };
	D3D11_SUBRESOURCE_DATA d{ data };
	if (SUCCEEDED(device->CreateBuffer(&desc, &d, &b.get())))
		device->CreateShaderResourceView(b, nullptr, &v.get());
}

std::shared_ptr<IdasScene> IdasRecorder::end()
{
	static_assert(sizeof(N2LightModel) == 1888 && sizeof(N2Light) == 112 && sizeof(IdasPoly) == 64);
	const size_t v = ctx->verts.size();
	// A car's shadow hangs on a matrix that nothing else is drawn with. It has to be found again all the same
	for (const IdasPoly& p : scene->polys)
		if (p.normal == p.mv && p.mv >= 0 && p.mv < (int)scene->keys.size() && p.proj > 0 && scene->keys[p.mv] == 0)
			scene->keys[p.mv] = 0x5ead0;
	buffer(device, D3D11_BIND_VERTEX_BUFFER, { { ctx->verts.data(), v * sizeof(Vertex) }, { extra.data(), extra.size() * sizeof(Vertex) } }, scene->vertexBuffer);
	buffer(device, D3D11_BIND_VERTEX_BUFFER, { { partOf.data(), v * 4 }, { extraPart.data(), extraPart.size() * 4 } }, scene->partBuffer);
	buffer(device, D3D11_BIND_INDEX_BUFFER, { { index.data(), index.size() * 4 } }, scene->indexBuffer);
	buffer(device, D3D11_BIND_VERTEX_BUFFER, { { ctx->modtrig.data(), ctx->modtrig.size() * sizeof(ModTriangle) } }, scene->volumeBuffer);
	buffer(device, D3D11_BIND_VERTEX_BUFFER, { { volumePartOf.data(), volumePartOf.size() * 4 } }, scene->volumePartBuffer);
	scene->twins = (int)extra.size();
	extraPart.clear();
	scene->lights.assign(ctx->lightModels.begin(), ctx->lightModels.end());
	ctx = nullptr;
	LARGE_INTEGER f, n1;
	QueryPerformanceFrequency(&f);
	QueryPerformanceCounter(&n1);
	scene->took = (n1.QuadPart - began) * 1000. / f.QuadPart;
	return std::move(scene);
}

// ---- Motion ---------------------------------------------------------------------------------------------------------------------------------------
// A matrix M here: 12 numbers, three columns of the turned axes and one of the place, as the chip has them (without the last line, which is 0 0 0 1).

namespace
{
struct M12 { double m[12]; };
M12 from(const N2Matrix& a)
{
	M12 r;
	for (int c = 0; c < 4; c++)
		for (int i = 0; i < 3; i++)
			r.m[c * 3 + i] = a.mat[c * 4 + i];
	return r;
}
bool plainLast(const N2Matrix& a) { return a.mat[3] == 0 && a.mat[7] == 0 && a.mat[11] == 0 && a.mat[15] == 1; }
M12 times(const M12& a, const M12& b)
{
	M12 r;
	for (int c = 0; c < 4; c++)
		for (int i = 0; i < 3; i++)
			r.m[c * 3 + i] = a.m[i] * b.m[c * 3] + a.m[3 + i] * b.m[c * 3 + 1] + a.m[6 + i] * b.m[c * 3 + 2] + (c == 3 ? a.m[9 + i] : 0);
	return r;
}
bool invert(const M12& a, M12& r)
{
	const double *m = a.m;
	const double c0 = m[4] * m[8] - m[5] * m[7], c1 = m[5] * m[6] - m[3] * m[8], c2 = m[3] * m[7] - m[4] * m[6];
	const double det = m[0] * c0 + m[1] * c1 + m[2] * c2;
	if (!(std::abs(det) > 1e-18))
		return false;
	const double d = 1 / det;
	r.m[0] = c0 * d; r.m[1] = (m[2] * m[7] - m[1] * m[8]) * d; r.m[2] = (m[1] * m[5] - m[2] * m[4]) * d;
	r.m[3] = c1 * d; r.m[4] = (m[0] * m[8] - m[2] * m[6]) * d; r.m[5] = (m[2] * m[3] - m[0] * m[5]) * d;
	r.m[6] = c2 * d; r.m[7] = (m[1] * m[6] - m[0] * m[7]) * d; r.m[8] = (m[0] * m[4] - m[1] * m[3]) * d;
	for (int i = 0; i < 3; i++)
		r.m[9 + i] = -(r.m[i] * m[9] + r.m[3 + i] * m[10] + r.m[6 + i] * m[11]);
	return true;
}
// Into size, turn and place. False if the axes do not stand at right angles
bool apart(const M12& a, double *q, double *p, double *s)
{
	double r[9];
	for (int c = 0; c < 3; c++)
	{
		s[c] = std::sqrt(a.m[c * 3] * a.m[c * 3] + a.m[c * 3 + 1] * a.m[c * 3 + 1] + a.m[c * 3 + 2] * a.m[c * 3 + 2]);
		if (!(s[c] > 1e-9))
			return false;
	}
	const double *m = a.m;
	if (m[0] * (m[4] * m[8] - m[5] * m[7]) + m[1] * (m[5] * m[6] - m[3] * m[8]) + m[2] * (m[3] * m[7] - m[4] * m[6]) < 0)
		s[0] = -s[0];	// mirrored
	for (int i = 0; i < 9; i++)
		r[i] = m[i] / s[i / 3];
	for (int c = 0; c < 3; c++)
	{
		const int d = (c + 1) % 3;
		if (std::abs(r[c * 3] * r[d * 3] + r[c * 3 + 1] * r[d * 3 + 1] + r[c * 3 + 2] * r[d * 3 + 2]) > 1e-3)
			return false;
	}
	// r[column * 3 + row]
	const double t = r[0] + r[4] + r[8];
	if (t > 0)
	{
		const double k = std::sqrt(t + 1) * 2;
		q[3] = k / 4; q[0] = (r[5] - r[7]) / k; q[1] = (r[6] - r[2]) / k; q[2] = (r[1] - r[3]) / k;
	}
	else if (r[0] > r[4] && r[0] > r[8])
	{
		const double k = std::sqrt(1 + r[0] - r[4] - r[8]) * 2;
		q[3] = (r[5] - r[7]) / k; q[0] = k / 4; q[1] = (r[3] + r[1]) / k; q[2] = (r[6] + r[2]) / k;
	}
	else if (r[4] > r[8])
	{
		const double k = std::sqrt(1 + r[4] - r[0] - r[8]) * 2;
		q[3] = (r[6] - r[2]) / k; q[0] = (r[3] + r[1]) / k; q[1] = k / 4; q[2] = (r[7] + r[5]) / k;
	}
	else
	{
		const double k = std::sqrt(1 + r[8] - r[0] - r[4]) * 2;
		q[3] = (r[1] - r[3]) / k; q[0] = (r[6] + r[2]) / k; q[1] = (r[7] + r[5]) / k; q[2] = k / 4;
	}
	const double n = 1 / std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	for (int i = 0; i < 4; i++)
		q[i] *= n;
	for (int i = 0; i < 3; i++)
		p[i] = m[9 + i];
	return true;
}
double dot4(const double *a, const double *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]; }
M12 together(const double *q0, const double *q1, const double *p0, const double *p1, const double *s0, const double *s1, double t)
{
	double q[4], d = dot4(q0, q1), sign = 1;
	if (d < 0)
	{
		d = -d;
		sign = -1;
	}
	double a = 1 - t, b = t;
	if (d < 0.9999999)
	{
		const double w = std::acos(std::min(1., d)), k = 1 / std::sin(w);
		a = std::sin((1 - t) * w) * k;
		b = std::sin(t * w) * k;
	}
	for (int i = 0; i < 4; i++)
		q[i] = q0[i] * a + q1[i] * b * sign;
	const double n = 1 / std::sqrt(dot4(q, q)), x = q[0] * n, y = q[1] * n, z = q[2] * n, w = q[3] * n;
	double s[3];
	for (int i = 0; i < 3; i++)
		s[i] = s0 == nullptr ? 1 : s0[i] + (s1[i] - s0[i]) * t;
	M12 r;
	r.m[0] = (1 - 2 * (y * y + z * z)) * s[0]; r.m[1] = 2 * (x * y + z * w) * s[0]; r.m[2] = 2 * (x * z - y * w) * s[0];
	r.m[3] = 2 * (x * y - z * w) * s[1]; r.m[4] = (1 - 2 * (x * x + z * z)) * s[1]; r.m[5] = 2 * (y * z + x * w) * s[1];
	r.m[6] = 2 * (x * z + y * w) * s[2]; r.m[7] = 2 * (y * z - x * w) * s[2]; r.m[8] = (1 - 2 * (x * x + y * y)) * s[2];
	for (int i = 0; i < 3; i++)
		r.m[9 + i] = p0[i] + (p1[i] - p0[i]) * t;
	return r;
}
double distance(const double *a, const double *b) { return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2])); }
constexpr double kJump = 6;	// metres in one step: 1300 km/h. More than that is a new place, not a movement
constexpr double kTurn = 0.95;	// cosine of half the angle: 36 degrees in one step
}

// The groups: parts with the same projection (the road, the mirror, the instruments), in the order they are drawn
static void findGroups(IdasScene& s)
{
	const size_t n = s.mats.size();
	std::vector<int> projOf(n, -1);
	for (const IdasPoly& p : s.polys)
		if (p.proj >= 0 && p.mv >= 0 && p.mv < (int)n && p.proj < (int)n && s.keys[p.mv] != 0)
			projOf[p.mv] = p.proj;
	s.group.assign(n, -1);
	for (size_t i = 0; i < n; i++)
	{
		if (projOf[i] < 0)
			continue;
		size_t g = 0;
		while (g < s.projs.size() && memcmp(&s.projs[g], &s.mats[projOf[i]], sizeof(N2Matrix)))
			g++;
		if (g == s.projs.size())
			s.projs.push_back(s.mats[projOf[i]]);
		s.group[i] = (int)g;
	}
	s.projAt.resize(s.projs.size());
	std::vector<char> seen(n, 0);
	for (const IdasPoly& p : s.polys)
		if (p.proj >= 0 && p.proj < (int)n && !seen[p.proj])
		{
			seen[p.proj] = 1;
			for (size_t g = 0; g < s.projs.size(); g++)
				if (!memcmp(&s.projs[g], &s.mats[p.proj], sizeof(N2Matrix)))
				{
					s.projAt[g].push_back(p.proj);
					break;
				}
		}
}

// ---- Text and pictures on the screen
// The game puts them there anew in every step, letter by letter, and one E looks like the other. Taken for the same, a letter would fly from one word to the next.
// So: what stands flat before the camera and at a depth where there was something flat before is on the screen, not in the world. The camera does not move it, and it
// only glides if it did so in the step before as well, in the same direction. Lengths in pixels of the board (640 x 480).
static bool onScreen(const N2Matrix& proj, const M12& m, const float *p, float *to)
{
	double v[4] { 0, 0, 0, 1 }, r[4]{};
	for (int c = 0; c < 3; c++)
		v[c] = m.m[c] * p[0] + m.m[3 + c] * p[1] + m.m[6 + c] * p[2] + m.m[9 + c];
	for (int c = 0; c < 4; c++)
		for (int k = 0; k < 4; k++)
			r[c] += proj.mat[k * 4 + c] * v[k];
	if (std::abs(r[3]) < 1e-9)
		return false;
	to[0] = (float)(r[0] / r[3]);
	to[1] = (float)(r[1] / r[3]);
	return true;
}
static bool glides(const float *pace, const float *before)
{
	const float d = std::hypot(pace[0], pace[1]), e = std::hypot(before[0], before[1]);
	return d < 1.5f || std::hypot(pace[0] - before[0], pace[1] - before[1]) <= .5f * e + .5f;
}
static bool sameDepth(float a, float b) { return std::abs(a - b) <= 1e-5f * std::max(std::abs(a), std::abs(b)); }
static void findFlats(IdasScene& s, const IdasScene *before)
{
	const size_t n = s.mats.size();
	s.flats.assign(n, {});
	std::vector<u32> weight(n, 0);
	for (auto& e : s.small_)
	{
		if (e.mv < 0 || e.mv >= (int)n || !plainLast(s.mats[e.mv]))
			continue;
		const M12 m = from(s.mats[e.mv]);
		float lo = 1e30f, hi = -1e30f, mid[3]{};
		for (int i = 0; i < e.n; i++)
		{
			const float *p = s.points[e.at + i].at;
			const float z = (float)(m.m[2] * p[0] + m.m[5] * p[1] + m.m[8] * p[2] + m.m[11]);
			lo = std::min(lo, z);
			hi = std::max(hi, z);
			for (int c = 0; c < 3; c++)
				mid[c] += p[c] / e.n;
		}
		e.depth = (lo + hi) / 2;
		e.flat = hi - lo <= 1e-4f * std::abs(e.depth);
		IdasScene::Flat& f = s.flats[e.mv];
		if (weight[e.mv]++ == 0)
		{
			f.is = e.flat;
			f.depth = e.depth;
			memcpy(f.at, mid, sizeof(mid));
		}
		else
			f.is = f.is && e.flat;
	}
	std::vector<u32> parts(n, 0);
	for (const IdasPoly& p : s.polys)
		if (p.mv >= 0 && p.mv < (int)n && p.proj > 0)
			parts[p.mv]++;
	std::vector<float> depths;
	if (before != nullptr)
		for (const auto& f : before->flats)
			if (f.is)
				depths.push_back(f.depth);
	std::sort(depths.begin(), depths.end());
	for (size_t i = 0; i < n; i++)
	{
		IdasScene::Flat& f = s.flats[i];
		f.is = f.is && parts[i] == weight[i];	// nothing large hangs on it
		if (!f.is)
			continue;
		const auto it = std::lower_bound(depths.begin(), depths.end(), f.depth);
		f.stays = (it != depths.end() && sameDepth(*it, f.depth)) || (it != depths.begin() && sameDepth(it[-1], f.depth));
	}
}

static void findLights(IdasScene& s, const IdasScene& before);
static void findPoints(IdasScene& s, const IdasScene& before);

void idasCompare(IdasScene& s, const IdasScene *before)
{
	const size_t n = s.mats.size();
	s.motion.assign(n, {});
	s.views.clear();
	s.cut = true;
	s.lightMotion.assign(s.lights.size() * 16, {});
	if (!s.plain)
	{
		findGroups(s);
		std::vector<char> seen(n, 0);
		for (const IdasPoly& p : s.polys)
			if (p.normal != p.mv && p.normal >= 0 && p.normal < (int)n && p.mv >= 0 && p.mv < (int)n && !seen[p.normal] && s.keys[p.normal] == 0)
			{
				seen[p.normal] = 1;
				s.normals.push_back({ p.normal, p.mv, -1 });
			}
		findFlats(s, before != nullptr && !before->plain ? before : nullptr);
	}
	if (before == nullptr || before->plain || s.plain || before->mats.empty() || n == 0)
		return;
	s.matsBefore = before->mats;
	const size_t groups = s.projs.size();
	s.views.resize(groups);
	// The same group in the step before: the same projection, or while the picture zooms the one at the same place
	std::vector<int> was(groups, -1);
	std::vector<char> taken(before->projs.size(), 0);
	for (size_t g = 0; g < groups; g++)
		for (size_t h = 0; h < before->projs.size(); h++)
			if (!taken[h] && !memcmp(&s.projs[g], &before->projs[h], sizeof(N2Matrix)))
			{
				was[g] = (int)h;
				taken[h] = 1;
				break;
			}
	for (size_t g = 0; g < groups; g++)
		if (was[g] < 0 && g < before->projs.size() && !taken[g])
		{
			was[g] = (int)g;
			taken[g] = 1;
		}
	// Which matrix is which: the same things are drawn with them, in the same group
	struct Alike { std::vector<int> then, now; };
	std::vector<std::unordered_map<u64, Alike>> alike(groups);
	std::vector<int> back(before->projs.size(), -1);
	for (size_t g = 0; g < groups; g++)
		if (was[g] >= 0)
			back[was[g]] = (int)g;
	for (size_t i = 0; i < before->mats.size(); i++)
		if (before->group[i] >= 0 && back[before->group[i]] >= 0)
			alike[back[before->group[i]]][before->keys[i]].then.push_back((int)i);
	for (size_t i = 0; i < n; i++)
		if (s.group[i] >= 0)
			alike[s.group[i]][s.keys[i]].now.push_back((int)i);
	for (size_t g = 0; g < groups; g++)
	{
		// In each group the matrix that most of the picture hangs on is the camera, because Sega's courses stand in the world as they are. Equal matrices stand in the list more than once
		struct Sum { u64 weight = 0; int now = -1, then = -1; };
		std::unordered_map<u64, Sum> sum;
		u64 all = 0;
		for (size_t i = 0; i < n; i++)
			if (s.group[i] == (int)g)
			{
				Sum& e = sum[XXH3_64bits(&s.mats[i], sizeof(N2Matrix))];
				e.weight += s.weight[i];
				all += s.weight[i];
				const Alike& a = alike[g][s.keys[i]];
				if (e.now < 0 && a.now.size() == 1 && a.then.size() == 1)
				{
					e.now = (int)i;
					e.then = a.then[0];
				}
			}
		const Sum *best = nullptr;
		for (auto& [k, e] : sum)
			if (e.now >= 0 && (best == nullptr || e.weight > best->weight))
				best = &e;
		M12 back0, back1;
		for (int i = 0; i < 12; i++)
			back0.m[i] = back1.m[i] = i % 4 == 0 && i < 9;
		IdasView& v = s.views[g];
		bool cutHere = false;
		if (best != nullptr && best->weight >= 1000 && best->weight * 8 >= all)
		{
			const N2Matrix &a = before->mats[best->then], &b = s.mats[best->now];
			double s0[3], s1[3];
			M12 i0, i1;
			bool rigid = plainLast(a) && plainLast(b) && invert(from(a), i0) && invert(from(b), i1) && apart(i0, v.q0, v.p0, s0) && apart(i1, v.q1, v.p1, s1);
			for (int i = 0; rigid && i < 3; i++)
				rigid = std::abs(std::abs(s0[i]) - 1) < 1e-3 && std::abs(s0[i] - s1[i]) < 1e-3;
			if (rigid && (distance(v.p0, v.p1) > kJump || std::abs(dot4(v.q0, v.q1)) < kTurn))
				cutHere = true;	// the camera is somewhere else now: nothing may slide from the old place to the new one
			else if (rigid)
			{
				v.moves = true;
				v.side = s0[0] < 0 ? -1 : 1;	// the mirror
				back0 = i0;
				back1 = i1;
				memcpy(v.inverse1, i1.m, sizeof(i1.m));
				s.cut = false;
			}
		}
		if (cutHere)
			continue;
		// The camera zooms
		if (was[g] >= 0 && memcmp(&s.projs[g], &before->projs[was[g]], sizeof(N2Matrix)))
		{
			const N2Matrix &a = before->projs[was[g]], &b = s.projs[g];
			bool near_ = true;
			for (int k = 0; k < 16; k++)
				near_ = near_ && std::abs(a.mat[k] - b.mat[k]) <= .25f * std::max({ std::abs(a.mat[k]), std::abs(b.mat[k]), 1e-3f });
			if (near_)
			{
				s.cut = false;
				for (int i : s.projAt[g])
					s.zooms.push_back({ i, a });
			}
		}
		for (auto& [key, l] : alike[g])
		{
			if (l.now.empty())
				continue;
			std::vector<M12> w0, w1;
			for (int i : l.then)
				w0.push_back(times(back0, from(before->mats[i])));
			for (int i : l.now)
				w1.push_back(times(back1, from(s.mats[i])));
			std::vector<int> pair(l.now.size(), -1);
			// Of several alike (wheels, trees, digits) the order counts, unless they fit much better by their places: then one has come and another has gone
			double inOrder = 0, byPlace = 0;
			if (l.now.size() == l.then.size())
				for (size_t i = 0; i < pair.size(); i++)
				{
					pair[i] = (int)i;
					inOrder += distance(w0[i].m + 9, w1[i].m + 9);
				}
			if (l.then.size() > 1 || l.now.size() > 1)
			{
				struct Near { double d; int i, j; };
				std::vector<Near> near_;
				if (l.now.size() * l.then.size() <= 40000)
					for (size_t i = 0; i < l.now.size(); i++)
						for (size_t j = 0; j < l.then.size(); j++)
							if (const double d = distance(w0[j].m + 9, w1[i].m + 9); d < kJump)
								near_.push_back({ d, (int)i, (int)j });
				std::sort(near_.begin(), near_.end(), [](const Near& a, const Near& b) { return a.d != b.d ? a.d < b.d : a.i != b.i ? a.i < b.i : a.j < b.j; });
				std::vector<int> place(l.now.size(), -1);
				std::vector<char> used(l.then.size(), 0);
				size_t found = 0;
				for (const Near& e : near_)
					if (place[e.i] < 0 && !used[e.j])
					{
						place[e.i] = e.j;
						used[e.j] = 1;
						byPlace += e.d;
						found++;
					}
				byPlace += (l.now.size() - found) * kJump;
				if (l.now.size() != l.then.size() || byPlace < inOrder * .5)
					pair = place;
			}
			for (size_t k = 0; k < pair.size(); k++)
			{
				const int i = l.now[k];
				IdasMotion& o = s.motion[i];
				if (!plainLast(s.mats[i]))
					continue;
				o.view = v.moves ? (int)g : -1;
				const IdasMotion::Kind alone = v.moves ? IdasMotion::WithView : IdasMotion::Still;	// it stands in the world, or on the screen
				o.kind = alone;
				if (pair[k] < 0)
					continue;
				const int j = l.then[pair[k]];
				if (!plainLast(before->mats[j]))
					continue;
				o.before = j;
				if (!memcmp(&before->mats[j], &s.mats[i], sizeof(N2Matrix)))
				{
					o.kind = IdasMotion::Still;	// stands on the screen
					continue;
				}
				s.cut = false;
				double change = 0;
				for (int c = 0; c < 12; c++)
					change = std::max(change, std::abs(w0[pair[k]].m[c] - w1[k].m[c]) * (c < 9 ? 20 : 1));
				if (v.moves && change < 2e-3)
					continue;	// stands in the world
				if (!apart(w0[pair[k]], o.q0, o.p0, o.s0) || !apart(w1[k], o.q1, o.p1, o.s1))
					o.kind = IdasMotion::Blend;
				else if (distance(o.p0, o.p1) > kJump || (o.s0[0] < 0) != (o.s1[0] < 0))
					o.before = -1;
				else
					o.kind = IdasMotion::Moves;
			}
		}
	}
	for (size_t i = 0; i < n; i++)
	{
		IdasScene::Flat& f = s.flats[i];
		IdasMotion& o = s.motion[i];
		if (!f.is || s.group[i] < 0)
			continue;
		if (o.before < 0)
		{
			if (f.stays)
				o.kind = IdasMotion::Still;	// new on the screen
			continue;
		}
		if (!before->flats[o.before].is || !sameDepth(before->flats[o.before].depth, f.depth))
			continue;
		float a[2], b[2];
		const N2Matrix& proj = s.projs[s.group[i]];
		if (!onScreen(proj, from(before->mats[o.before]), f.at, a) || !onScreen(proj, from(s.mats[i]), f.at, b))
			continue;
		f.pace[0] = b[0] - a[0];
		f.pace[1] = b[1] - a[1];
		if (o.kind != IdasMotion::Still && !glides(f.pace, before->flats[o.before].pace))
			o.kind = IdasMotion::Still;
		else if (o.kind == IdasMotion::WithView)
			o.kind = IdasMotion::Still;
	}
	std::unordered_map<int, std::vector<int>> normalsThen;
	for (auto& e : before->normals)
		normalsThen[e.mv].push_back(e.normal);
	std::unordered_map<int, size_t> count;
	for (auto& e : s.normals)
	{
		const size_t k = count[e.mv]++;
		const auto it = normalsThen.find(s.motion[e.mv].before);
		if (s.motion[e.mv].before >= 0 && it != normalsThen.end() && k < it->second.size())
			e.before = it->second[k];
	}
	findLights(s, *before);
	findPoints(s, *before);
}

// Small parts whose own points have moved. For those the shader gets how far each point has come since the step before
static void findPoints(IdasScene& s, const IdasScene& before)
{
	if (s.twins != 0)
		return;
	std::unordered_map<u64, std::vector<const IdasScene::Small *>> then;
	// What is there in both steps just as it was does not count, only what was built anew
	std::unordered_set<u64> placesNow, placesThen;
	for (auto& e : s.small_)
		placesNow.insert(e.where);
	for (auto& e : before.small_)
	{
		placesThen.insert(e.where);
		if (!placesNow.count(e.where) && e.anew)	// a piece of the course that comes or goes stood still before
			then[e.key].push_back(&e);
	}
	// A part's points of the step before, as the matrix it has now would see them
	auto into = [&](const IdasScene::Small& o, const IdasScene::Small& e, M12& m, M12 *world = nullptr) {
		if (e.mv < 0 || o.mv < 0 || e.mv >= (int)s.mats.size() || o.mv >= (int)before.mats.size())
			return false;
		const int g = s.group[e.mv];
		if (g < 0 || !plainLast(s.mats[e.mv]) || !plainLast(before.mats[o.mv]))
			return false;
		M12 w0 = from(before.mats[o.mv]), w1 = from(s.mats[e.mv]), back;
		const IdasView& v = s.views[g];
		if (v.moves)
		{
			const double size[3] { (double)v.side, 1, 1 };
			M12 b1;
			memcpy(b1.m, v.inverse1, sizeof(b1.m));
			w0 = times(together(v.q0, v.q1, v.p0, v.p1, size, size, 0), w0);
			w1 = times(b1, w1);
		}
		if (!invert(w1, back))
			return false;
		m = times(back, w0);
		if (world != nullptr)
			*world = w1;
		return true;
	};
	auto moved = [](const M12& m, const float *p, double *r) {
		for (int c = 0; c < 3; c++)
			r[c] = m.m[c] * p[0] + m.m[3 + c] * p[1] + m.m[6 + c] * p[2] + m.m[9 + c];
	};
	auto keep = [&](const IdasScene::Small& e, const std::vector<IdasScene::Way>& way) {
		if ((int)s.ways.size() - e.lo == -1)
			s.ways.push_back({});
		s.polys[e.poly].moved = (int)s.ways.size() - e.lo;
		s.ways.insert(s.ways.end(), way.begin(), way.end());
	};
	// Which was which: by their order, unless they fit much better by their places (one has gone, all others move up)
	std::unordered_map<u64, std::vector<IdasScene::Small *>> now;
	std::unordered_map<u64, std::vector<const IdasScene::Small *>> squaresThen;
	for (auto& e : before.small_)
		if (!placesNow.count(e.where))
			squaresThen[e.kind].push_back(&e);
	for (auto& e : s.small_)
		if (!placesThen.count(e.where))
		{
			e.anew = true;
			now[e.key].push_back(&e);
		}
	std::unordered_map<const IdasScene::Small *, const IdasScene::Small *> was;
	for (auto& [key, l] : now)
	{
		const auto it = then.find(key);
		if (it == then.end())
			continue;
		auto& o = it->second;
		std::vector<int> pair(l.size(), -1);
		double inOrder = 0, byPlace = 0;
		if (l.size() * o.size() == 1 || l.size() * o.size() > 10000)
		{
			for (size_t i = 0; i < l.size() && i < o.size(); i++)
				pair[i] = (int)i;
		}
		else
		{
			struct Near { double d; int i, j; };
			std::vector<Near> near_;
			for (size_t i = 0; i < l.size(); i++)
				for (size_t j = 0; j < o.size(); j++)
				{
					M12 m;
					double d = kJump;
					if (o[j]->n == l[i]->n && into(*o[j], *l[i], m))
					{
						double a[3], b[3];
						moved(m, before.points[o[j]->at].at, a);
						moved(m, before.points[o[j]->at + o[j]->n - 1].at, b);
						const float *p = s.points[l[i]->at].at, *q = s.points[l[i]->at + l[i]->n - 1].at;
						d = 0;
						for (int c = 0; c < 3; c++)
							d += (a[c] + b[c] - p[c] - q[c]) * (a[c] + b[c] - p[c] - q[c]) / 4;
						d = std::sqrt(d);
						if (d < kJump)
							near_.push_back({ d, (int)i, (int)j });
					}
					if (i == j && l.size() == o.size())
					{
						pair[i] = (int)i;
						inOrder += std::min(d, (double)kJump);
					}
				}
			std::sort(near_.begin(), near_.end(), [](const Near& a, const Near& b) { return a.d != b.d ? a.d < b.d : a.i != b.i ? a.i < b.i : a.j < b.j; });
			std::vector<int> place(l.size(), -1);
			std::vector<char> used(o.size(), 0);
			size_t found = 0;
			for (const Near& e : near_)
				if (place[e.i] < 0 && !used[e.j])
				{
					place[e.i] = e.j;
					used[e.j] = 1;
					byPlace += e.d;
					found++;
				}
			byPlace += (l.size() - found) * kJump;
			if (l.size() != o.size() || byPlace < inOrder * .5)
				pair = place;
		}
		for (size_t i = 0; i < l.size(); i++)
			if (pair[i] >= 0)
				was[l[i]] = o[pair[i]];
	}
	auto flat = [&](const IdasScene::Small& e) { return e.flat && s.flats[e.mv].is && s.flats[e.mv].stays; };
	auto whole = [&](IdasScene::Small& e) {
		const auto it = was.find(&e);
		if (it == was.end())
			return false;
		const IdasScene::Small& o = *it->second;
		if (o.n != e.n || !memcmp(&before.points[o.at], &s.points[e.at], e.n * sizeof(s.points[0])))
			return false;
		M12 m;
		const bool text = flat(e) && o.flat && sameDepth(o.depth, e.depth);
		if (flat(e) && !text)
			return false;
		if (text)	// only its own way over the screen counts, not the camera's
		{
			const IdasMotion::Kind k = s.motion[e.mv].kind;
			if (k == IdasMotion::Moves || k == IdasMotion::Blend)
				m = { { 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0 } };
			else if (M12 back; plainLast(before.mats[o.mv]) && invert(from(s.mats[e.mv]), back))
				m = times(back, from(before.mats[o.mv]));
			else
				return false;
			// the same letters?
			const float *u0 = before.points[o.at].uv, *u1 = s.points[e.at].uv;
			for (int i = 1; i < e.n; i++)
				for (int c = 0; c < 2; c++)
					if (std::abs((before.points[o.at + i].uv[c] - u0[c]) - (s.points[e.at + i].uv[c] - u1[c])) > 1e-4f)
						return false;
			if (e.n < 8 && (std::abs(u0[0] - u1[0]) > 1e-4f || std::abs(u0[1] - u1[1]) > 1e-4f))
				return false;
		}
		else if (!into(o, e, m))
			return false;
		const bool inWorld = s.views[s.group[e.mv]].moves;
		std::vector<IdasScene::Way> way(e.n);
		double mean[3]{};
		for (int i = 0; i < e.n; i++)
			for (int c = 0; c < 3; c++)
			{
				const float *p = before.points[o.at + i].at;
				way[i].by[c] = (float)(m.m[c] * p[0] + m.m[3 + c] * p[1] + m.m[6 + c] * p[2] + m.m[9 + c] - s.points[e.at + i].at[c]);
				mean[c] += way[i].by[c] / e.n;
			}
		if (text)
		{
			const N2Matrix& proj = s.projs[s.group[e.mv]];
			const M12 now1 = from(s.mats[e.mv]);
			float far_ = 0, a[2], b[2];
			for (int i = -1; i < e.n; i++)
			{
				float p[3], q[3];
				for (int c = 0; c < 3; c++)
				{
					p[c] = s.points[e.at + std::max(i, 0)].at[c];
					q[c] = p[c] + (i < 0 ? (float)mean[c] : way[i].by[c]);
				}
				if (!onScreen(proj, now1, p, a) || !onScreen(proj, now1, q, b))
					return false;
				if (i < 0)
				{
					e.pace[0] = a[0] - b[0];
					e.pace[1] = a[1] - b[1];
				}
				else
					far_ = std::max(far_, std::hypot(a[0] - b[0] - e.pace[0], a[1] - b[1] - e.pace[1]));
			}
			if (far_ > 12 || !glides(e.pace, o.pace))
				return false;
		}
		const double limit = text ? 1e9 : inWorld ? 3 : .1;	// further away it is another one of the same kind
		bool same = mean[0] * mean[0] + mean[1] * mean[1] + mean[2] * mean[2] < limit * limit;
		for (int i = 0; same && i < e.n; i++)
			for (int c = 0; c < 3; c++)
				same = same && std::abs(way[i].by[c] - mean[c]) < limit / 3;
		// The course is cut anew in every step, and its picture slides along with the cut. A small square instead changes to the next picture of its film: that must not slide
		float most = 0;
		for (int i = 0; i < e.n; i++)
			for (int c = 0; c < 2; c++)
			{
				way[i].uv[c] = e.n < 8 ? 0 : before.points[o.at + i].uv[c] - s.points[e.at + i].uv[c];
				most = std::max(most, std::abs(way[i].uv[c]));
			}
		if (!same || most > 1)
			return false;
		keep(e, way);
		return true;
	};
	// Many squares in one part: each for itself
	auto each = [&](const IdasScene::Small& e) {
		const auto it = squaresThen.find(e.kind);
		if (it == squaresThen.end() || e.n < 4 || flat(e))
			return;
		struct Square { double c[3], p[4][3]; int at; };
		auto cut = [](const std::vector<IdasScene::Point>& points, const IdasScene::Small& e, std::vector<Square>& out) {
			auto alike = [&](int a, int b) { return !memcmp(points[e.at + a].at, points[e.at + b].at, 12); };
			for (int i = 0; i + 4 <= e.n; )
				if (!alike(i, i + 1) && !alike(i + 1, i + 2) && !alike(i + 2, i + 3) && !alike(i, i + 2) && !alike(i + 1, i + 3) && !alike(i, i + 3))
				{
					Square q{};
					q.at = i;
					for (int k = 0; k < 4; k++)
						for (int c = 0; c < 3; c++)
						{
							q.p[k][c] = points[e.at + i + k].at[c];
							q.c[c] += q.p[k][c] / 4;
						}
					if (distance(q.p[0], q.p[3]) < 4 && distance(q.p[1], q.p[2]) < 4)	// metres; anything larger is a piece of the course
						out.push_back(q);
					i += 4;
				}
				else
					i++;
		};
		std::vector<Square> a, b;
		cut(s.points, e, b);
		if (b.empty())
			return;
		for (const IdasScene::Small *o : it->second)
		{
			M12 m;
			if (!into(*o, e, m) || s.group[e.mv] < 0 || !s.views[s.group[e.mv]].moves)
				return;
			const size_t from_ = a.size();
			cut(before.points, *o, a);
			for (size_t i = from_; i < a.size(); i++)
			{
				Square& q = a[i];
				for (double& c : q.c)
					c = 0;
				for (auto& p : q.p)
				{
					const float f[3] { (float)p[0], (float)p[1], (float)p[2] };
					moved(m, f, p);
					for (int c = 0; c < 3; c++)
						q.c[c] += p[c] / 4;
				}
			}
		}
		if (a.empty())
			return;
		// The list moves up when one of them goes; go along with that
		std::vector<int> pair(b.size(), -1);
		int shift = 0;
		for (int i = 0; i < (int)b.size(); i++)
		{
			double best = 1.5;
			for (int k = -24; k <= 24; k++)
			{
				const int j = i + shift + k;
				if (j < 0 || j >= (int)a.size())
					continue;
				const double d = distance(a[j].c, b[i].c) + std::abs(k) * 1e-4;
				if (d < best)
				{
					best = d;
					pair[i] = j;
				}
			}
			if (pair[i] >= 0 && best < .3)
				shift = pair[i] - i;
		}
		// They all move nearly alike: what does not is another one
		double middle[3];
		for (int c = 0; c < 3; c++)
		{
			std::vector<double> v;
			for (size_t i = 0; i < b.size(); i++)
				if (pair[i] >= 0)
					v.push_back(a[pair[i]].c[c] - b[i].c[c]);
			if (v.empty())
				return;
			std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
			middle[c] = v[v.size() / 2];
		}
		const double zero[3]{}, allowed = .15 + .5 * distance(middle, zero);
		std::vector<IdasScene::Way> way(e.n);
		std::vector<char> taken(a.size(), 0);
		for (size_t i = 0; i < b.size(); i++)
		{
			if (pair[i] < 0 || taken[pair[i]])
				continue;
			const Square &o = a[pair[i]], &q = b[i];
			const double by[3] { o.c[0] - q.c[0], o.c[1] - q.c[1], o.c[2] - q.c[2] };
			if (distance(by, middle) > allowed)
				continue;
			taken[pair[i]] = 1;
			for (int k = 0; k < 4; k++)
				for (int c = 0; c < 3; c++)
					way[q.at + k].by[c] = (float)(o.p[k][c] - q.p[k][c]);
		}
		// The points that only join two squares lie on their corners, and must stay there: or else long splinters appear
		std::unordered_map<u64, int> corner;
		auto spot = [&](int i) { return XXH3_64bits(s.points[e.at + i].at, 12); };
		std::vector<char> given(e.n, 0);
		for (const Square& q : b)
			for (int k = 0; k < 4; k++)
			{
				const auto [it, fresh] = corner.try_emplace(spot(q.at + k), q.at + k);
				given[q.at + k] = 1;
				if (!fresh)
					way[q.at + k] = way[it->second];
			}
		for (int i = 0; i < e.n; i++)
			if (!given[i])
				if (const auto it = corner.find(spot(i)); it != corner.end())
					way[i] = way[it->second];
		keep(e, way);
	};
	if (s.views.empty())
		return;
	for (auto& e : s.small_)
		if (e.anew && !whole(e))
			each(e);
}

static float gap(const float *a, const float *b)
{
	return std::sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}

// Which light is which. A light is the same one if it is of the same kind and close to where it was
static void findLights(IdasScene& s, const IdasScene& before)
{
	s.lightsBefore = before.lights;
	std::vector<int> group(s.lights.size(), -1);
	for (const IdasPoly& p : s.polys)
		if (p.mv >= 0 && p.mv < (int)s.group.size() && p.lights < (int)group.size() && group[p.lights] < 0)
			group[p.lights] = s.group[p.mv];
	for (size_t m = 0; m < s.lights.size(); m++)
	{
		const N2LightModel& now = s.lights[m];
		const bool moves = group[m] >= 0 && group[m] < (int)s.views.size() && s.views[group[m]].moves;
		bool used[16]{};
		for (int i = 0; i < std::min(16, now.lightCount); i++)
		{
			const N2Light& a = now.lights[i];
			IdasLight& o = s.lightMotion[m * 16 + i];
			o.view = moves ? group[m] : -1;
			if (m >= before.lights.size())
				continue;
			float best = 1e9f;
			int found = -1;
			for (int k = 0; k < std::min(16, before.lights[m].lightCount); k++)
			{
				const int j = (i + k) % std::min(16, before.lights[m].lightCount);
				const N2Light& b = before.lights[m].lights[j];
				if (used[j] || a.parallel != b.parallel || a.routing != b.routing || a.dmode != b.dmode || a.smode != b.smode || a.distAttnMode != b.distAttnMode
						|| memcmp(a.diffuse, b.diffuse, sizeof(a.diffuse)) || memcmp(a.specular, b.specular, sizeof(a.specular)))
					continue;
				const float turn = gap(a.direction, b.direction), way = a.parallel == 1 ? 0 : gap(a.position, b.position);
				if (turn > .35f || way > (float)kJump)
					continue;
				const float d = way + turn * 4 + gap(a.color, b.color);
				if (d < best - 1e-4f)
				{
					best = d;
					found = j;
				}
			}
			if (found >= 0)
			{
				used[found] = true;
				o.before = (int)(m * 16) + found;
			}
		}
	}
}

// The lights at the moment t. step: how each camera moved from there to the end of the step
static void lightsBetween(const IdasScene& s, double t, const std::vector<M12>& step, N2LightModel *out)
{
	memcpy(out, s.lights.data(), s.lights.size() * sizeof(N2LightModel));
	if (t >= 1 || s.lightsBefore.empty())
		return;
	for (size_t i = 0; i < s.lightMotion.size(); i++)
	{
		const IdasLight& o = s.lightMotion[i];
		N2Light& l = out[i / 16].lights[i % 16];
		if (o.before >= 0)
		{
			const N2Light& b = s.lightsBefore[o.before / 16].lights[o.before % 16];
			auto mix = [t](float& now, float then) { now = (float)(then + (now - then) * t); };
			for (int k = 0; k < 4; k++)
			{
				mix(l.color[k], b.color[k]);
				mix(l.direction[k], b.direction[k]);
				mix(l.position[k], b.position[k]);
			}
			mix(l.attnDistA, b.attnDistA);
			mix(l.attnDistB, b.attnDistB);
			mix(l.attnAngleA, b.attnAngleA);
			mix(l.attnAngleB, b.attnAngleB);
		}
		else if (o.view >= 0)
		{
			const double *m = step[o.view].m;
			float p[3], d[3];
			for (int k = 0; k < 3; k++)
			{
				p[k] = (float)(m[k] * l.position[0] + m[3 + k] * l.position[1] + m[6 + k] * l.position[2] + m[9 + k]);
				d[k] = (float)(m[k] * l.direction[0] + m[3 + k] * l.direction[1] + m[6 + k] * l.direction[2]);
			}
			memcpy(l.position, p, sizeof(p));
			memcpy(l.direction, d, sizeof(d));
		}
	}
	for (size_t m = 0; m < s.lights.size() && m < s.lightsBefore.size(); m++)
		for (int k = 0; k < 8; k++)	// both colours of the light that is everywhere
		{
			float& a = out[m].ambientBase[0][k];
			a = (float)(s.lightsBefore[m].ambientBase[0][k] + (a - s.lightsBefore[m].ambientBase[0][k]) * t);
			float& b = out[m].ambientOffset[0][k];
			b = (float)(s.lightsBefore[m].ambientOffset[0][k] + (b - s.lightsBefore[m].ambientOffset[0][k]) * t);
		}
}

// The matrices at the moment t
static void between(const IdasScene& s, double t, N2Matrix *out, N2LightModel *lights = nullptr)
{
	const size_t n = s.mats.size();
	memcpy(out, s.mats.data(), n * sizeof(N2Matrix));
	if (t >= 1 || s.motion.size() != n)
	{
		if (lights)
			memcpy(lights, s.lights.data(), s.lights.size() * sizeof(N2LightModel));
		return;
	}
	std::vector<M12> view(s.views.size()), step(s.views.size());
	for (size_t g = 0; g < s.views.size(); g++)
		if (s.views[g].moves)
		{
			const IdasView& v = s.views[g];
			const double size[3] { (double)v.side, 1, 1 };
			invert(together(v.q0, v.q1, v.p0, v.p1, size, size, t), view[g]);
			M12 b;
			memcpy(b.m, v.inverse1, sizeof(b.m));
			step[g] = times(view[g], b);	// from the picture as it is at 1 to the one at t
		}
	auto put = [](N2Matrix& o, const M12& m, int columns) {
		for (int c = 0; c < columns; c++)
			for (int i = 0; i < 3; i++)
				o.mat[c * 4 + i] = (float)m.m[c * 3 + i];
	};
	for (size_t i = 0; i < n; i++)
	{
		const IdasMotion& o = s.motion[i];
		if (o.kind == IdasMotion::Still)
			continue;
		const M12 now = from(s.mats[i]);
		M12 m;
		if (o.kind == IdasMotion::WithView)
		{
			m = times(step[o.view], now);
		}
		else
		{
			if (o.kind == IdasMotion::Moves)
			{
				m = together(o.q0, o.q1, o.p0, o.p1, o.s0, o.s1, t);
				if (o.view >= 0)
					m = times(view[o.view], m);
			}
			else
			{
				const M12 a = from(s.matsBefore[o.before]);
				for (int k = 0; k < 12; k++)
					m.m[k] = a.m[k] + (now.m[k] - a.m[k]) * t;
			}
		}
		put(out[i], m, 4);
	}
	for (auto& [i, before] : s.zooms)
		for (int k = 0; k < 16; k++)
			out[i].mat[k] = (float)(before.mat[k] + (s.mats[i].mat[k] - before.mat[k]) * t);
	for (auto& [normal, mv, before] : s.normals)
	{
		if (before >= 0)
		{
			const N2Matrix &a = s.matsBefore[before], &b = s.mats[normal];
			for (int k = 0; k < 16; k++)
				out[normal].mat[k] = (float)(a.mat[k] + (b.mat[k] - a.mat[k]) * t);
			continue;
		}
		// turned as far as the part itself
		M12 back;
		if (s.motion[mv].kind == IdasMotion::Still || !plainLast(s.mats[mv]) || !invert(from(s.mats[mv]), back))
			continue;
		M12 turn = times(from(out[mv]), back);
		turn.m[9] = turn.m[10] = turn.m[11] = 0;
		put(out[normal], times(turn, from(s.mats[normal])), 3);
	}
	if (lights)
		lightsBetween(s, t, step, lights);
}

// ---- Drawing --------------------------------------------------------------------------------------------------------------------------------------

// Lists that are written anew for every picture
static struct List
{
	ComPtr<ID3D11Buffer> buffer;
	ComPtr<ID3D11ShaderResourceView> view;
	size_t room = 0;
	void *open(ID3D11Device *device, ID3D11DeviceContext *c, size_t n, size_t size)
	{
		if (room < n)
		{
			room = std::max<size_t>(16, n * 2);
			D3D11_BUFFER_DESC desc{ (UINT)(room * size), D3D11_USAGE_DYNAMIC, D3D11_BIND_SHADER_RESOURCE, D3D11_CPU_ACCESS_WRITE, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, (UINT)size };
			buffer.reset();
			view.reset();
			device->CreateBuffer(&desc, nullptr, &buffer.get());
			device->CreateShaderResourceView(buffer, nullptr, &view.get());
		}
		D3D11_MAPPED_SUBRESOURCE map;
		return SUCCEEDED(c->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &map)) ? map.pData : nullptr;
	}
	void close() { buffer.reset(); view.reset(); room = 0; }
} matList, lightList;

void idasDrawEnd()
{
	matList.close();
	lightList.close();
}

void idasDraw(IdasScene& s, double t, ID3D11Device *device, ID3D11DeviceContext *c)
{
	if (s.plain)
		return;
	c->ClearState();
	static std::vector<N2Matrix> mats;	// only one at a time draws (idasGpu)
	static std::vector<N2LightModel> lights;
	mats.resize(s.mats.size() + 1);
	mats.back().mat[0] = (float)(1 - t);	// for points that move by themselves
	lights.resize(std::max<size_t>(1, s.lights.size()));
	between(s, t, mats.data(), lights.data());
	if (void *p = matList.open(device, c, mats.size(), sizeof(N2Matrix)))
	{
		memcpy(p, mats.data(), mats.size() * sizeof(N2Matrix));
		c->Unmap(matList.buffer, 0);
	}
	if (void *p = lightList.open(device, c, lights.size(), sizeof(N2LightModel)))
	{
		memcpy(p, lights.data(), lights.size() * sizeof(N2LightModel));
		c->Unmap(lightList.buffer, 0);
	}
	ID3D11ShaderResourceView *views[4] { s.polyView, matList.view, s.wayView, lightList.view };
	c->VSSetShaderResources(8, 4, views);
	const UINT zero[2]{};
	c->IASetIndexBuffer(s.indexBuffer, DXGI_FORMAT_R32_UINT, 0);
	// Tests: IDAS_GPU=file: how long the card works between two changes of what is drawn into
	static bool meter = getenv("IDAS_GPU") != nullptr; static std::vector<ComPtr<ID3D11Query>> stamps; static ComPtr<ID3D11Query> dis; size_t used = 0; std::vector<int> drawsAt; int dr = 0;
	auto stamp = [&] { if (used >= stamps.size()) { stamps.emplace_back(); D3D11_QUERY_DESC d{ D3D11_QUERY_TIMESTAMP }; device->CreateQuery(&d, &stamps.back().get()); } c->End(stamps[used++]); drawsAt.push_back(dr); dr = 0; };
	const bool metering = meter && s.step % 100 == 0; if (metering) { if (!dis) { D3D11_QUERY_DESC d{ D3D11_QUERY_TIMESTAMP_DISJOINT }; device->CreateQuery(&d, &dis.get()); } c->Begin(dis); stamp(); }
	for (const IdasOp& o : s.ops) {
		if (metering && o.kind == Targets) stamp(); if (o.kind == DrawI || o.kind == DrawN) dr++;
		switch (o.kind)
		{
		case Vs: c->VSSetShader((ID3D11VertexShader *)o.p, nullptr, 0); break;
		case Ps: c->PSSetShader((ID3D11PixelShader *)o.p, nullptr, 0); break;
		case Layout: c->IASetInputLayout((ID3D11InputLayout *)o.p); break;
		case Vb:
			{
				const bool volumes = o.a == 3 * sizeof(float);
				ID3D11Buffer *b[2] { volumes ? s.volumeBuffer : s.vertexBuffer, volumes ? s.volumePartBuffer : s.partBuffer };
				const UINT stride[2] { o.a, 4 };
				c->IASetVertexBuffers(0, 2, b, stride, zero);
			}
			break;
		case Blend: c->OMSetBlendState((ID3D11BlendState *)o.p, nullptr, 0xffffffff); break;
		case Depth: c->OMSetDepthStencilState((ID3D11DepthStencilState *)o.p, o.a); break;
		case Raster: c->RSSetState((ID3D11RasterizerState *)o.p); break;
		case VsCb: c->VSSetConstantBuffers(o.slot, 1, (ID3D11Buffer *const *)&o.p); break;
		case PsCb: c->PSSetConstantBuffers(o.slot, 1, (ID3D11Buffer *const *)&o.p); break;
		case Srv: c->PSSetShaderResources(o.slot, 1, (ID3D11ShaderResourceView *const *)&o.p); break;
		case Smp: c->PSSetSamplers(o.slot, 1, (ID3D11SamplerState *const *)&o.p); break;
		case Topology: c->IASetPrimitiveTopology((D3D11_PRIMITIVE_TOPOLOGY)o.a); break;
		case Viewport: c->RSSetViewports(1, (const D3D11_VIEWPORT *)&s.data[o.a]); break;
		case Scissor: c->RSSetScissorRects(1, (const D3D11_RECT *)&s.data[o.a]); break;
		case DrawI: c->DrawIndexed(o.a, o.b, 0); break;
		case DrawN: c->Draw(o.a, o.b); break;
		case Targets:
			{
				struct E { UINT n, first, m, counts[3]; ID3D11UnorderedAccessView *u[3]; };
				const E& e = *(const E *)&s.data[o.a];
				if (e.n == D3D11_KEEP_RENDER_TARGETS_AND_DEPTH_STENCIL)
					c->OMSetRenderTargetsAndUnorderedAccessViews(e.n, nullptr, nullptr, e.first, e.m, e.u, e.counts);
				else if (e.m == D3D11_KEEP_UNORDERED_ACCESS_VIEWS)
					c->OMSetRenderTargetsAndUnorderedAccessViews(1, (ID3D11RenderTargetView *const *)&o.p, (ID3D11DepthStencilView *)o.q, e.first, e.m, nullptr, nullptr);
				else
					c->OMSetRenderTargets(1, (ID3D11RenderTargetView *const *)&o.p, (ID3D11DepthStencilView *)o.q);
			}
			break;
		case ClearColor: c->ClearRenderTargetView((ID3D11RenderTargetView *)o.p, (const float *)&s.data[o.a]); break;
		case ClearDepth:
			{
				float d;
				memcpy(&d, &o.b, 4);
				c->ClearDepthStencilView((ID3D11DepthStencilView *)o.p, o.a, d, o.slot);
			}
			break;
		} }
	if (metering) { stamp(); c->End(dis); D3D11_QUERY_DATA_TIMESTAMP_DISJOINT j; while (c->GetData(dis, &j, sizeof j, 0) != S_OK); static FILE *f = fopen(getenv("IDAS_GPU"), "w"); u64 was = 0; fprintf(f, "%ld:", s.step); for (size_t i = 0; i < used; i++) { u64 t; while (c->GetData(stamps[i], &t, 8, 0) != S_OK); if (i) fprintf(f, " %.3f(%d)", (t - was) * 1000. / j.Frequency, drawsAt[i]); was = t; } fprintf(f, "\n"); fflush(f); }
	ID3D11RenderTargetView *none = nullptr;
	c->OMSetRenderTargets(1, &none, nullptr);
}

// Every new picture of the game comes through here
// What the vertex shader reads for each part. Without it nothing of a scene can be seen
void idasPrepare(IdasScene& s, ID3D11Device *device)
{
	for (auto& p : s.polys)
		p.clock = (int)s.mats.size();
	structured(device, s.polys.data(), sizeof(IdasPoly), s.polys.size(), s.polyBuffer, s.polyView);
	structured(device, s.ways.data(), sizeof(IdasScene::Way), s.ways.size(), s.wayBuffer, s.wayView);
}

void idasShow(std::shared_ptr<IdasScene> scene, ID3D11Device *device, ID3D11DeviceContext *context)
{
	static std::shared_ptr<IdasScene> last;
	scene->time = idasStepTime;
	scene->step = idasStep;
	auto now = [] { LARGE_INTEGER f, n; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&n); return n.QuadPart * 1000. / f.QuadPart; };
	const double t0 = now();
	idasCompare(*scene, last.get());
	if (static FILE *fly = getenv("IDAS_FLY") ? fopen(getenv("IDAS_FLY"), "w") : nullptr; fly && last && !scene->plain && scene->flats.size() == scene->mats.size())	// tests: flat things that begin this step far from where they end it
	{
		std::vector<N2Matrix> out(scene->mats.size());
		between(*scene, 0, out.data());
		for (auto& e : scene->small_)
		{
			if (!e.flat || e.mv < 0 || scene->group[e.mv] < 0 || !scene->flats[e.mv].stays)
				continue;
			float a[2], b[2], p[3], q[3];
			const int w = scene->polys[e.poly].moved;
			for (int c = 0; c < 3; c++)
			{
				p[c] = scene->points[e.at].at[c];
				q[c] = p[c] + (w == -1 ? 0 : scene->ways[w + e.lo].by[c]);
			}
			const N2Matrix& proj = scene->projs[scene->group[e.mv]];
			if (onScreen(proj, from(out[e.mv]), q, a) && onScreen(proj, from(scene->mats[e.mv]), p, b) && std::hypot(a[0] - b[0], a[1] - b[1]) > 3)
				fprintf(fly, "%ld part %d kind %d way %d from %.1f %.1f to %.1f %.1f uv %.3f %.3f depth %g\n", scene->step, e.poly, scene->motion[e.mv].kind, w != -1, a[0], a[1], b[0], b[1], scene->points[e.at].uv[0], scene->points[e.at].uv[1], e.depth);
		}
	}
	idasPrepare(*scene, device);
	last = scene;
	static FILE *say = getenv("IDAS_COUNT") ? fopen(getenv("IDAS_COUNT"), "w") : nullptr;	// tests
	if (say && scene->draws)
	{
		static bool first = true;
		if (first && getenv("IDAS_AT"))
			idasAt = atof(getenv("IDAS_AT"));
		first = false;
		const double t1 = now();
		{
			IdasHold lock;
			idasDraw(*scene, 1, device, context);
		}
		const double t2 = now();
		int kinds[4]{}, views = 0, unknown = 0;
		for (size_t i = 0; i < scene->motion.size(); i++)
		{
			kinds[scene->motion[i].kind]++;
			unknown += scene->keys[i] != 0 && scene->motion[i].before < 0;
		}
		for (auto& v : scene->views)
			views += v.moves;
		if (scene->step % 100 == 0)	// at the start of the step everything must be where it was
		{
			std::vector<N2Matrix> out(scene->mats.size());
			between(*scene, 0, out.data());
			for (size_t g = 0; g < scene->views.size(); g++)
				fprintf(say, "  view %zu moves %d side %d from %.2f %.2f %.2f to %.2f %.2f %.2f turn %.5f\n", g, scene->views[g].moves, scene->views[g].side, scene->views[g].p0[0], scene->views[g].p0[1], scene->views[g].p0[2],
						scene->views[g].p1[0], scene->views[g].p1[1], scene->views[g].p1[2], scene->views[g].moves ? dot4(scene->views[g].q0, scene->views[g].q1) : 0);
			for (size_t i = 0; i < out.size(); i++)
			{
				const IdasMotion& o = scene->motion[i];
				if (scene->group[i] < 0)
					continue;
				double most = 0;
				if (o.before >= 0)
					for (int k = 0; k < 16; k++)
						most = std::max(most, (double)std::abs(out[i].mat[k] - scene->matsBefore[o.before].mat[k]));
				if (getenv("IDAS_ALL") ? o.kind != 0 && scene->group[i] == 0 : o.before < 0 || most > 0.01)
					fprintf(say, "  mat %zu group %d kind %d weight %u before %d error %.3f at %.2f %.2f %.2f was %.2f %.2f %.2f\n", i, scene->group[i], o.kind, scene->weight[i], o.before, most, scene->mats[i].mat[12], scene->mats[i].mat[13], scene->mats[i].mat[14],
							out[i].mat[12], out[i].mat[13], out[i].mat[14]);
			}
		}
		fprintf(say, "  ways %zu small %zu points %zu\n", scene->ways.size(), scene->small_.size(), scene->points.size());
		if (getenv("IDAS_LIGHTS") && scene->step >= atoi(getenv("IDAS_LIGHTS")))
			for (size_t m = 0; m < scene->lights.size(); m++)
				for (int i = 0; i < scene->lights[m].lightCount; i++)
				{
					const N2Light& l = scene->lights[m].lights[i];
					fprintf(say, "  light %zu.%d before %d view %d parallel %d route %d mode %d %d use %d %d %d %d color %.3f %.3f %.3f dir %.3f %.3f %.3f pos %.2f %.2f %.2f dist %.3f %.3f angle %.3f %.3f\n", m, i, scene->lightMotion[m * 16 + i].before, scene->lightMotion[m * 16 + i].view,
							l.parallel, l.routing, l.dmode, l.smode, l.diffuse[0], l.diffuse[1], l.specular[0], l.specular[1], l.color[0], l.color[1], l.color[2], l.direction[0], l.direction[1], l.direction[2],
							l.position[0], l.position[1], l.position[2], l.attnDistA, l.attnDistB, l.attnAngleA, l.attnAngleB);
				}
		setvbuf(say, nullptr, _IONBF, 0);
		fprintf(say, "%ld draws %d of %d parts, %d twins, %zu ops, record %.2f compare %.2f draw %.2f ms, mats %zu still %d view %d moves %d blend %d new %d, views %zu moving %d\n", scene->step, scene->draws, scene->parts, scene->twins,
				scene->ops.size(), scene->took, t1 - t0, t2 - t1, scene->mats.size(), kinds[0], kinds[1], kinds[2], kinds[3], unknown, scene->views.size(), views);
	}
	if (!idasThreaded)
	{
		IdasHold lock;
		idasDraw(*scene, idasAt, device, context);
		context->Flush();	// nobody shows it, so nothing else would send it off. The driver waits for that sooner or later when textures are made
	}
	scene->shown = now() / 1000;
	std::lock_guard<std::mutex> lock(idasReadyLock);
	idasReady = std::move(scene);
	idasReadyNew.notify_all();
}
