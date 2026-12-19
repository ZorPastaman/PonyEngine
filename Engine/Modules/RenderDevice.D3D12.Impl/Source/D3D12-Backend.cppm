/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice.D3D12.Impl:Backend;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;

import :StaticInfo;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Backend final : public IBackend
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Backend(Application::IApplication& application);
		Backend(const Backend&) = delete;
		Backend(Backend&&) = delete;

		~Backend() noexcept = default;

		[[nodiscard("Pure function")]] 
		virtual std::string_view RenderAPIName() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual Utility::Version RenderAPIVersion() const noexcept override;

		Backend& operator =(const Backend&) = delete;
		Backend& operator =(Backend&&) = delete;

	private:
		Application::IApplication* application;
		DXGI::Factory factory;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Backend::Backend(Application::IApplication& application) :
		application{&application},
		factory(*this->application)
	{
	}

	std::string_view Backend::RenderAPIName() const noexcept
	{
		return StaticInfo::RenderAPIName;
	}

	Utility::Version Backend::RenderAPIVersion() const noexcept
	{
		return StaticInfo::RenderAPIVersion;
	}
}
