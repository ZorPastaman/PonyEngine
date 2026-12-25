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

#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:Device;

import std;

import PonyEngine.Application;

import :Adapter;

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
		virtual const IAdapter& Adapter() const noexcept override;

		Device& operator =(const Device&) = delete;
		Device& operator =(Device&&) = delete;

	private:
		Application::IApplication* application;

		std::shared_ptr<class Adapter> adapter;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Device::Device(Application::IApplication& application, std::shared_ptr<class Adapter> adapter) :
		application{&application},
		adapter(std::move(adapter))
	{
		assert(this->adapter && "D3D12 adapter is nullptr.");
	}

	Device::~Device() noexcept
	{
	}

	const IAdapter& Device::Adapter() const noexcept
	{
		return *adapter;
	}
}
