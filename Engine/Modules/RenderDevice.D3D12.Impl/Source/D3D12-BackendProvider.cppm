/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice.D3D12.Impl:BackendProvider;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice.Ext;

import :Backend;
import :StaticInfo;

export namespace PonyEngine::RenderDevice::D3D12
{
	class BackendProvider final : public IBackendProvider
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit BackendProvider(Application::IApplication& application);
		BackendProvider(const BackendProvider&) = delete;
		BackendProvider(BackendProvider&&) = delete;

		~BackendProvider() noexcept = default;

		[[nodiscard("Pure function")]]
		virtual std::string_view RenderAPIName() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual Utility::Version RenderAPIVersion() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBackend> CreateBackend() override;

		BackendProvider& operator =(const BackendProvider&) = delete;
		BackendProvider& operator =(BackendProvider&&) = delete;

	private:
		Application::IApplication* application;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	BackendProvider::BackendProvider(Application::IApplication& application) :
		application{&application}
	{
	}

	std::string_view BackendProvider::RenderAPIName() const noexcept
	{
		return StaticInfo::RenderAPIName;
	}

	Utility::Version BackendProvider::RenderAPIVersion() const noexcept
	{
		return StaticInfo::RenderAPIVersion;
	}

	std::shared_ptr<IBackend> BackendProvider::CreateBackend()
	{
		return std::make_shared<Backend>(*application);
	}
}
