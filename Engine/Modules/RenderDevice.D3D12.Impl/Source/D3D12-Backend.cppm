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

#include "PonyEngine/Log/Log.h"

export module PonyEngine.RenderDevice.D3D12.Impl:Backend;

import std;

import PonyEngine.Application;
import PonyEngine.Log;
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
		Log::ILogService* logService;

#ifndef NDEBUG
		DXGI::Debug dxgiDebug;
		Debug d3d12Debug;
		static constexpr bool DXGIFactoryDebugEnabled = true;
#else
		static constexpr bool DXGIFactoryDebugEnabled = false;
#endif

		DXGI::Factory dxgiFactory;

		std::weak_ptr<DeviceFactory> deviceFactory;
		std::mutex deviceFactoryMutex;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Backend::Backend(Application::IApplication& application) :
		application{&application},
		logService{this->application->FindInterface<Log::ILogService>()},
#ifndef NDEBUG
		dxgiDebug(true),
		d3d12Debug(true),
#endif
		dxgiFactory(DXGIFactoryDebugEnabled)
	{
#ifndef NDEBUG
		d3d12Debug.EnableDebugLayer();
#endif
	}

	Backend::~Backend() noexcept
	{
		assert(deviceFactory.expired() && "Device factories wasn't destroyed.");

#ifndef NDEBUG
		d3d12Debug.DisableDebugLayer();
#endif

		dxgiFactory.Release();

#ifndef NDEBUG
		d3d12Debug.Release();
		try
		{
			dxgiDebug.ReportLiveObjects();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On reporting DXGI live objects.");
		}
		dxgiDebug.Release();
#endif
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

		auto factory = std::make_shared<DeviceFactory>(*application, dxgiFactory);
		deviceFactory = factory;
		return factory;
	}
}
