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
#include <limits>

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
		[[nodiscard("Pure constructor")]]
		DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory);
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
		std::vector<std::shared_ptr<Device>> devices;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	DeviceFactory::DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory)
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

			auto device = std::make_shared<Device>(application, std::move(*adapter));
			if (None(DXGI::AdapterFlag::SupportMonitoredFences, device->AdapterFlags())) [[unlikely]]
			{
				continue;
			}

			devices.push_back(std::move(device));
		}
	}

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
}
