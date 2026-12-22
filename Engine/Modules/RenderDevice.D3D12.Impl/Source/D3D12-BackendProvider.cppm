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

export module PonyEngine.RenderDevice.D3D12.Impl:BackendProvider;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice.Ext;

import :Backend;
import :Device;

export namespace PonyEngine::RenderDevice::D3D12
{
	class BackendProvider final : public IBackendProvider
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit BackendProvider(Application::IApplication& application);
		BackendProvider(const BackendProvider&) = delete;
		BackendProvider(BackendProvider&&) = delete;

		~BackendProvider() noexcept;

		[[nodiscard("Pure function")]]
		virtual BackendInfo Info() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBackend> CreateBackend() override;

		BackendProvider& operator =(const BackendProvider&) = delete;
		BackendProvider& operator =(BackendProvider&&) = delete;

	private:
		Application::IApplication* application;

		std::weak_ptr<Backend> backend;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	BackendProvider::BackendProvider(Application::IApplication& application) :
		application{&application}
	{
	}

	BackendProvider::~BackendProvider() noexcept
	{
		assert(backend.expired() && "D3D12 backend wasn't destroyed.");
	}

	BackendInfo BackendProvider::Info() const noexcept
	{
		return BackendInfo
		{
			.renderAPIName = Device::RenderAPIName,
			.minimumRenderAPIVersion = Device::MinimumRenderAPIVersion,
			.targetRenderAPIVersion = Device::TargetRenderAPIVersion
		};
	}

	std::shared_ptr<IBackend> BackendProvider::CreateBackend()
	{
		if (std::shared_ptr<Backend> backend = this->backend.lock()) [[unlikely]]
		{
			return backend;
		}

		auto backend = std::make_shared<Backend>(*application);
		this->backend = backend;
		return backend;
	}
}
