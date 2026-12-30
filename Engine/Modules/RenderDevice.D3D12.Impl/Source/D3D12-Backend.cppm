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
import PonyEngine.RenderDevice.Ext;
import PonyEngine.RenderDevice.DXGI;

import :Adapter;
import :DeviceFactory;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Backend final : public IBackend
	{
	public:
		[[nodiscard("Pure constructor")]]
		Backend(Application::IApplication& application, IRenderDeviceHub& hub);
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
		DXGI::FormatMap formatMap;

#ifndef NDEBUG
		std::atomic_size_t factoryCount;
		std::atomic_size_t deviceCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Backend::Backend(Application::IApplication& application, IRenderDeviceHub& hub) :
		application{&application},
#ifndef NDEBUG
		dxgiFactory(true),
#else
		dxgiFactory(false),
#endif
		formatMap(hub)
	{
	}

	Backend::~Backend() noexcept
	{
#ifndef NDEBUG
		assert(deviceCount.load(std::memory_order::relaxed) == 0uz && "Some D3D12 devices weren't destroyed.");
		assert(factoryCount.load(std::memory_order::relaxed) == 0uz && "Some D3D12 factories weren't destroyed.");
#endif
	}

	struct BackendInfo Backend::BackendInfo() const noexcept
	{
		return RenderDevice::BackendInfo
		{
			.renderAPIName = Adapter::RenderAPIName,
			.minimumRenderAPIVersion = Adapter::MinimumRenderAPIVersion,
			.targetRenderAPIVersion = Adapter::TargetRenderAPIVersion
		};
	}

	std::shared_ptr<IDeviceFactory> Backend::CreateDeviceFactory()
	{
#ifndef NDEBUG
		const auto factory = new DeviceFactory(*application, dxgiFactory, formatMap, deviceCount);
		factoryCount.fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<DeviceFactory>(factory, [this](const DeviceFactory* const factoryToDestroy) noexcept
		{
			delete factoryToDestroy;
			factoryCount.fetch_sub(1uz, std::memory_order::relaxed);
		});
#else
		return std::make_shared<DeviceFactory>(*application, dxgiFactory, formatMap);
#endif
	}
}
