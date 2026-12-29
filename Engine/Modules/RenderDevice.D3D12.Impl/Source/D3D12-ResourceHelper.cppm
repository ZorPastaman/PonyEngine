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

import :HeapHelper;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferParams& params, BufferUsage usage) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(BufferUsage usage) noexcept;

	[[nodiscard("Pure function")]]
	constexpr std::size_t CalculateMinSize(BufferUsage usage) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_RANGE MakeRange(std::size_t offset, std::size_t size) noexcept;
	[[nodiscard("Must be used")]]
	void* Map(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
	void Unmap(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);

	[[nodiscard("Pure function")]]
	std::optional<HeapTypeVariant> GetHeapType(ID3D12Resource2& resource) noexcept;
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
		D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE;
		flags |= Any(BufferUsage::UnorderedAccess | BufferUsage::RawUnorderedAccess | BufferUsage::TexelUnorderedAccess, usage) 
			? D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS : D3D12_RESOURCE_FLAG_NONE;
		flags |= Any(BufferUsage::QueueShared, usage) ? D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS : D3D12_RESOURCE_FLAG_NONE;

		return flags;
	}

	constexpr std::size_t CalculateMinSize(const BufferUsage usage) noexcept
	{
		std::size_t size = 1uz;
		if (Any(BufferUsage::ConstantBuffer, usage))
		{
			size = std::max(size, std::size_t{D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT});
		}
		if (Any(BufferUsage::RawShaderResource | BufferUsage::RawUnorderedAccess, usage))
		{
			size = std::max(size, sizeof(std::uint32_t));
		}

		return size;
	}

	constexpr D3D12_RANGE MakeRange(const std::size_t offset, const std::size_t size) noexcept
	{
		const auto range = D3D12_RANGE{.Begin = offset, .End = offset + size};
		assert(range.Begin <= range.End && "Invalid range.");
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

	std::optional<HeapTypeVariant> GetHeapType(ID3D12Resource2& resource) noexcept
	{
		D3D12_HEAP_PROPERTIES heapProperties;
		return SUCCEEDED(resource.GetHeapProperties(&heapProperties, nullptr))
			? ToHeapType(heapProperties)
			: std::optional<HeapTypeVariant>();
	}
}
