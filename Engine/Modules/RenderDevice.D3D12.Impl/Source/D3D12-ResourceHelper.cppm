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
	[[nodiscard("Pure function")]]
	constexpr D3D12_RANGE MakeRange(ID3D12Resource2& resource, std::size_t offset, std::size_t size) noexcept;
	[[nodiscard("Pure function")]]
	std::span<std::byte> MapBuffer(ID3D12Resource2& resource);
	void UnmapBuffer(ID3D12Resource2& resource);
	[[nodiscard("Pure function")]]
	std::span<std::byte> MapBuffer(ID3D12Resource2& resource, std::size_t offset, std::size_t size);
	void UnmapBuffer(ID3D12Resource2& resource, std::size_t offset, std::size_t size);
	[[nodiscard("Must be used")]]
	void* Map(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
	void Unmap(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);

	[[nodiscard("Pure function")]]
	std::optional<HeapTypeVariant> GetHeapType(ID3D12Resource2& resource) noexcept;
	[[nodiscard("Pure function")]]
	BufferParams GetBufferParams(ID3D12Resource2& resource) noexcept;
	[[nodiscard("Pure function")]]
	std::pair<BufferUsage, bool> GetBufferUsage(ID3D12Resource2& resource) noexcept;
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

	constexpr D3D12_RANGE MakeRange(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size) noexcept
	{
		const D3D12_RANGE range = MakeRange(offset, size);
		assert(resource.GetDesc1().Width >= range.End && "Invalid range.");
		return range;
	}

	std::span<std::byte> MapBuffer(ID3D12Resource2& resource)
	{
		void* const mapped = Map(resource, 0u, nullptr);
		return std::span(static_cast<std::byte*>(mapped), static_cast<std::size_t>(resource.GetDesc1().Width));
	}

	void UnmapBuffer(ID3D12Resource2& resource)
	{
		Unmap(resource, 0u, nullptr);
	}

	std::span<std::byte> MapBuffer(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(resource, offset, size);
		void* const mapped = Map(resource, 0u, &range);
		return std::span(static_cast<std::byte*>(mapped) + range.Begin, range.End - range.Begin);
	}

	void UnmapBuffer(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(resource, offset, size);
		Unmap(resource, 0u, &range);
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

	BufferParams GetBufferParams(ID3D12Resource2& resource) noexcept
	{
		const D3D12_RESOURCE_DESC1 desc = resource.GetDesc1();
		return BufferParams{.size = static_cast<std::size_t>(desc.Width)};
	}

	std::pair<BufferUsage, bool> GetBufferUsage(ID3D12Resource2& resource) noexcept
	{
		BufferUsage usage = BufferUsage::CopySource | BufferUsage::CopyDestination | BufferUsage::ShaderResource | BufferUsage::TexelShaderResource;
		const UINT64 size = resource.GetDesc1().Width;
		usage |= size >= D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT ? BufferUsage::ConstantBuffer : BufferUsage::None;
		usage |= size >= sizeof(std::uint32_t) ? BufferUsage::RawShaderResource : BufferUsage::None;

		D3D12_HEAP_FLAGS heapFlags;
		const bool hasHeap = SUCCEEDED(resource.GetHeapProperties(nullptr, &heapFlags));
		if (hasHeap)
		{
			usage |= heapFlags & D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS ? BufferUsage::UnorderedAccess | BufferUsage::TexelUnorderedAccess : BufferUsage::None;
			usage |= heapFlags & D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS && size >= sizeof(std::uint32_t) ? BufferUsage::RawUnorderedAccess : BufferUsage::None;
			usage |= heapFlags & D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS ? BufferUsage::QueueShared : BufferUsage::None;
		}
		else
		{
			usage |= BufferUsage::UnorderedAccess | BufferUsage::TexelUnorderedAccess | BufferUsage::QueueShared;
			usage |= size >= sizeof(std::uint32_t) ? BufferUsage::RawUnorderedAccess : BufferUsage::None;
		}

		return std::pair(usage, hasHeap);
	}
}
