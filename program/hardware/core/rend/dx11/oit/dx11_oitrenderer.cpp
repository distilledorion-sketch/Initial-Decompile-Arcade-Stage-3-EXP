/*
	Copyright 2021 flyinghead

	This file is part of Flycast.

    Flycast is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 2 of the License, or
    (at your option) any later version.

    Flycast is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Flycast.  If not, see <https://www.gnu.org/licenses/>.
*/
#include <algorithm>
#include "types.h"
#include "hw/pvr/Renderer_if.h"
#include <d3d11.h>
#include "../dx11context.h"
#include "../dx11_renderer.h"
#include "rend/transform_matrix.h"
#include "../dx11_texture.h"
#include "dx11_oitshaders.h"
#include "../dx11_renderstate.h"
#include "dx11_oitbuffers.h"
#include "dx11_oitshaders.h"

const D3D11_INPUT_ELEMENT_DESC MainLayout[]
{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, (UINT)offsetof(Vertex, x), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "COLOR",    0, DXGI_FORMAT_B8G8R8A8_UNORM, 0, (UINT)offsetof(Vertex, col), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "COLOR",    1, DXGI_FORMAT_B8G8R8A8_UNORM, 0, (UINT)offsetof(Vertex, spc), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,   0, (UINT)offsetof(Vertex, u),  D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "COLOR",    2, DXGI_FORMAT_B8G8R8A8_UNORM, 0, (UINT)offsetof(Vertex, col1), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "COLOR",    3, DXGI_FORMAT_B8G8R8A8_UNORM, 0, (UINT)offsetof(Vertex, spc1), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT,   0, (UINT)offsetof(Vertex, u1),  D3D11_INPUT_PER_VERTEX_DATA, 0 },
	// Naomi 2
	{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, (UINT)offsetof(Vertex, nx),  D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "PART",     0, DXGI_FORMAT_R32_UINT, 1, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },	// IDAS_PC
};

struct DX11OITRenderer : public DX11Renderer
{
	struct PixelPolyConstants
	{
		float clipTest[4];
		int blend_mode0[2];
		int blend_mode1[2];
		float paletteIndex;
		float trilinearAlpha;

		// two volume mode
		int shading_instr0;
		int shading_instr1;
		int fog_control0;
		int fog_control1;
		int use_alpha0;
		int use_alpha1;
		int ignore_tex_alpha0;
		int ignore_tex_alpha1;
		float hides;	// IDAS_PC
	};

	bool Init() override
	{
		if (!DX11Renderer::Init())
			return false;
		pxlPolyConstants.reset();
		D3D11_BUFFER_DESC desc{};
		desc.Usage = D3D11_USAGE_DYNAMIC;
		desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		desc.ByteWidth = sizeof(PixelPolyConstants);
		desc.ByteWidth = (((desc.ByteWidth - 1) >> 4) + 1) << 4;
		bool success = SUCCEEDED(device->CreateBuffer(&desc, nullptr, &pxlPolyConstants.get()));

		shaders.init(device, DX11Context::Instance()->getCompiler());
		buffers.init(device, deviceContext);
		pixelBufferSize = config::PixelBufferSize;
		ComPtr<ID3DBlob> blob = shaders.getVertexShaderBlob();
		mainInputLayout.reset();
		success = SUCCEEDED(device->CreateInputLayout(MainLayout, std::size(MainLayout), blob->GetBufferPointer(), blob->GetBufferSize(), &mainInputLayout.get())) && success;

		blob = shaders.getFinalVertexShaderBlob();
		success = SUCCEEDED(device->CreateInputLayout(MainLayout, 0, blob->GetBufferPointer(), blob->GetBufferSize(), &finalInputLayout.get())) && success;

		return success;
	}

	void resizeInternal(u32 width, u32 height)
	{
		if (width > maxWidth || height > maxHeight || opaqueTex == nullptr)
		{
			maxWidth = std::max(maxWidth, width);
			maxHeight = std::max(maxHeight, height);
			buffers.resize(maxWidth, maxHeight);

			createTexAndRenderTarget(opaqueTex, opaqueRenderTarget, maxWidth, maxHeight);
			multipassTex.reset();
			multipassRenderTarget.reset();
			multipassTextureView.reset();
			opaqueTextureView.reset();
			D3D11_SHADER_RESOURCE_VIEW_DESC viewDesc{};
			viewDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
			viewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			viewDesc.Texture2D.MipLevels = 1;
			device->CreateShaderResourceView(opaqueTex, &viewDesc, &opaqueTextureView.get());

			// For depth pass. Use a 32-bit format for depth to avoid loss of precision
			createDepthTexAndView(depthStencilTex2, depthStencilView2, maxWidth, maxHeight, DXGI_FORMAT_R32G8X24_TYPELESS, D3D11_BIND_SHADER_RESOURCE);
			stencilView.reset();
			viewDesc.Format = DXGI_FORMAT_X32_TYPELESS_G8X24_UINT;
			device->CreateShaderResourceView(depthStencilTex2, &viewDesc, &stencilView.get());

			depthView.reset();
			viewDesc.Format = DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
			device->CreateShaderResourceView(depthStencilTex2, &viewDesc, &depthView.get());

			createDepthTexAndView(depthTex, depthTexView, maxWidth, maxHeight, DXGI_FORMAT_R32G8X24_TYPELESS);
		}
		else if (!depthTex)
			createDepthTexAndView(depthTex, depthTexView, maxWidth, maxHeight, DXGI_FORMAT_R32G8X24_TYPELESS);
	}

	void resize(int width, int height) override
	{
		DX11Renderer::resize(width, height);
		depthTexView.reset();
		depthTex.reset();
		resizeInternal(width, height);
	}

	void setRTTSize(int width, int height) override
	{
		resizeInternal(width, height);
	}

	void Term() override
	{
		finalInputLayout.reset();
		mainInputLayout.reset();
		multipassTextureView.reset();
		multipassRenderTarget.reset();
		multipassTex.reset();
		opaqueTextureView.reset();
		opaqueRenderTarget.reset();
		opaqueTex.reset();
		shaders.term();
		buffers.term();
		maxWidth = maxHeight = 0;
		DX11Renderer::Term();
	}

	template <u32 Type, bool SortingEnabled, DX11OITShaders::Pass pass>
	void setRenderState(const PolyParam *gp, int polyNumber)
	{
		// IDAS_PC: solid parts leave only their depth in the first pass. All of them do it alike then, and need not be drawn one by one
		const bool onlyDepth = pass == DX11OITShaders::Depth && Type != ListType_Punch_Through;
		const bool gouraud = onlyDepth || gp->pcw.Gouraud;
		ComPtr<ID3D11VertexShader> vertexShader = shaders.getVertexShader(gouraud, gp->isNaomi2(), false, pass != DX11OITShaders::Depth);
		deviceContext->VSSetShader(vertexShader, nullptr, 0);

		PixelPolyConstants constants{};
		if (gp->pcw.Texture && gp->tsp.FilterMode > 1 && Type != ListType_Punch_Through && gp->tcw.MipMapped == 1)
		{
			constants.trilinearAlpha = 0.25f * (gp->tsp.MipMapD & 0x3);
			if (gp->tsp.FilterMode == 2)
				// Trilinear pass A
				constants.trilinearAlpha = 1.f - constants.trilinearAlpha;
		}
		else
			constants.trilinearAlpha = 1.f;
		constants.hides = pass == DX11OITShaders::Color && (Type == ListType_Punch_Through || gp->isp.DepthMode == 6 || gp->isp.DepthMode == 4) ? 1.f : 0.f;

		Rect clip_rect;
		TileClipping clipmode = setTileClip(gp->tileclip, clip_rect);
		int gpuPalette = gp->texture == nullptr || !gp->texture->gpuPalette ? 0
				: gp->tsp.FilterMode + 1;
		if (gpuPalette != 0)
		{
			if (config::TextureFiltering == 1)
				gpuPalette = 1; // force nearest
			else if (config::TextureFiltering == 2)
				gpuPalette = 2; // force linear
		}

		// Two volumes mode only supported for OP and PT
		bool two_volumes_mode = (gp->tsp1.full != (u32)-1) && Type != ListType_Translucent;
		bool useTexture;

		ComPtr<ID3D11PixelShader> pixelShader;
		if (pass == DX11OITShaders::Depth)
		{
			useTexture = Type == ListType_Punch_Through ? gp->pcw.Texture : false;
			pixelShader = shaders.getShader(
					useTexture,
					!onlyDepth && gp->tsp.UseAlpha,
					!onlyDepth && (gp->tsp.IgnoreTexA || gp->tcw.PixelFmt == Pixel565),
					0,
					false,
					2,
					false,
					false,
					onlyDepth ? 0 : gpuPalette,
					gouraud,
					useTexture,
					clipmode == TileClipping::Inside,
					!onlyDepth && two_volumes_mode,
					pass);
		}
		else
		{
			bool color_clamp = gp->tsp.ColorClamp && (rendContext->fog_clamp_min.full != 0 || rendContext->fog_clamp_max.full != 0xffffffff);

			int fog_ctrl = config::Fog ? gp->tsp.FogCtrl : 2;
			useTexture = gp->pcw.Texture;

			pixelShader = shaders.getShader(
					useTexture,
					gp->tsp.UseAlpha,
					gp->tsp.IgnoreTexA || gp->tcw.PixelFmt == Pixel565,
					gp->tsp.ShadInstr,
					gp->pcw.Offset,
					fog_ctrl,
					gp->tcw.PixelFmt == PixelBumpMap,
					color_clamp,
					gpuPalette,
					gp->pcw.Gouraud,
					Type == ListType_Punch_Through,
					clipmode == TileClipping::Inside,
					two_volumes_mode,
					pass);

		}
		deviceContext->PSSetShader(pixelShader, nullptr, 0);

		if (gpuPalette != 0)
		{
			if (gp->tcw.PixelFmt == PixelPal4)
				constants.paletteIndex = (float)(gp->tcw.PalSelect << 4);
			else
				constants.paletteIndex = (float)((gp->tcw.PalSelect >> 4) << 8);
		}

		if (clipmode == TileClipping::Inside)
		{
			constants.clipTest[0] = (float)clip_rect.origin.x;
			constants.clipTest[1] = (float)clip_rect.origin.y;
			constants.clipTest[2] = (float)clip_rect.bottomRight().x;
			constants.clipTest[3] = (float)clip_rect.bottomRight().y;
		}
		if (two_volumes_mode)
		{
			constants.blend_mode0[0] = gp->tsp.SrcInstr;	// IDAS_PC: nobody else reads it
			constants.blend_mode0[1] = gp->tsp.DstInstr;
			constants.blend_mode1[0] = gp->tsp1.SrcInstr;
			constants.blend_mode1[1] = gp->tsp1.DstInstr;
			constants.shading_instr0 = gp->tsp.ShadInstr;
			constants.shading_instr1 = gp->tsp1.ShadInstr;
			constants.fog_control0 = gp->tsp.FogCtrl;
			constants.fog_control1 = gp->tsp1.FogCtrl;
			constants.use_alpha0 = gp->tsp.UseAlpha;
			constants.use_alpha1 = gp->tsp1.UseAlpha;
			constants.ignore_tex_alpha0 = gp->tsp.IgnoreTexA;
			constants.ignore_tex_alpha1 = gp->tsp1.IgnoreTexA;
		}
		D3D11_MAPPED_SUBRESOURCE mappedSubres;
		deviceContext->Map(pxlPolyConstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubres);
		memcpy(mappedSubres.pData, &constants, sizeof(constants));
		deviceContext->Unmap(pxlPolyConstants, 0);

		if (pass == DX11OITShaders::Color)
			// Apparently punch-through polys support blending, or at least some combinations
			deviceContext->OMSetBlendState(blendStates.getState(true, gp->tsp.SrcInstr, gp->tsp.DstInstr), nullptr, 0xffffffff);

		if (useTexture)
		{
			for (int i = 0; i < 2; i++)
			{
				DX11Texture *texture = (DX11Texture *)(i == 0 ? gp->texture : gp->texture1);
				if (texture == nullptr)
					continue;
				int slot = i == 0 ? 0 : 3;
				deviceContext->PSSetShaderResources(slot, 1, &texture->textureView.get());
				TSP tsp = i == 0 ? gp->tsp : gp->tsp1;
				bool linearFiltering;
				if (gpuPalette != 0)
					linearFiltering = false;
				else if (config::TextureFiltering == 0)
					linearFiltering = tsp.FilterMode != 0;
				else if (config::TextureFiltering == 1)
					linearFiltering = false;
				else
					linearFiltering = true;
		        auto sampler = samplers->getSampler(linearFiltering, tsp.ClampU, tsp.ClampV, tsp.FlipU, tsp.FlipV, Type == ListType_Punch_Through);
		        deviceContext->PSSetSamplers(slot, 1, &sampler.get());
			}
		}

		setCullMode(gp->isp.CullMode);

		//set Z mode, only if required
		int zfunc;
		if (Type == ListType_Punch_Through || SortingEnabled)
			zfunc = 6; // GEQ
		else
			zfunc = gp->isp.DepthMode;

		bool zwriteEnable;
		// Z Write Disable seems to be ignored for punch-through.
		// Fixes Worms World Party, Bust-a-Move 4 and Re-Volt
		if (Type == ListType_Punch_Through)
			zwriteEnable = true;
		else
			zwriteEnable = !gp->isp.ZWriteDis;

		bool needStencil = config::ModifierVolumes && pass == DX11OITShaders::Depth && Type != ListType_Translucent;
		const u32 stencil = (gp->pcw.Shadow != 0) ? 0x80 : 0;
		deviceContext->OMSetDepthStencilState(depthStencilStates.getState(true, zwriteEnable, zfunc, needStencil), stencil);

		if (gp->isNaomi2())
			idasRecorder.part(*gp, polyNumber);
		else
			idasRecorder.plainPart(polyNumber);
	}

	template <u32 Type, bool SortingEnabled, DX11OITShaders::Pass pass>
	void drawList(const std::vector<PolyParam>& gply, int first, int count)
	{
		if (count == 0)
			return;
		deviceContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

		const PolyParam *params = &gply[first];

		u32 firstVertexIdx = Type == ListType_Translucent ? rendContext->idx[gply[0].first] : 0;
		if (pass == DX11OITShaders::OIT)
		{
			// IDAS_PC: every point is sorted by its depth later, so the order does not matter here. The card has to stop after each drawing command, because all of them write
			// into the same lists. So everything that looks alike goes in one
			struct Key { u32 order; const void *texture; u64 state; u32 clip; };
			static std::vector<Key> keys;
			keys.clear();
			for (int i = 0; i < count; i++)
			{
				const PolyParam& p = params[i];
				if (p.count <= 2)
					continue;
				const u64 state = (u64)(p.tsp.full & 0x03fffff8) << 32 | (u32)(p.pcw.Texture | p.pcw.Offset << 1 | p.pcw.Gouraud << 2 | p.isp.CullMode << 3 | p.isNaomi2() << 5 | p.isp.ZWriteDis << 6 | (p.tcw.PixelFmt == Pixel565) << 7 | p.tcw.MipMapped << 8 | p.pcw.Shadow << 9);
				keys.push_back({ (u32)i, p.pcw.Texture ? p.texture : nullptr, state, p.tileclip });
			}
			std::sort(keys.begin(), keys.end(), [](const Key& a, const Key& b) {
				return a.clip != b.clip ? a.clip < b.clip : a.texture != b.texture ? a.texture < b.texture : a.state != b.state ? a.state < b.state : a.order < b.order; });
			for (const Key& k : keys)
			{
				const PolyParam *p = params + k.order;
				setRenderState<Type, SortingEnabled, pass>(p, (int)((p - &gply[0]) << 17) - firstVertexIdx);
				deviceContext->DrawIndexed(p->count, p->first, 0);
			}
			return;
		}
		while (count-- > 0)
		{
			if (params->count > 2)
			{
				if ((Type == ListType_Opaque || (Type == ListType_Translucent && !SortingEnabled)) && params->isp.DepthMode == 0)
				{
					// depthFunc = never
					params++;
					continue;
				}
				setRenderState<Type, SortingEnabled, pass>(params, (int)((params - &gply[0]) << 17) - firstVertexIdx);
				deviceContext->DrawIndexed(params->count, params->first, 0);
			}

			params++;
		}
	}

	// IDAS_PC: 64 volumes with one drawing command instead of two for each, see MV_XOR_BIT. `many` says for each part whether it was drawn here; the others are not of the usual kind
	void drawManyModVols(const ModifierVolumeParam *params, int count, std::vector<char>& many)
	{
		many.assign(count, 0);
		if (!buffers.hasShadows())
			return;
		struct One { int volume; bool open; };
		static std::vector<One> list;
		list.assign(count, {});
		int volume = 0, begin = 0, end = 0, kind = -1;
		bool usual = true;
		for (int i = 0; i < count; i++)
		{
			const ModifierVolumeParam& p = params[i];
			const u32 mode = p.isp.DepthMode;
			const bool open = !p.isp.VolumeLast && mode > 0;
			if (p.count > 0)
			{
				usual = usual && p.isNaomi2() && (kind == -1 || kind == (int)open);
				kind = open;
			}
			list[i] = { volume, open };
			if (mode == 1 || mode == 2)
			{
				usual = usual && mode == 1;
				for (int k = begin; k <= i; k++)
					many[k] = usual;
				usual = true;
				kind = -1;
				volume++;
				begin = end = i + 1;
			}
		}
		int curMVMat = -1, curProjMat = -1, curVolume = -1, batch = 0;
		for (int i = 0; i < end;)
		{
			if (params[i].count == 0 || !many[i])
			{
				i++;
				continue;
			}
			if (list[i].volume / 64 != batch)
			{
				batch = list[i].volume / 64;
				ID3D11InputLayout *layout = finalInputLayout;
				deviceContext->IASetInputLayout(layout);
				deviceContext->VSSetShader(shaders.getFinalVertexShader(), nullptr, 0);
				deviceContext->PSSetShader(shaders.getTrModVolShader(6), nullptr, 0);
				unsigned int stride = sizeof(Vertex), offset = 0;
				deviceContext->IASetVertexBuffers(0, 1, &vertexBuffer.get(), &stride, &offset);
				deviceContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
				setCullMode(0);
				deviceContext->Draw(4, 0);
				stride = 3 * sizeof(float);
				deviceContext->IASetVertexBuffers(0, 1, &modvolBuffer.get(), &stride, &offset);
				deviceContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
				deviceContext->IASetInputLayout(modVolInputLayout);
			}
			deviceContext->VSSetShader(shaders.getMVVertexShader(true), nullptr, 0);
			deviceContext->PSSetShader(shaders.getTrModVolShader(list[i].open ? 5 : 4), nullptr, 0);
			setCullMode(params[i].isp.CullMode);
			const u32 first = params[i].first;
			u32 next = first;
			int k = i;
			for (; k < end; k++)
			{
				const ModifierVolumeParam& p = params[k];
				if (p.count == 0)
					continue;
				if (!many[k] || p.first != next || list[k].open != list[i].open || p.isp.CullMode != params[i].isp.CullMode || list[k].volume / 64 != batch)
					break;
				if (p.mvMatrix != curMVMat || p.projMatrix != curProjMat || list[k].volume != curVolume)
				{
					curMVMat = p.mvMatrix;
					curProjMat = p.projMatrix;
					curVolume = list[k].volume;
					idasRecorder.part(p.mvMatrix, p.projMatrix, curVolume);
				}
				idasRecorder.volumePoints(p.first * 3, p.count * 3);
				next = p.first + p.count;
			}
			deviceContext->Draw((next - first) * 3, first * 3);
			i = k;
		}
	}

	template<bool Transparent>
	void drawModVols(int first, int count, const ModifierVolumeParam *modVolParams)
	{
		if (count == 0 || rendContext->modtrig.empty() || !config::ModifierVolumes)
			return;

		deviceContext->IASetInputLayout(modVolInputLayout);
	    unsigned int stride = 3 * sizeof(float);
	    unsigned int offset = 0;
		deviceContext->IASetVertexBuffers(0, 1, &modvolBuffer.get(), &stride, &offset);
		deviceContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		if (!Transparent)
			deviceContext->PSSetShader(shaders.getModVolShader(), nullptr, 0);
		deviceContext->RSSetScissorRects(1, &scissorRect);

		const ModifierVolumeParam *params = &modVolParams[first];
		int mod_base = -1;
		int curMVMat = -1;
		int curProjMat = -1;
		int volume = 0, curVolume = -1;	// IDAS_PC
		static std::vector<char> many;
		if (Transparent)
			drawManyModVols(params, count, many);

		for (int cmv = 0; cmv < count; cmv++)
		{
			const ModifierVolumeParam& param = params[cmv];

			u32 mv_mode = param.isp.DepthMode;

			if (Transparent && many[cmv])
			{
				if (mv_mode == 1)
					volume++;
				continue;
			}
			if (mod_base == -1)
				mod_base = param.first;

			if (param.count > 0)
			{
				if (param.isNaomi2() && (param.mvMatrix != curMVMat || param.projMatrix != curProjMat || volume != curVolume))
				{
					curVolume = volume;
					curMVMat = param.mvMatrix;
					curProjMat = param.projMatrix;
					idasRecorder.part(param.mvMatrix, param.projMatrix, volume);
				}
				deviceContext->VSSetShader(shaders.getMVVertexShader(param.isNaomi2()), nullptr, 0);
				if (Transparent)
				{
					if (!param.isp.VolumeLast && mv_mode > 0)
						// OR'ing (open volume or quad)
						deviceContext->PSSetShader(shaders.getTrModVolShader(DepthStencilStates::Or), nullptr, 0);
					else
						// XOR'ing (closed volume)
						deviceContext->PSSetShader(shaders.getTrModVolShader(DepthStencilStates::Xor), nullptr, 0);
				}
				else
				{
					if (!param.isp.VolumeLast && mv_mode > 0)
						// OR'ing (open volume or quad)
						deviceContext->OMSetDepthStencilState(depthStencilStates.getMVState(DepthStencilStates::Or), 2);
					else
						// XOR'ing (closed volume)
						deviceContext->OMSetDepthStencilState(depthStencilStates.getMVState(DepthStencilStates::Xor), 0);
				}
				setCullMode(param.isp.CullMode);
				deviceContext->Draw(param.count * 3, param.first * 3);
			}

			if (mv_mode == 1 || mv_mode == 2)
			{
				// Sum the area
				if (Transparent)
					deviceContext->PSSetShader(shaders.getTrModVolShader(mv_mode == 1 ? DepthStencilStates::Inclusion : DepthStencilStates::Exclusion), nullptr, 0);
				else
					deviceContext->OMSetDepthStencilState(depthStencilStates.getMVState(mv_mode == 1 ? DepthStencilStates::Inclusion : DepthStencilStates::Exclusion), 1);
				deviceContext->Draw((param.first + param.count - mod_base) * 3, mod_base * 3);
				mod_base = -1;
				volume++;
			}
		}

		// Restore main input layout and vertex buffers
		deviceContext->IASetInputLayout(mainInputLayout);
	    stride = sizeof(Vertex);
	    offset = 0;
		deviceContext->IASetVertexBuffers(0, 1, &vertexBuffer.get(), &stride, &offset);
	}

	void renderABuffer(bool lastPass)
	{
		if (!lastPass)
			deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &multipassRenderTarget.get(), nullptr, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
		else if (rendContext->isRTT)
			deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &rttRenderTarget.get(), nullptr, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
		else
			deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &fbRenderTarget.get(), nullptr, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
		deviceContext->OMSetBlendState(blendStates.getState(false), nullptr, 0xffffffff);
		deviceContext->PSSetShaderResources(0, 1, &opaqueTextureView.get());
        auto sampler = samplers->getSampler(false);
        deviceContext->PSSetSamplers(0, 1, &sampler.get());
		deviceContext->RSSetScissorRects(1, &scissorRect);
		deviceContext->OMSetDepthStencilState(depthStencilStates.getState(false, false, 0, false), 0);
		setCullMode(0);

		deviceContext->IASetInputLayout(finalInputLayout);
		deviceContext->VSSetShader(shaders.getFinalVertexShader(), nullptr, 0);
		deviceContext->PSSetShader(shaders.getFinalShader(dithering && lastPass), nullptr, 0);

		deviceContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
		deviceContext->Draw(4, 0);
	}

	void drawStrips()
	{
		{
			// tr_poly_params
			std::vector<u32> trPolyParams(rendContext->global_param_tr.size() * 2);
			int i = 0;
			for (const PolyParam& pp : rendContext->global_param_tr)
			{
				trPolyParams[i++] = (pp.tsp.full & 0xffff00c0) | ((pp.isp.full >> 16) & 0xe400) | ((pp.pcw.full >> 7) & 1);
				trPolyParams[i++] = pp.tsp1.full;
			}
			u32 newSize = (u32)(trPolyParams.size() * sizeof(u32));
			if (newSize > 0)
			{
				// IDAS_PC: one of its own for every picture
				D3D11_BUFFER_DESC desc{ newSize, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, sizeof(u32) * 2 };
				D3D11_SUBRESOURCE_DATA data{ trPolyParams.data() };
				trPolyParamsBufferView.reset();
				trPolyParamsBuffer.reset();
				if (FAILED(device->CreateBuffer(&desc, &data, &trPolyParamsBuffer.get()))
						|| FAILED(device->CreateShaderResourceView(trPolyParamsBuffer, nullptr, &trPolyParamsBufferView.get())))
					WARN_LOG(RENDERER, "TR poly params buffer creation failed");
				deviceContext->PSSetShaderResources(5, 1, &trPolyParamsBufferView.get());
			}
		}

		buffers.bind();
		deviceContext->ClearDepthStencilView(depthTexView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 0.f, 0);
		deviceContext->ClearDepthStencilView(depthStencilView2, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 0.f, 0);
		if (rendContext->clearFramebuffer && !rendContext->isRTT)
		{
			float colors[4];
			VO_BORDER_COL.getRGBColor(colors);
			colors[3] = 1.f;
			deviceContext->ClearRenderTargetView(opaqueRenderTarget, colors);
		}

		RenderPass previous_pass {};
		const int render_pass_count = (int)rendContext->render_passes.size();
		for (int render_pass = 0; render_pass < render_pass_count; render_pass++)
		{
			const RenderPass& current_pass = rendContext->render_passes[render_pass];
			u32 op_count = current_pass.op_count - previous_pass.op_count;
			u32 pt_count = current_pass.pt_count - previous_pass.pt_count;
			u32 tr_count = current_pass.tr_count - previous_pass.tr_count;
			u32 mvo_count = current_pass.mvo_count - previous_pass.mvo_count;
			DEBUG_LOG(RENDERER, "Render pass %d OP %d PT %d TR %d MV %d Tr MV %d autosort %d", render_pass + 1,
					op_count, pt_count, tr_count, mvo_count,
					current_pass.mv_op_tr_shared ? mvo_count : current_pass.mvo_tr_count - previous_pass.mvo_tr_count,
					current_pass.autosort);

			//
			// PASS 1: Geometry pass to update depth and stencil
			//
			// unbind depth/stencil
			ID3D11ShaderResourceView * const nullView = nullptr;
		    deviceContext->PSSetShaderResources(4, 1, &nullView);
		    // disable color writes
			deviceContext->OMSetBlendState(blendStates.getState(false, 0, 0, true), nullptr, 0xffffffff);
			deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &opaqueRenderTarget.get(), depthStencilView2, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);

			drawList<ListType_Opaque, false, DX11OITShaders::Depth>(rendContext->global_param_op, previous_pass.op_count, op_count);
			drawList<ListType_Punch_Through, false, DX11OITShaders::Depth>(rendContext->global_param_pt, previous_pass.pt_count, pt_count);
			drawModVols<false>(previous_pass.mvo_count, mvo_count, rendContext->global_param_mvo.data());

			//
			// PASS 2: Render OP and PT to opaque render target
			//
			deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &opaqueRenderTarget.get(), depthTexView, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
		    deviceContext->PSSetShaderResources(4, 1, &stencilView.get());
		    deviceContext->PSSetShaderResources(6, 1, &depthView.get());

			drawList<ListType_Opaque, false, DX11OITShaders::Color>(rendContext->global_param_op, previous_pass.op_count, op_count);
			drawList<ListType_Punch_Through, false, DX11OITShaders::Color>(rendContext->global_param_pt, previous_pass.pt_count, pt_count);
		    deviceContext->PSSetShaderResources(4, 1, &nullView);
		    deviceContext->PSSetShaderResources(6, 1, &nullView);

			//
			// PASS 3: Render TR to a-buffers
			//
			if (current_pass.autosort)
			{
				deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &opaqueRenderTarget.get(), depthTexView, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
			    deviceContext->PSSetShaderResources(4, 1, &depthView.get());
			    // disable color writes
				deviceContext->OMSetBlendState(blendStates.getState(false, 0, 0, true), nullptr, 0xffffffff);
				drawList<ListType_Translucent, true, DX11OITShaders::OIT>(rendContext->global_param_tr, previous_pass.tr_count, tr_count);
				// unbind depth tex
			    deviceContext->PSSetShaderResources(4, 1, &nullView);
			    if (!DX11Context::Instance()->isIntel())
			    {
			    	// Intel Iris Plus 640 just crashes
			    	if (current_pass.mv_op_tr_shared)
			    		drawModVols<true>(previous_pass.mvo_count, mvo_count, rendContext->global_param_mvo.data());
			    	else
			    		drawModVols<true>(previous_pass.mvo_tr_count, current_pass.mvo_tr_count - previous_pass.mvo_tr_count, rendContext->global_param_mvo_tr.data());
			    }
			}
			else
			{
				deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &opaqueRenderTarget.get(), depthTexView, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
				drawList<ListType_Translucent, false, DX11OITShaders::Color>(rendContext->global_param_tr, previous_pass.tr_count, tr_count);
			}
			if (render_pass < render_pass_count - 1)
			{
				//
				// PASS 3b: Geometry pass with TR to update the depth for the next TA render pass
				//
				deviceContext->OMSetRenderTargetsAndUnorderedAccessViews(1, &opaqueRenderTarget.get(), depthStencilView2, 0, D3D11_KEEP_UNORDERED_ACCESS_VIEWS, nullptr, nullptr);
				if (current_pass.autosort)
					drawList<ListType_Translucent, true, DX11OITShaders::Depth>(rendContext->global_param_tr, previous_pass.tr_count, tr_count);
				else
					drawList<ListType_Translucent, false, DX11OITShaders::Depth>(rendContext->global_param_tr, previous_pass.tr_count, tr_count);
				//
				// PASS 3c: Render a-buffer to temporary texture
				//
				if (!multipassTex)
				{
					createTexAndRenderTarget(multipassTex, multipassRenderTarget, width, height);
					multipassTextureView.reset();
					D3D11_SHADER_RESOURCE_VIEW_DESC viewDesc{};
					viewDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
					viewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
					viewDesc.Texture2D.MipLevels = 1;
					device->CreateShaderResourceView(multipassTex, &viewDesc, &multipassTextureView.get());
				}

				renderABuffer(false);
				std::swap(opaqueTex, multipassTex);
				std::swap(opaqueRenderTarget, multipassRenderTarget);
				std::swap(opaqueTextureView, multipassTextureView);
			    deviceContext->PSSetShaderResources(0, 1, &nullView);
				deviceContext->IASetInputLayout(mainInputLayout);

				// Clear the stencil from this pass
				deviceContext->ClearDepthStencilView(depthStencilView2, D3D11_CLEAR_STENCIL, 0.f, 0);
			}

			previous_pass = current_pass;
		}

		//
		// PASS 4: Render a-buffers to screen
		//
		renderABuffer(true);
	}

	bool Render() override
	{
		idasRecorder.begin(device, *rendContext);	// IDAS_PC
		resetContextState();
		bool is_rtt = rendContext->isRTT;

		if (!is_rtt)
			resize(rendContext->framebufferWidth, rendContext->framebufferHeight);
		if (pixelBufferSize != config::PixelBufferSize)
		{
			buffers.init(device, deviceContext);
			pixelBufferSize = config::PixelBufferSize;
		}

		// Make sure to unbind the framebuffer view before setting it as render target
		ID3D11ShaderResourceView *p = nullptr;
	    deviceContext->PSSetShaderResources(0, 1, &p);
	    // To avoid DEVICE_DRAW_RENDERTARGETVIEW_NOT_SET warnings
		deviceContext->OMSetRenderTargets(1, &fbRenderTarget.get(), nullptr);
		if (rendContext->idasNarrow)	// IDAS_PC
		{
			const float black[4]{ 0.f, 0.f, 0.f, 1.f };
			deviceContext->ClearRenderTargetView(fbRenderTarget, black);
		}
		configVertexShader();

		deviceContext->IASetInputLayout(mainInputLayout);

		uploadGeometryBuffers();

		updateFogTexture();
		updatePaletteTexture();

		setupPixelShaderConstants();

		drawStrips();

		if (is_rtt || config::EmulateFramebuffer)
			idasDrawNow();
		if (is_rtt)
		{
			readRttRenderTarget(rendContext->fb_W_SOF1 & VRAM_MASK);
		}
		else if (config::EmulateFramebuffer)
		{
			writeFramebufferToVRAM();
		}
		else
		{
			aspectRatio = getOutputFramebufferAspectRatio();
#ifndef LIBRETRO
			deviceContext->OMSetRenderTargets(1, &DX11Context::Instance()->getRenderTarget().get(), nullptr);
			displayFramebuffer();
			drawOSD();
			renderVideoRouting();
			DX11Context::Instance()->setFrameRendered();
#else
			idasPresent();
#endif
			frameRendered = true;
			frameRenderedOnce = true;
			clearLastFrame = false;
		}

		return !is_rtt;
	}

private:
	Buffers buffers;
	DX11OITShaders shaders;
	ComPtr<ID3D11Texture2D> opaqueTex;
	ComPtr<ID3D11RenderTargetView> opaqueRenderTarget;
	ComPtr<ID3D11ShaderResourceView> opaqueTextureView;
	ComPtr<ID3D11Texture2D> multipassTex;
	ComPtr<ID3D11RenderTargetView> multipassRenderTarget;
	ComPtr<ID3D11ShaderResourceView> multipassTextureView;
	ComPtr<ID3D11ShaderResourceView> stencilView;
	ComPtr<ID3D11ShaderResourceView> depthView;
	ComPtr<ID3D11Texture2D> depthStencilTex2;
	ComPtr<ID3D11DepthStencilView> depthStencilView2;
	ComPtr<ID3D11Buffer> trPolyParamsBuffer;
	ComPtr<ID3D11ShaderResourceView> trPolyParamsBufferView;
	ComPtr<ID3D11InputLayout> mainInputLayout; // FIXME
	ComPtr<ID3D11InputLayout> finalInputLayout;
	int64_t pixelBufferSize = 0;
	u32 maxWidth = 0;
	u32 maxHeight = 0;
};

Renderer *rend_OITDirectX11()
{
	return new DX11OITRenderer();
}
