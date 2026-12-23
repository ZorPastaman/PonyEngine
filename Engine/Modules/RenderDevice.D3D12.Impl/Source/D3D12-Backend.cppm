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

export module PonyEngine.RenderDevice.D3D12.Impl:Backend;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;

import :Debug;
import :Device;
import :DeviceFactory;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Backend final : public IBackend
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Backend(Application::IApplication& application);
		Backend(const Backend&) = delete;
		Backend(Backend&&) = delete;

		~Backend() noexcept;

		[[nodiscard("Pure function")]]
		virtual struct BackendInfo BackendInfo() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IDeviceFactory> CreateDeviceFactory() override;

		Backend& operator =(const Backend&) = delete;
		Backend& operator =(Backend&&) = delete;

	private:
		Application::IApplication* application;

		DXGI::Factory dxgiFactory;

#ifndef NDEBUG
		Debug d3d12Debug;
#endif

		std::weak_ptr<DeviceFactory> deviceFactory;
		std::mutex deviceFactoryMutex;

#ifndef NDEBUG
		std::atomic_size_t deviceCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Backend::Backend(Application::IApplication& application) :
		application{&application},
#ifndef NDEBUG
		dxgiFactory(true),
		d3d12Debug(true)
#else
		dxgiFactory(false)
#endif
	{
#ifndef NDEBUG
		d3d12Debug.EnableDebugLayer();
#endif
	}

	Backend::~Backend() noexcept
	{
		assert(deviceFactory.expired() && "Device factories wasn't destroyed.");

#ifndef NDEBUG
		assert(deviceCount.load(std::memory_order::relaxed) == 0uz && "Some devices weren't destroyed.");

		d3d12Debug.DisableDebugLayer();
		d3d12Debug.Release();
#endif

		dxgiFactory.Release();
	}

	struct BackendInfo Backend::BackendInfo() const noexcept
	{
		return RenderDevice::BackendInfo
		{
			.renderAPIName = Device::RenderAPIName,
			.minimumRenderAPIVersion = Device::MinimumRenderAPIVersion,
			.targetRenderAPIVersion = Device::TargetRenderAPIVersion
		};
	}

	std::shared_ptr<IDeviceFactory> Backend::CreateDeviceFactory()
	{
		const auto lock = std::lock_guard(deviceFactoryMutex);

		if (std::shared_ptr<DeviceFactory> factory = deviceFactory.lock()) [[unlikely]]
		{
			return factory;
		}

#ifndef NDEBUG
		auto factory = std::make_shared<DeviceFactory>(*application, dxgiFactory, deviceCount);
#else
		auto factory = std::make_shared<DeviceFactory>(*application, dxgiFactory);
#endif
		deviceFactory = factory;
		return factory;
	}
}
