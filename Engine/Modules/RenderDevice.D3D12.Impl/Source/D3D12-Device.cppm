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

export module PonyEngine.RenderDevice.D3D12.Impl:Device;

import std;

import PonyEngine.Application;
import PonyEngine.Memory.WinAPI;

import :Adapter;
import :Buffer;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Device final : public IDevice
	{
	public:
		[[nodiscard("Pure constructor")]]
		Device(Application::IApplication& application, std::shared_ptr<class Adapter> adapter);
		Device(const Device&) = delete;
		Device(Device&&) = delete;

		~Device() noexcept;

		[[nodiscard("Pure function")]] 
		virtual std::size_t GetDebugName(std::span<char> name) const override;
		virtual void SetDebugName(std::string_view name) override;

		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBuffer> CreateCommittedResource(const HeapProperties& heapProperties, const BufferParams& params, BufferUsage usage) override;

		Device& operator =(const Device&) = delete;
		Device& operator =(Device&&) = delete;

	private:
		Application::IApplication* application;

		std::shared_ptr<class Adapter> adapter;

		std::pmr::synchronized_pool_resource bufferPool;
		std::pmr::polymorphic_allocator<std::byte> bufferAllocator;

#ifndef NDEBUG
		std::pmr::synchronized_pool_resource bufferControlPool;
		std::pmr::polymorphic_allocator<std::byte> bufferControlAllocator;

		std::atomic_size_t bufferCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Device::Device(Application::IApplication& application, std::shared_ptr<class Adapter> adapter) :
		application{&application},
		adapter(std::move(adapter)),
		bufferAllocator(&bufferPool)
#ifndef NDEBUG
		,bufferControlAllocator(&bufferControlPool)
#endif
	{
		assert(this->adapter && "D3D12 adapter is nullptr.");
	}

	Device::~Device() noexcept
	{
#ifndef NDEBUG
		assert(bufferCount.load(std::memory_order::relaxed) == 0uz && "Some buffers weren't destroyed.");
#endif
	}

	std::size_t Device::GetDebugName(const std::span<char> name) const
	{
		return adapter->GetDebugName(name);
	}

	void Device::SetDebugName(const std::string_view name)
	{
		adapter->SetDebugName(name);
	}

	const IAdapter& Device::Adapter() const noexcept
	{
		return *adapter;
	}

	std::shared_ptr<IBuffer> Device::CreateCommittedResource(const HeapProperties& heapProperties, const BufferParams& params, const BufferUsage usage)
	{
		Memory::ComPtr<ID3D12Resource2> buffer = adapter->CreateCommittedResource(heapProperties, params, usage);
		
#ifndef NDEBUG
		const auto buf = bufferAllocator.new_object<Buffer>(std::move(buffer));
		bufferCount.fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<Buffer>(buf, [this](Buffer* const bufferToDestroy) noexcept
		{
			bufferAllocator.delete_object(bufferToDestroy);
			bufferCount.fetch_sub(1uz, std::memory_order::relaxed);
		}, bufferControlAllocator);
#else
		return std::allocate_shared<Buffer>(bufferAllocator, std::move(buffer));
#endif
	}
}
