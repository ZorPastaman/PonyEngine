/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <cassert>

#define NOMINMAX
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:ResourceHelper;

import std;

import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice::D3D12
{
	enum class ResourceType : std::uint8_t
	{
		Committed,
		Placed,
		Reserved
	};

	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferParams& params, bool tightAlignment, ResourceType resourceType) noexcept;

	[[nodiscard("Pure function")]]
	constexpr UINT64 CalculateAlignment(BufferUsage usage, bool tightAlignment, ResourceType resourceType) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(BufferUsage usage, bool tightAlignment, ResourceType resourceType) noexcept;
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferParams& params, const bool tightAlignment, const ResourceType resourceType) noexcept
	{
		return D3D12_RESOURCE_DESC1
		{
			.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
			.Alignment = CalculateAlignment(params.usage, tightAlignment, resourceType),
			.Width = static_cast<UINT64>(params.size),
			.Height = 1u,
			.DepthOrArraySize = 1u,
			.MipLevels = 1u,
			.Format = DXGI_FORMAT_UNKNOWN,
			.SampleDesc = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u},
			.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
			.Flags = MakeResourceFlags(params.usage, tightAlignment, resourceType),
			.SamplerFeedbackMipRegion = D3D12_MIP_REGION{}
		};
	}

	constexpr UINT64 CalculateAlignment(const BufferUsage usage, const bool tightAlignment, const ResourceType resourceType) noexcept
	{
		if (!tightAlignment || resourceType == ResourceType::Reserved)
		{
			return D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT;
		}

		if (resourceType == ResourceType::Committed)
		{
			return D3D12_TIGHT_ALIGNMENT_MIN_COMMITTED_RESOURCE_ALIGNMENT;
		}

		if (Any(BufferUsage::ConstantBuffer, usage))
		{
			return D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT;
		}

		if (Any(BufferUsage::RawShaderResource | BufferUsage::UnorderedAccess, usage))
		{
			return D3D12_RAW_UAV_SRV_BYTE_ALIGNMENT;
		}

		return D3D12_TIGHT_ALIGNMENT_MIN_PLACED_RESOURCE_ALIGNMENT;
	}

	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(const BufferUsage usage, const bool tightAlignment, const ResourceType resourceType) noexcept
	{
		auto flags = D3D12_RESOURCE_FLAG_NONE;
		flags |= Any(BufferUsage::UnorderedAccess, usage) ? D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS : D3D12_RESOURCE_FLAG_NONE;
		flags |= tightAlignment && resourceType != ResourceType::Reserved ? D3D12_RESOURCE_FLAG_USE_TIGHT_ALIGNMENT : D3D12_RESOURCE_FLAG_NONE;

		return flags;
	}
}
