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

export module PonyEngine.RenderDevice.D3D12.Impl:ResourceHelper;

import std;

import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferParams& params, BufferUsage usage) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(BufferUsage usage) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_RANGE MakeRange(std::size_t offset, std::size_t size);
	[[nodiscard("Must be used")]]
	void* Map(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
	void Unmap(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferParams& params, const BufferUsage usage) noexcept
	{
		return D3D12_RESOURCE_DESC1
		{
			.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
			.Alignment = 0ull,
			.Width = params.size,
			.Height = 1u,
			.DepthOrArraySize = 1u,
			.MipLevels = 1u,
			.Format = DXGI_FORMAT_UNKNOWN,
			.SampleDesc = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u},
			.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
			.Flags = MakeResourceFlags(usage),
			.SamplerFeedbackMipRegion = D3D12_MIP_REGION{}
		};
	}

	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(const BufferUsage usage) noexcept
	{
		auto flags = D3D12_RESOURCE_FLAG_NONE;
		flags |= Any(BufferUsage::UnorderedAccess, usage) ? D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS : D3D12_RESOURCE_FLAG_NONE;

		return flags;
	}

	constexpr D3D12_RANGE MakeRange(const std::size_t offset, const std::size_t size)
	{
		const auto range = D3D12_RANGE{.Begin = offset, .End = offset + size};
		if (range.End < range.Begin) [[unlikely]]
		{
			throw std::invalid_argument("Invalid range");
		}

		return range;
	}

	void* Map(ID3D12Resource2& resource, const UINT subresource, const D3D12_RANGE* const range)
	{
		void* mapped;
		if (const HRESULT result = resource.Map(subresource, range, &mapped); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to map resource: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return mapped;
	}

	void Unmap(ID3D12Resource2& resource, const UINT subresource, const D3D12_RANGE* const range)
	{
		resource.Unmap(subresource, range);
	}
}
