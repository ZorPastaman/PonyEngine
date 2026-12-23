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

export module PonyEngine.RenderDevice.D3D12.Impl:DeviceFactory;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;

import :Device;

export namespace PonyEngine::RenderDevice::D3D12
{
	class DeviceFactory final : public IDeviceFactory
	{
	public:
#ifndef NDEBUG
		[[nodiscard("Pure constructor")]]
		DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, std::atomic_size_t& deviceCount);
#else
		[[nodiscard("Pure constructor")]]
		DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory);
#endif
		DeviceFactory(const DeviceFactory&) = delete;
		DeviceFactory(DeviceFactory&&) = delete;

		~DeviceFactory() noexcept = default;

		[[nodiscard("Pure function")]]
		virtual std::size_t AdapterCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter(std::size_t index) const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IDevice> CreateDevice(std::size_t adapterIndex) override;

		DeviceFactory& operator =(const DeviceFactory&) = delete;
		DeviceFactory& operator =(DeviceFactory&&) = delete;

	private:
		void GetDevices(Application::IApplication& application, const DXGI::Factory& factory);
		[[nodiscard("Pure function")]]
		std::shared_ptr<Device> CreateDevice(Application::IApplication& application, DXGI::Adapter adapter);

		std::vector<std::shared_ptr<Device>> devices;

#ifndef NDEBUG
		std::atomic_size_t* deviceCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
#ifndef NDEBUG
	DeviceFactory::DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, std::atomic_size_t& deviceCount) :
		deviceCount{&deviceCount}
	{
		GetDevices(application, factory);
	}
#else
	DeviceFactory::DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory)
	{
		GetDevices(application, factory);
	}
#endif

	std::size_t DeviceFactory::AdapterCount() const noexcept
	{
		return devices.size();
	}

	const IAdapter& DeviceFactory::Adapter(const std::size_t index) const noexcept
	{
		return devices[index]->Adapter();
	}

	std::shared_ptr<IDevice> DeviceFactory::CreateDevice(const std::size_t adapterIndex)
	{
		return devices[adapterIndex];
	}

	void DeviceFactory::GetDevices(Application::IApplication& application, const DXGI::Factory& factory)
	{
		for (UINT i = 0u; i < std::numeric_limits<UINT>::max(); ++i)
		{
			const std::optional<DXGI::Adapter> adapter = factory.Adapter(i);
			if (!adapter) [[unlikely]]
			{
				break;
			}

			if (!Device::CheckForMinimumFeatureLevelSupport(*adapter))
			{
				continue;
			}

			auto device = CreateDevice(application, std::move(*adapter));
			if (None(DXGI::AdapterFlag::SupportMonitoredFences, device->AdapterFlags())) [[unlikely]]
			{
				continue;
			}

			devices.push_back(std::move(device));
		}
	}

	std::shared_ptr<Device> DeviceFactory::CreateDevice(Application::IApplication& application, DXGI::Adapter adapter)
	{
#ifndef NDEBUG
		const auto device = new Device(application, std::move(adapter));
		deviceCount->fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<Device>(device, [count = deviceCount](const Device* const deviceToDestroy) noexcept
		{
			delete deviceToDestroy;
			count->fetch_sub(1uz, std::memory_order::relaxed);
		});
#else
		return std::make_shared<Device>(application, std::move(adapter));
#endif
	}
}
