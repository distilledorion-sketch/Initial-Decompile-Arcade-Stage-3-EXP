// IDAS_PC: a picture of the game as a list of drawing commands that can be drawn as often as wanted, at any moment between two steps of the game.
// The renderer draws once per step into the recorder below, which keeps only what changes anything. Drawing the scene is then a matter of running down the list,
// with fresh positions for everything that moves. The game itself knows nothing of it.
#pragma once
#include <windows.h>
#include <d3d11.h>
#include <array>
#include <atomic>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <unordered_map>
#include "windows/comptr.h"
#include "hw/pvr/ta_ctx.h"

struct IdasPoly	// one part of the picture, as the vertex shader reads it
{
	int mv, normal, proj, lights;
	int envMapping[2];
	int bumpMapping;
	int number;
	float gloss[2];
	int constantColor[2];
	float nearPlane;
	int moved, clock;	// where its points have come from (plus the number of the point; -1: they stay), and where the time stands
	int pad;
};

struct IdasOp
{
	u8 kind, slot;
	u16 count;
	u32 a, b, c;
	void *p, *q;
};

struct IdasMotion	// how one matrix came from the step before
{
	enum Kind : u8 { Still, WithView, Moves, Blend } kind = Still;
	int view = -1;
	double q0[4], q1[4], p0[3], p1[3], s0[3], s1[3];	// turned, placed and scaled in the world
	double inverse[12];	// of the matrix as it is now
	int before = -1;
};
struct IdasView	// the camera of one group of parts (the road, the mirror, the instruments)
{
	bool moves = false;
	int side = 1;
	double q0[4], q1[4], p0[3], p1[3];
	double inverse1[12];
};

struct IdasLight { int before = -1, view = -1; };	// the same light in the step before, or the camera it stays behind with

struct IdasScene
{
	~IdasScene();
	std::vector<IdasOp> ops;
	std::vector<u8> data;
	std::vector<IUnknown *> refs;
	std::vector<IdasPoly> polys;
	std::vector<N2Matrix> mats, matsBefore;
	std::vector<u64> keys;	// what is drawn with each matrix, to find it again in the next step
	std::vector<u32> weight;
	std::vector<int> group;
	std::vector<N2Matrix> projs;
	std::vector<std::vector<int>> projAt;	// where each of them stands among the matrices
	struct Zoom { int at; N2Matrix before; };
	std::vector<Zoom> zooms;
	std::vector<IdasMotion> motion;
	struct Flat { bool is = false, stays = false; float at[3]{}, depth = 0, pace[2]{}; };	// text and pictures on the screen
	std::vector<Flat> flats;	// for each matrix
	std::vector<IdasView> views;
	ComPtr<ID3D11Buffer> vertexBuffer, partBuffer, indexBuffer, volumeBuffer, volumePartBuffer;
	std::vector<N2LightModel> lights, lightsBefore;	// they stand in the picture, like everything else
	std::vector<IdasLight> lightMotion;	// 16 for each model
	struct Normal { int normal, mv, before; };
	std::vector<Normal> normals;	// matrices only for the direction of surfaces (or for where a light falls on them), the matrix of the same part, and what it was in the step before
	struct Small { u64 key; int poly, mv, lo, n, at; u64 where; bool anew; u64 kind; float pace[2]{}, depth = 0; bool flat = false; };	// flat: all its points equally far from the camera
	std::vector<Small> small_;	// parts with few points, and those points
	struct Point { float at[3], uv[2]; };
	std::vector<Point> points;
	struct Way { float by[3], none, uv[2], none2[2]; };
	std::vector<Way> ways;
	ComPtr<ID3D11Buffer> polyBuffer, wayBuffer;
	ComPtr<ID3D11ShaderResourceView> polyView, wayView;
	ComPtr<ID3D11ShaderResourceView> picture;	// what it is drawn into; for a plain picture all there is
	bool plain = false, cut = true;
	float aspect = 4.f / 3, shiftX = 0, shiftY = 0;
	int draws = 0, parts = 0, twins = 0;
	u32 at = 0, stride = 0, format = 0;	// where the board would keep this picture, bytes per line, and how it writes the colours
	double time = 0, shown = 0;	// when the board began this step, and when the scene was ready (seconds)
	long step = 0;
	double took = 0;	// ms to record it
	void hold(IUnknown *p) { if (p != nullptr) { p->AddRef(); refs.push_back(p); } }
};

class IdasRecorder final : public ID3D11DeviceContext
{
public:
	void begin(ID3D11Device *device, const rend_context& ctx);
	std::shared_ptr<IdasScene> end();
	void part(const PolyParam& pp, u32 number);	// everything drawn from now on belongs to this part
	void part(int mv, int proj, u32 number = 0);
	void volumePoints(u32 first, u32 count);	// these points belong to the present part
	void plainPart(u32 number);	// not moved by the graphics chip; only its number counts
	void forget();	// the renderer is going away

	HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **p) override { *p = nullptr; return E_NOINTERFACE; }
	ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
	ULONG STDMETHODCALLTYPE Release() override { return 1; }
	void STDMETHODCALLTYPE GetDevice(ID3D11Device **p) override { *p = nullptr; }
	HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT *, void *) override { return E_NOTIMPL; }
	HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void *) override { return E_NOTIMPL; }
	HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown *) override { return E_NOTIMPL; }
#include "idas_unused.inc"

	void STDMETHODCALLTYPE VSSetConstantBuffers(UINT slot, UINT n, ID3D11Buffer *const *b) override;
	void STDMETHODCALLTYPE PSSetConstantBuffers(UINT slot, UINT n, ID3D11Buffer *const *b) override;
	void STDMETHODCALLTYPE PSSetShaderResources(UINT slot, UINT n, ID3D11ShaderResourceView *const *v) override;
	void STDMETHODCALLTYPE PSSetSamplers(UINT slot, UINT n, ID3D11SamplerState *const *s) override;
	void STDMETHODCALLTYPE PSSetShader(ID3D11PixelShader *s, ID3D11ClassInstance *const *, UINT) override { want.ps = s; }
	void STDMETHODCALLTYPE VSSetShader(ID3D11VertexShader *s, ID3D11ClassInstance *const *, UINT) override { want.vs = s; }
	void STDMETHODCALLTYPE DrawIndexed(UINT count, UINT first, INT base) override;
	void STDMETHODCALLTYPE Draw(UINT count, UINT first) override;
	HRESULT STDMETHODCALLTYPE Map(ID3D11Resource *r, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE *m) override;
	void STDMETHODCALLTYPE Unmap(ID3D11Resource *r, UINT) override;
	void STDMETHODCALLTYPE IASetInputLayout(ID3D11InputLayout *l) override { want.layout = l; }
	void STDMETHODCALLTYPE IASetVertexBuffers(UINT slot, UINT n, ID3D11Buffer *const *b, const UINT *stride, const UINT *offset) override;
	void STDMETHODCALLTYPE IASetIndexBuffer(ID3D11Buffer *, DXGI_FORMAT, UINT) override {}
	void STDMETHODCALLTYPE IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY t) override { want.topology = t; }
	void STDMETHODCALLTYPE OMSetRenderTargets(UINT n, ID3D11RenderTargetView *const *v, ID3D11DepthStencilView *d) override;
	void STDMETHODCALLTYPE OMSetRenderTargetsAndUnorderedAccessViews(UINT n, ID3D11RenderTargetView *const *v, ID3D11DepthStencilView *d, UINT first, UINT m,
			ID3D11UnorderedAccessView *const *u, const UINT *counts) override;
	void STDMETHODCALLTYPE OMSetBlendState(ID3D11BlendState *s, const FLOAT *, UINT) override { want.blend = s; }
	void STDMETHODCALLTYPE OMSetDepthStencilState(ID3D11DepthStencilState *s, UINT ref) override { want.depth = s; want.ref = ref; }
	void STDMETHODCALLTYPE RSSetState(ID3D11RasterizerState *s) override { want.raster = s; }
	void STDMETHODCALLTYPE RSSetViewports(UINT, const D3D11_VIEWPORT *v) override { want.viewport = *v; }
	void STDMETHODCALLTYPE RSSetScissorRects(UINT, const D3D11_RECT *r) override { want.scissor = *r; }
	void STDMETHODCALLTYPE ClearRenderTargetView(ID3D11RenderTargetView *v, const FLOAT c[4]) override;
	void STDMETHODCALLTYPE ClearDepthStencilView(ID3D11DepthStencilView *v, UINT flags, FLOAT depth, UINT8 stencil) override;

private:
	struct State
	{
		ID3D11VertexShader *vs;
		ID3D11PixelShader *ps;
		ID3D11InputLayout *layout;
		ID3D11BlendState *blend;
		ID3D11DepthStencilState *depth;
		ID3D11RasterizerState *raster;
		ID3D11Buffer *vscb[3], *pscb[3];
		ID3D11ShaderResourceView *srv[8];
		ID3D11SamplerState *sampler[8];
		UINT stride, ref;
		D3D11_PRIMITIVE_TOPOLOGY topology;
		D3D11_VIEWPORT viewport;
		D3D11_RECT scissor;
	} want, have;
	static void unused(const char *what);
	IdasOp& op(int kind, int slot = 0, void *p = nullptr);
	ID3D11Buffer *real(ID3D11Buffer *b);
	void flush();
	u32 keep(const void *p, size_t n);

	ID3D11Device *device = nullptr;
	const rend_context *ctx = nullptr;
	std::shared_ptr<IdasScene> scene;
	int now = 0;
	long long began = 0;
	std::vector<u32> partOf, volumePartOf, index;	// of every point the part it belongs to; the points in the order they are drawn
	std::vector<u32> extraPart;
	std::vector<Vertex> extra;	// points that belong to more than one part, once more
	std::unordered_map<u64, u32> twins;
	std::unordered_map<const void *, int> known;	// parts already in the list
	bool joins = false;	// nothing was set since the last part: the next one goes along with it
	std::vector<u8> scratch;
	struct Constant { u64 a, b; bool operator==(const Constant& o) const { return a == o.a && b == o.b; } };
	struct Hash { size_t operator()(const Constant& c) const { return c.a; } };
	std::unordered_map<Constant, ComPtr<ID3D11Buffer>, Hash> constants;	// small buffers with the same content exist once
	std::unordered_map<ID3D11Resource *, ID3D11Buffer *> written;
};

extern IdasRecorder idasRecorder;
extern std::recursive_mutex idasGpu;	// whoever uses the graphics card's own context holds this
extern std::atomic<int> idasWanted;	// somebody waits for it: the painter lets go for a moment
struct IdasHold
{
	IdasHold() { idasWanted++; idasGpu.lock(); }
	~IdasHold() { idasGpu.unlock(); if (!off) idasWanted--; }
	void done() { if (!off) { off = true; idasWanted--; } }	// has it now
	bool off = false;
	IdasHold(const IdasHold&) = delete;
};
extern bool idasThreaded;	// scenes are drawn by a thread of their own, not at once
extern std::mutex idasReadyLock;
extern std::condition_variable idasReadyNew;
extern std::shared_ptr<IdasScene> idasReady;	// the last picture of the game
extern double idasStepTime, idasAt;	// when the present step of the board began; tests: the moment that is drawn
extern long idasStep;
void idasShow(std::shared_ptr<IdasScene> scene, ID3D11Device *device, ID3D11DeviceContext *context);

void idasCompare(IdasScene& scene, const IdasScene *before);	// finds out how everything moved
void idasDraw(IdasScene& scene, double t, ID3D11Device *device, ID3D11DeviceContext *context);	// t: 0 = the step before, 1 = this one
void idasDrawEnd();
void idasPrepare(IdasScene& s, ID3D11Device *device);
