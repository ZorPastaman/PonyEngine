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

import :Adapter;
import :Device;

export namespace PonyEngine::RenderDevice::D3D12
{
	class DeviceFactory final : public IDeviceFactory
	{
	public:
#ifndef NDEBUG
		[[nodiscard("Pure constructor")]]
		DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, const DXGI::FormatMap& formatMap, std::atomic_size_t& deviceCount);
#else
		[[nodiscard("Pure constructor")]]
		DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, const DXGI::FormatMap& formatMap);
#endif
		DeviceFactory(const DeviceFactory&) = delete;
		DeviceFactory(DeviceFactory&&) = delete;

		~DeviceFactory() noexcept = default;

		[[nodiscard("Pure function")]]
		virtual std::size_t AdapterCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter(std::size_t index) const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::size_t UnsupportedAdapterCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual const IAdapter& UnsupportedAdapter(std::size_t index) const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IDevice> CreateDevice(std::size_t adapterIndex) override;

		DeviceFactory& operator =(const DeviceFactory&) = delete;
		DeviceFactory& operator =(DeviceFactory&&) = delete;

	private:
		void GetAdapters(const DXGI::Factory& factory, const DXGI::FormatMap& formatMap);

		Application::IApplication* application;

		std::vector<std::shared_ptr<class Adapter>> adapters;
		std::vector<std::shared_ptr<class Adapter>> unsupportedAdapters;

#ifndef NDEBUG
		std::atomic_size_t* deviceCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
#ifndef NDEBUG
	DeviceFactory::DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, const DXGI::FormatMap& formatMap, std::atomic_size_t& deviceCount) :
		application{&application},
		deviceCount{&deviceCount}
	{
		GetAdapters(factory, formatMap);
	}
#else
	DeviceFactory::DeviceFactory(Application::IApplication& application, const DXGI::Factory& factory, const DXGI::FormatMap& formatMap) :
		application{&application}
	{
		GetAdapters(factory, formatMap);
	}
#endif

	std::size_t DeviceFactory::AdapterCount() const noexcept
	{
		return adapters.size();
	}

	const IAdapter& DeviceFactory::Adapter(const std::size_t index) const noexcept
	{
		return *adapters[index];
	}

	std::size_t DeviceFactory::UnsupportedAdapterCount() const noexcept
	{
		return unsupportedAdapters.size();
	}

	const IAdapter& DeviceFactory::UnsupportedAdapter(const std::size_t index) const noexcept
	{
		return *unsupportedAdapters[index];
	}

	std::shared_ptr<IDevice> DeviceFactory::CreateDevice(const std::size_t adapterIndex)
	{
#ifndef NDEBUG
		const auto device = new Device(*application, adapters[adapterIndex]);
		deviceCount->fetch_add(1uz, std::memory_order::relaxed);
		return std::shared_ptr<Device>(device, [count = deviceCount](const Device* const deviceToDestroy) noexcept
		{
			delete deviceToDestroy;
			count->fetch_sub(1uz, std::memory_order::relaxed);
		});
#else
		return std::make_shared<Device>(*application, adapters[adapterIndex]);
#endif
	}

	void DeviceFactory::GetAdapters(const DXGI::Factory& factory, const DXGI::FormatMap& formatMap)
	{
		for (UINT i = 0u; i < std::numeric_limits<UINT>::max(); ++i)
		{
			const std::optional<DXGI::Adapter> dxgiAdapter = factory.Adapter(i);
			if (!dxgiAdapter) [[unlikely]]
			{
				break;
			}

			if (!Adapter::CheckForD3D12Support(*dxgiAdapter))
			{
				continue;
			}

			try
			{
				auto adapter = std::make_shared<class Adapter>(formatMap, std::move(*dxgiAdapter));
				std::vector<std::shared_ptr<class Adapter>>& container = adapter->IsSupported() ? adapters : unsupportedAdapters;
				container.push_back(std::move(adapter));
			}
			catch (...)
			{
				// TODO: Add log
			}
		}
	}
}
