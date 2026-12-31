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
import :Texture;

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
		virtual std::shared_ptr<IBuffer> CreateCommittedResource(const HeapProperties& heapProperties, const BufferProperties& bufferProperties) override;
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<ITexture> CreateCommittedResource(const HeapProperties& heapProperties, const TextureProperties& textureProperties) override;

		Device& operator =(const Device&) = delete;
		Device& operator =(Device&&) = delete;

	private:
		Application::IApplication* application;

		std::shared_ptr<class Adapter> adapter;

		std::pmr::synchronized_pool_resource bufferPool;
		std::pmr::polymorphic_allocator<Buffer> bufferAllocator;
		std::pmr::synchronized_pool_resource texturePool;
		std::pmr::polymorphic_allocator<Texture> textureAllocator;

#ifndef NDEBUG
		std::pmr::synchronized_pool_resource controlPool;
		std::pmr::polymorphic_allocator<std::byte> controlAllocator;

		std::atomic_size_t resourceCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Device::Device(Application::IApplication& application, std::shared_ptr<class Adapter> adapter) :
		application{&application},
		adapter(std::move(adapter)),
		bufferAllocator(&bufferPool),
		textureAllocator(&texturePool)
#ifndef NDEBUG
		,controlAllocator(&controlPool)
#endif
	{
		assert(this->adapter && "D3D12 adapter is nullptr.");
	}

	Device::~Device() noexcept
	{
#ifndef NDEBUG
		assert(resourceCount.load(std::memory_order::relaxed) == 0uz && "Some resources weren't destroyed.");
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

	std::shared_ptr<IBuffer> Device::CreateCommittedResource(const HeapProperties& heapProperties, const BufferProperties& bufferProperties)
	{
		Memory::ComPtr<ID3D12Resource2> buffer = adapter->CreateCommittedResource(heapProperties, bufferProperties);
		
#ifndef NDEBUG
		const auto buf = bufferAllocator.new_object<Buffer>(std::move(buffer));
		resourceCount.fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<Buffer>(buf, [this](Buffer* const bufferToDestroy) noexcept
		{
			bufferAllocator.delete_object(bufferToDestroy);
			resourceCount.fetch_sub(1uz, std::memory_order::relaxed);
		}, controlAllocator);
#else
		return std::allocate_shared<Buffer>(bufferAllocator, std::move(buffer));
#endif
	}

	std::shared_ptr<ITexture> Device::CreateCommittedResource(const HeapProperties& heapProperties, const TextureProperties& textureProperties)
	{
		Memory::ComPtr<ID3D12Resource2> texture = adapter->CreateCommittedResource(heapProperties, textureProperties);

#ifndef NDEBUG
		const auto buf = textureAllocator.new_object<Texture>(std::move(texture));
		resourceCount.fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<Texture>(buf, [this](Texture* const textureToDestroy) noexcept
		{
			textureAllocator.delete_object(textureToDestroy);
			resourceCount.fetch_sub(1uz, std::memory_order::relaxed);
		}, controlAllocator);
#else
		return std::allocate_shared<Texture>(textureAllocator, std::move(texture));
#endif
	}
}
