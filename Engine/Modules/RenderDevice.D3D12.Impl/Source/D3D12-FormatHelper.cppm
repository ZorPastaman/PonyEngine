/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#define NOMINMAX
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:FormatHelper;

import std;

import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	constexpr TextureFormatSupport ToTextureFormatSupport(const DXGI::FormatInfo& formatInfo, D3D12_FORMAT_SUPPORT1 support1, D3D12_FORMAT_SUPPORT2 support2) noexcept;
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr TextureFormatSupport ToTextureFormatSupport(const DXGI::FormatInfo& formatInfo, const D3D12_FORMAT_SUPPORT1 support1, const D3D12_FORMAT_SUPPORT2 support2) noexcept
	{
		static constexpr std::array Support1Map
		{
			std::pair(D3D12_FORMAT_SUPPORT1_TEXTURE1D, TextureFormatSupport::Texture1D),
			std::pair(D3D12_FORMAT_SUPPORT1_TEXTURE2D, TextureFormatSupport::Texture2D),
			std::pair(D3D12_FORMAT_SUPPORT1_TEXTURE3D, TextureFormatSupport::Texture3D),
			std::pair(D3D12_FORMAT_SUPPORT1_TEXTURECUBE, TextureFormatSupport::TextureCube),
			std::pair(D3D12_FORMAT_SUPPORT1_TYPED_UNORDERED_ACCESS_VIEW, TextureFormatSupport::UnorderedAccess),
			std::pair(D3D12_FORMAT_SUPPORT1_RENDER_TARGET, TextureFormatSupport::RenderTarget),
			std::pair(D3D12_FORMAT_SUPPORT1_DEPTH_STENCIL, TextureFormatSupport::DepthStencil),
			std::pair(D3D12_FORMAT_SUPPORT1_BUFFER, TextureFormatSupport::BufferTexelShaderResource),
			std::pair(D3D12_FORMAT_SUPPORT1_BUFFER | D3D12_FORMAT_SUPPORT1_TYPED_UNORDERED_ACCESS_VIEW, TextureFormatSupport::BufferTexelShaderResource),
			std::pair(D3D12_FORMAT_SUPPORT1_SHADER_LOAD, TextureFormatSupport::ShaderLoad),
			std::pair(D3D12_FORMAT_SUPPORT1_MULTISAMPLE_LOAD, TextureFormatSupport::ShaderMultiSampleLoad),
			std::pair(D3D12_FORMAT_SUPPORT1_SHADER_SAMPLE, TextureFormatSupport::ShaderSample),
			std::pair(D3D12_FORMAT_SUPPORT1_SHADER_SAMPLE_COMPARISON, TextureFormatSupport::ShaderSampleComparison),
			std::pair(D3D12_FORMAT_SUPPORT1_SHADER_GATHER, TextureFormatSupport::ShaderGather),
			std::pair(D3D12_FORMAT_SUPPORT1_SHADER_GATHER_COMPARISON, TextureFormatSupport::ShaderGatherComparison),
			std::pair(D3D12_FORMAT_SUPPORT1_CAST_WITHIN_BIT_LAYOUT, TextureFormatSupport::Castable),
			std::pair(D3D12_FORMAT_SUPPORT1_BACK_BUFFER_CAST, TextureFormatSupport::BackBufferCastable),
			std::pair(D3D12_FORMAT_SUPPORT1_DISPLAY, TextureFormatSupport::SwapChain),
			std::pair(D3D12_FORMAT_SUPPORT1_BLENDABLE, TextureFormatSupport::ArithmeticBlend),
			std::pair(D3D12_FORMAT_SUPPORT1_MULTISAMPLE_RESOLVE, TextureFormatSupport::Resolve)
		};
		static constexpr std::array Support2Map
		{
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_ADD, TextureFormatSupport::AtomicAdd),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_BITWISE_OPS, TextureFormatSupport::AtomicBitwise),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_COMPARE_STORE_OR_COMPARE_EXCHANGE, TextureFormatSupport::AtomicCompareStore | TextureFormatSupport::AtomicCompareExchange),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_EXCHANGE, TextureFormatSupport::AtomicExchange),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_SIGNED_MIN_OR_MAX, TextureFormatSupport::AtomicSignedMinMax),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_UNSIGNED_MIN_OR_MAX, TextureFormatSupport::AtomicUnsignedMinMax),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_TYPED_LOAD, TextureFormatSupport::UnorderedAccessLoad),
			std::pair(D3D12_FORMAT_SUPPORT2_UAV_TYPED_STORE, TextureFormatSupport::UnorderedAccessStore),
			std::pair(D3D12_FORMAT_SUPPORT2_OUTPUT_MERGER_LOGIC_OP, TextureFormatSupport::LogicBlend)
		};

		auto formatSupport = TextureFormatSupport::CopySource | TextureFormatSupport::CopyDestination | TextureFormatSupport::ShaderResource;
		for (const auto [supportFlags, formatSupportFlag] : Support1Map)
		{
			formatSupport |= (support1 & supportFlags) == supportFlags ? formatSupportFlag : TextureFormatSupport::None;
		}
		for (const auto [supportFlags, formatSupportFlag] : Support2Map)
		{
			formatSupport |= (support2 & supportFlags) == supportFlags ? formatSupportFlag : TextureFormatSupport::None;
		}
		formatSupport |= formatInfo.srgbFormat != DXGI_FORMAT_UNKNOWN ? TextureFormatSupport::SRGB : TextureFormatSupport::None;

		return formatSupport;
	}
}
