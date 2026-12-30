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
		[[nodiscard("Pure function")]]
		virtual std::pair<BufferUsage, bool> Usage() const noexcept override;

		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map() override;
		virtual void Unmap() override;
		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map(std::size_t offset, std::size_t size) override;
		virtual void Unmap(std::size_t offset, std::size_t size) override;

		Buffer& operator =(const Buffer& other) noexcept = default;
		Buffer& operator =(Buffer&& other) noexcept = default;

	private:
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
		return GetBufferParams(*resource);
	}

	std::pair<BufferUsage, bool> Buffer::Usage() const noexcept
	{
		return GetBufferUsage(*resource);
	}

	std::span<std::byte> Buffer::Map()
	{
		return MapBuffer(*resource);
	}

	void Buffer::Unmap()
	{
		UnmapBuffer(*resource);
	}

	std::span<std::byte> Buffer::Map(const std::size_t offset, const std::size_t size)
	{
		return MapBuffer(*resource, offset, size);
	}

	void Buffer::Unmap(const std::size_t offset, const std::size_t size)
	{
		UnmapBuffer(*resource, offset, size);
	}
}
