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

export module PonyEngine.RenderDevice.D3D12.Impl:Buffer;

import std;

import PonyEngine.Memory.WinAPI;
import PonyEngine.RenderDevice;

import :ObjectHelper;
import :ResourceHelper;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Buffer final : public IBuffer
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Buffer(Memory::ComPtr<ID3D12Resource2> resource) noexcept;
		[[nodiscard("Pure constructor")]]
		Buffer(const Buffer& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Buffer(Buffer&& other) noexcept = default;

		~Buffer() noexcept = default;

		[[nodiscard("Pure function")]]
		virtual std::size_t GetDebugName(std::span<char> name) const override;
		virtual void SetDebugName(std::string_view name) override;

		[[nodiscard("Pure function")]]
		virtual std::optional<HeapTypeVariant> HeapType() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual BufferParams Params() const noexcept override;

		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map() override;
		virtual void Unmap() override;
		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map(std::size_t offset, std::size_t size) override;
		virtual void Unmap(std::size_t offset, std::size_t size) override;

		Buffer& operator =(const Buffer& other) noexcept = default;
		Buffer& operator =(Buffer&& other) noexcept = default;

	private:
		[[nodiscard("Pure function")]]
		D3D12_RANGE MakeRange(std::size_t offset, std::size_t size) const noexcept;

		Memory::ComPtr<ID3D12Resource2> resource;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Buffer::Buffer(Memory::ComPtr<ID3D12Resource2> resource) noexcept :
		resource(std::move(resource))
	{
		assert(this->resource && "Resource is nullptr.");
		assert(this->resource->GetDesc1().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER && "The resource is not a buffer.");
	}

	std::size_t Buffer::GetDebugName(const std::span<char> name) const
	{
		return D3D12::GetDebugName(*resource, name);
	}

	void Buffer::SetDebugName(const std::string_view name)
	{
		D3D12::SetDebugName(*resource, name);
	}

	std::optional<HeapTypeVariant> Buffer::HeapType() const noexcept
	{
		return GetHeapType(*resource);
	}

	BufferParams Buffer::Params() const noexcept
	{
		const D3D12_RESOURCE_DESC1 desc = resource->GetDesc1();
		return BufferParams{.size = static_cast<std::size_t>(desc.Width)};
	}

	std::span<std::byte> Buffer::Map()
	{
		void* const mapped = D3D12::Map(*resource, 0u, nullptr);
		const D3D12_RESOURCE_DESC1 desc = resource->GetDesc1();
		return std::span(static_cast<std::byte*>(mapped), static_cast<std::size_t>(desc.Width));
	}

	void Buffer::Unmap()
	{
		D3D12::Unmap(*resource, 0u, nullptr);
	}

	std::span<std::byte> Buffer::Map(const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(offset, size);
		void* const mapped = D3D12::Map(*resource, 0u, &range);
		return std::span(static_cast<std::byte*>(mapped) + range.Begin, range.End - range.Begin);
	}

	void Buffer::Unmap(const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(offset, size);
		D3D12::Unmap(*resource, 0u, &range);
	}

	D3D12_RANGE Buffer::MakeRange(const std::size_t offset, const std::size_t size) const noexcept
	{
		const D3D12_RANGE range = D3D12::MakeRange(offset, size);
		assert(resource->GetDesc1().Width >= range.End && "Invalid range.");
		return range;
	}
}
