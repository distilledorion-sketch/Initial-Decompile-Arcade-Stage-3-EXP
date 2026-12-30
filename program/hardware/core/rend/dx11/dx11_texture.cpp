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
#include "dx11_texture.h"
#include "dx11context.h"
#ifdef _WIN32
#include <versionhelpers.h>
#else
static bool IsWindows8OrGreater() { return true; }
#endif

void DX11Texture::UploadToGPU(int width, int height, const u8* temp_tex_buffer, bool mipmapped, bool mipmapsIncluded)
{
	D3D11_TEXTURE2D_DESC desc{};
	desc.Width = width;
	desc.Height = height;
	desc.ArraySize = 1;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	u32 bpp = 2;
	switch (tex_type)
	{
	case TextureType::_5551:
		desc.Format = DXGI_FORMAT_B5G5R5A1_UNORM;
		break;
	case TextureType::_4444:
		desc.Format = DXGI_FORMAT_B4G4R4A4_UNORM;
		break;
	case TextureType::_565:
		desc.Format = DXGI_FORMAT_B5G6R5_UNORM;
		break;
	case TextureType::_8888:
		bpp = 4;
		desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		break;
	case TextureType::_8:
		bpp = 1;
		desc.Format = DXGI_FORMAT_A8_UNORM;
		break;
	default:
		return;
	}
	int mipmapLevels = 1;
	if (mipmapsIncluded)
	{
		mipmapLevels = 0;
		int dim = width;
		while (dim != 0)
		{
			mipmapLevels++;
			dim >>= 1;
		}
	}
	desc.MipLevels = mipmapLevels;

	// IDAS_PC: always a new texture made with its contents, never one written over. Pictures that still show the old one keep it, and the card's own context is not needed
	desc.Usage = D3D11_USAGE_IMMUTABLE;
	std::vector<D3D11_SUBRESOURCE_DATA> data(mipmapLevels);
	for (int i = 0; i < mipmapLevels; i++)
	{
		const u32 w = mipmapLevels == 1 ? width : 1 << i;
		data[mipmapLevels - i - 1] = { temp_tex_buffer, w * bpp, 0 };
		temp_tex_buffer += (1 << (2 * i)) * bpp;
	}
	textureView.reset();
	texture.reset();
	if (FAILED(DX11Context::Instance()->getDevice()->CreateTexture2D(&desc, data.data(), &texture.get()))
			|| FAILED(DX11Context::Instance()->getDevice()->CreateShaderResourceView(texture, nullptr, &textureView.get())))
		ERROR_LOG(RENDERER, "Texture creation failed type %d dim %dx%d mipmap %d (included %d)", tex_type, width, height, mipmapped, mipmapsIncluded);
	verify(textureView != nullptr);
}

// IDAS_PC
namespace
{
struct Made
{
	ComPtr<ID3D11Texture2D> texture;
	ComPtr<ID3D11ShaderResourceView> view;
};
void makeTexture(IdasLarger& job)
{
	D3D11_TEXTURE2D_DESC desc{};
	desc.Width = job.width * job.factor;
	desc.Height = job.height * job.factor;
	desc.MipLevels = job.levels;
	desc.ArraySize = 1;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_IMMUTABLE;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	std::vector<D3D11_SUBRESOURCE_DATA> data(job.levels);
	const u32 *p = job.to.data();
	u32 w = desc.Width, h = desc.Height;
	for (auto& d : data)
	{
		d.pSysMem = p;
		d.SysMemPitch = w * 4;
		p += (size_t)w * h;
		w = std::max(1u, w / 2);
		h = std::max(1u, h / 2);
	}
	auto made = std::make_shared<Made>();
	ID3D11Device *device = DX11Context::Instance()->getDevice();
	if (device != nullptr && SUCCEEDED(device->CreateTexture2D(&desc, data.data(), &made->texture.get()))
			&& SUCCEEDED(device->CreateShaderResourceView(made->texture, nullptr, &made->view.get())))
		job.made = made;
	std::vector<u32>().swap(job.from);
	std::vector<u32>().swap(job.to);
}
const bool makerSet = (idasMakeTexture = makeTexture, true);
}

void DX11Texture::idasTake(IdasLarger& job)
{
	if (job.made == nullptr)
		return;	// no memory left on the card: the original stays
	Made& made = *(Made *)job.made.get();
	texture = made.texture;
	textureView = made.view;
}

#ifndef TARGET_UWP
bool DX11Texture::Force32BitTexture(TextureType type) const
{
	if (!DX11Context::Instance()->textureFormatSupported(type))
		return true;
	if (IsWindows8OrGreater())
		return false;
	// DXGI_FORMAT_B5G5R5A1_UNORM, DXGI_FORMAT_B4G4R4A4_UNORM and DXGI_FORMAT_B5G6R5_UNORM
	// are not supported on Windows 7
	return type == TextureType::_565 || type == TextureType::_5551 || type == TextureType::_4444;
}
#endif

bool DX11Texture::Delete()
{
	if (!BaseTextureCacheData::Delete())
		return false;

	textureView.reset();
	texture.reset();
	return true;
}

void DX11Texture::loadCustomTexture()
{
	u32 size = custom_width * custom_height;
	u8 *p = custom_image_data;
	while (size--)
	{
		// RGBA -> BGRA
		std::swap(p[0], p[2]);
		p += 4;
	}
	CheckCustomTexture();
}

HRESULT Samplers::createSampler(const D3D11_SAMPLER_DESC *desc, ID3D11SamplerState **sampler)
{
	return DX11Context::Instance()->getDevice()->CreateSamplerState(desc, sampler);
}
