/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"

export module PonyEngine.RenderDevice.DXGI:Format;

import std;

import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice::DXGI
{
	/// @brief Format info.
	struct FormatInfo final
	{
		std::string_view engineFormat; ///< Engine format.
		DXGI_FORMAT format; ///< Native format.
		DXGI_FORMAT typelessFormat; ///< Typeless format in the same group. The same native format if there's only one format in a group.
		DXGI_FORMAT srgbFormat; ///< SRGB format variant. UNKNOWN if there's no SRGB variant.
		DXGI_FORMAT depthViewFormat; ///< Depth view format. UNKNOWN if the native format is not a depth format.
		DXGI_FORMAT stencilViewFormat; ///< Stencil view format. UNKNOWN if the native format doesn't have a stencil aspect.
	};

	/// @brief Format infos.
	constexpr std::array FormatInfos
	{
		FormatInfo
		{
			.engineFormat = Format::R32G32B32A32_Float,
			.format = DXGI_FORMAT_R32G32B32A32_FLOAT,
			.typelessFormat = DXGI_FORMAT_R32G32B32A32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32B32A32_Uint,
			.format = DXGI_FORMAT_R32G32B32A32_UINT,
			.typelessFormat = DXGI_FORMAT_R32G32B32A32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32B32A32_Sint,
			.format = DXGI_FORMAT_R32G32B32A32_SINT,
			.typelessFormat = DXGI_FORMAT_R32G32B32A32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32B32_Float,
			.format = DXGI_FORMAT_R32G32B32_FLOAT,
			.typelessFormat = DXGI_FORMAT_R32G32B32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32B32_Uint,
			.format = DXGI_FORMAT_R32G32B32_UINT,
			.typelessFormat = DXGI_FORMAT_R32G32B32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32B32_Sint,
			.format = DXGI_FORMAT_R32G32B32_SINT,
			.typelessFormat = DXGI_FORMAT_R32G32B32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32_Float,
			.format = DXGI_FORMAT_R32G32_FLOAT,
			.typelessFormat = DXGI_FORMAT_R32G32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32_Uint,
			.format = DXGI_FORMAT_R32G32_UINT,
			.typelessFormat = DXGI_FORMAT_R32G32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32G32_Sint,
			.format = DXGI_FORMAT_R32G32_SINT,
			.typelessFormat = DXGI_FORMAT_R32G32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::D32_Float_S8X24_Uint,
			.format = DXGI_FORMAT_D32_FLOAT_S8X24_UINT,
			.typelessFormat = DXGI_FORMAT_R32G8X24_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,
			.stencilViewFormat = DXGI_FORMAT_X32_TYPELESS_G8X24_UINT
		},
		FormatInfo
		{
			.engineFormat = Format::D32_Float,
			.format = DXGI_FORMAT_D32_FLOAT,
			.typelessFormat = DXGI_FORMAT_R32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_R32_FLOAT,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32_Float,
			.format = DXGI_FORMAT_R32_FLOAT,
			.typelessFormat = DXGI_FORMAT_R32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32_Uint,
			.format = DXGI_FORMAT_R32_UINT,
			.typelessFormat = DXGI_FORMAT_R32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R32_Sint,
			.format = DXGI_FORMAT_R32_SINT,
			.typelessFormat = DXGI_FORMAT_R32_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::D24_Unorm_S8_Uint,
			.format = DXGI_FORMAT_D24_UNORM_S8_UINT,
			.typelessFormat = DXGI_FORMAT_R24G8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_R24_UNORM_X8_TYPELESS,
			.stencilViewFormat = DXGI_FORMAT_X24_TYPELESS_G8_UINT
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16B16A16_Float,
			.format = DXGI_FORMAT_R16G16B16A16_FLOAT,
			.typelessFormat = DXGI_FORMAT_R16G16B16A16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16B16A16_Unorm,
			.format = DXGI_FORMAT_R16G16B16A16_UNORM,
			.typelessFormat = DXGI_FORMAT_R16G16B16A16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16B16A16_Uint,
			.format = DXGI_FORMAT_R16G16B16A16_UINT,
			.typelessFormat = DXGI_FORMAT_R16G16B16A16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16B16A16_Snorm,
			.format = DXGI_FORMAT_R16G16B16A16_SNORM,
			.typelessFormat = DXGI_FORMAT_R16G16B16A16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16B16A16_Sint,
			.format = DXGI_FORMAT_R16G16B16A16_SINT,
			.typelessFormat = DXGI_FORMAT_R16G16B16A16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16_Float,
			.format = DXGI_FORMAT_R16G16_FLOAT,
			.typelessFormat = DXGI_FORMAT_R16G16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16_Unorm,
			.format = DXGI_FORMAT_R16G16_UNORM,
			.typelessFormat = DXGI_FORMAT_R16G16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16_Uint,
			.format = DXGI_FORMAT_R16G16_UINT,
			.typelessFormat = DXGI_FORMAT_R16G16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16_Snorm,
			.format = DXGI_FORMAT_R16G16_SNORM,
			.typelessFormat = DXGI_FORMAT_R16G16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16G16_Sint,
			.format = DXGI_FORMAT_R16G16_SINT,
			.typelessFormat = DXGI_FORMAT_R16G16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::D16_Unorm,
			.format = DXGI_FORMAT_D16_UNORM,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_R16_UNORM,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16_Float,
			.format = DXGI_FORMAT_R16_FLOAT,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16_Unorm,
			.format = DXGI_FORMAT_R16_UNORM,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16_Uint,
			.format = DXGI_FORMAT_R16_UINT,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16_Snorm,
			.format = DXGI_FORMAT_R16_SNORM,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R16_Sint,
			.format = DXGI_FORMAT_R16_SINT,
			.typelessFormat = DXGI_FORMAT_R16_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R11G11B10_Float,
			.format = DXGI_FORMAT_R11G11B10_FLOAT,
			.typelessFormat = DXGI_FORMAT_R11G11B10_FLOAT,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R10G10B10A2_Unorm,
			.format = DXGI_FORMAT_R10G10B10A2_UNORM,
			.typelessFormat = DXGI_FORMAT_R10G10B10A2_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN,
		},
		FormatInfo
		{
			.engineFormat = Format::R10G10B10A2_Uint,
			.format = DXGI_FORMAT_R10G10B10A2_UINT,
			.typelessFormat = DXGI_FORMAT_R10G10B10A2_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN,
		},
		FormatInfo
		{
			.engineFormat = Format::R9G9B9E5_SharedExp,
			.format = DXGI_FORMAT_R9G9B9E5_SHAREDEXP,
			.typelessFormat = DXGI_FORMAT_R9G9B9E5_SHAREDEXP,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN,
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8B8A8_Unorm,
			.format = DXGI_FORMAT_R8G8B8A8_UNORM,
			.typelessFormat = DXGI_FORMAT_R8G8B8A8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8B8A8_Uint,
			.format = DXGI_FORMAT_R8G8B8A8_UINT,
			.typelessFormat = DXGI_FORMAT_R8G8B8A8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8B8A8_Snorm,
			.format = DXGI_FORMAT_R8G8B8A8_SNORM,
			.typelessFormat = DXGI_FORMAT_R8G8B8A8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8B8A8_Sint,
			.format = DXGI_FORMAT_R8G8B8A8_SINT,
			.typelessFormat = DXGI_FORMAT_R8G8B8A8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8_Unorm,
			.format = DXGI_FORMAT_R8G8_UNORM,
			.typelessFormat = DXGI_FORMAT_R8G8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8_Uint,
			.format = DXGI_FORMAT_R8G8_UINT,
			.typelessFormat = DXGI_FORMAT_R8G8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8_Snorm,
			.format = DXGI_FORMAT_R8G8_SNORM,
			.typelessFormat = DXGI_FORMAT_R8G8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8G8_Sint,
			.format = DXGI_FORMAT_R8G8_SINT,
			.typelessFormat = DXGI_FORMAT_R8G8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8_Unorm,
			.format = DXGI_FORMAT_R8_UNORM,
			.typelessFormat = DXGI_FORMAT_R8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8_Uint,
			.format = DXGI_FORMAT_R8_UINT,
			.typelessFormat = DXGI_FORMAT_R8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8_Snorm,
			.format = DXGI_FORMAT_R8_SNORM,
			.typelessFormat = DXGI_FORMAT_R8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::R8_Sint,
			.format = DXGI_FORMAT_R8_SINT,
			.typelessFormat = DXGI_FORMAT_R8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::B8G8R8A8_Unorm,
			.format = DXGI_FORMAT_B8G8R8A8_UNORM,
			.typelessFormat = DXGI_FORMAT_B8G8R8A8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::B8G8R8X8_Unorm,
			.format = DXGI_FORMAT_B8G8R8X8_UNORM,
			.typelessFormat = DXGI_FORMAT_B8G8R8X8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_B8G8R8X8_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::A8_Unorm,
			.format = DXGI_FORMAT_A8_UNORM,
			.typelessFormat = DXGI_FORMAT_R8_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::B5G6R5_Unorm,
			.format = DXGI_FORMAT_B5G6R5_UNORM,
			.typelessFormat = DXGI_FORMAT_B5G6R5_UNORM,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::B5G5R5A1_Unorm,
			.format = DXGI_FORMAT_B5G5R5A1_UNORM,
			.typelessFormat = DXGI_FORMAT_B5G5R5A1_UNORM,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC1_Unorm,
			.format = DXGI_FORMAT_BC1_UNORM,
			.typelessFormat = DXGI_FORMAT_BC1_TYPELESS,
			.srgbFormat = DXGI_FORMAT_BC1_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC2_Unorm,
			.format = DXGI_FORMAT_BC2_UNORM,
			.typelessFormat = DXGI_FORMAT_BC2_TYPELESS,
			.srgbFormat = DXGI_FORMAT_BC2_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC3_Unorm,
			.format = DXGI_FORMAT_BC3_UNORM,
			.typelessFormat = DXGI_FORMAT_BC3_TYPELESS,
			.srgbFormat = DXGI_FORMAT_BC3_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC4_Unorm,
			.format = DXGI_FORMAT_BC4_UNORM,
			.typelessFormat = DXGI_FORMAT_BC4_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC4_Snorm,
			.format = DXGI_FORMAT_BC4_SNORM,
			.typelessFormat = DXGI_FORMAT_BC4_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC5_Unorm,
			.format = DXGI_FORMAT_BC5_UNORM,
			.typelessFormat = DXGI_FORMAT_BC5_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC5_Snorm,
			.format = DXGI_FORMAT_BC5_SNORM,
			.typelessFormat = DXGI_FORMAT_BC5_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC6H_UF16,
			.format = DXGI_FORMAT_BC6H_UF16,
			.typelessFormat = DXGI_FORMAT_BC6H_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC6H_SF16,
			.format = DXGI_FORMAT_BC6H_SF16,
			.typelessFormat = DXGI_FORMAT_BC6H_TYPELESS,
			.srgbFormat = DXGI_FORMAT_UNKNOWN,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		},
		FormatInfo
		{
			.engineFormat = Format::BC7_Unorm,
			.format = DXGI_FORMAT_BC7_UNORM,
			.typelessFormat = DXGI_FORMAT_BC7_TYPELESS,
			.srgbFormat = DXGI_FORMAT_BC7_UNORM_SRGB,
			.depthViewFormat = DXGI_FORMAT_UNKNOWN,
			.stencilViewFormat = DXGI_FORMAT_UNKNOWN
		}
	};

	[[nodiscard("Pure function")]]
	constexpr std::array<DXGI_FORMAT, FormatInfos.size()> GetNativeFormats() noexcept
	{
		std::array<DXGI_FORMAT, FormatInfos.size()> formats;
		for (std::size_t i = 0uz; i < formats.size(); ++i)
		{
			formats[i] = FormatInfos[i].format;
		}

		return formats;
	}
	constexpr std::array<DXGI_FORMAT, FormatInfos.size()> NativeFormats = GetNativeFormats();

	[[nodiscard("Pure function")]]
	constexpr std::size_t NativeFormatIndex(const DXGI_FORMAT format) noexcept
	{
		return std::ranges::find(NativeFormats, format) - NativeFormats.cbegin();
	}
}
