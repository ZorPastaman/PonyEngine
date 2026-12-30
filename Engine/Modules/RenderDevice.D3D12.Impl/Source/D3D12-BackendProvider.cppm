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

import :Adapter;
import :Backend;
import :Debug;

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
		IRenderDeviceHub* hub;

#ifndef NDEBUG
		Debug debug;
		std::mutex debugMutex;

		std::atomic_size_t backendCount;

		static_assert(std::atomic_size_t::is_always_lock_free, "std::size_t isn't lock-free");
#endif
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	BackendProvider::BackendProvider(Application::IApplication& application) :
		application{&application},
		hub{&this->application->GetInterface<IRenderDeviceHub>()}
	{
		hub->AddBackendProvider(*this);
	}

	BackendProvider::~BackendProvider() noexcept
	{
#ifndef NDEBUG
		assert(backendCount.load(std::memory_order::relaxed) == 0uz && "Some D3D12 backends weren't destroyed.");
#endif

		hub->RemoveBackendProvider(*this);
	}

	BackendInfo BackendProvider::Info() const noexcept
	{
		return BackendInfo
		{
			.renderAPIName = Adapter::RenderAPIName,
			.minimumRenderAPIVersion = Adapter::MinimumRenderAPIVersion,
			.targetRenderAPIVersion = Adapter::TargetRenderAPIVersion
		};
	}

	std::shared_ptr<IBackend> BackendProvider::CreateBackend()
	{
#ifndef NDEBUG
		{
			const auto lock = std::lock_guard(debugMutex);
			if (!debug.IsValid())
			{
				debug = Debug(true);
				debug.EnableDebugLayer();
			}

			backendCount.fetch_add(1uz, std::memory_order::relaxed);
		}

		Backend* backend;
		try
		{
			backend = new Backend(*application, *hub);
		}
		catch (...)
		{
			const auto lock = std::lock_guard(debugMutex);
			if (backendCount.fetch_sub(1uz, std::memory_order::relaxed) == 1uz)
			{
				debug.DisableDebugLayer();
				debug.Release();
			}

			throw;
		}

		return std::shared_ptr<Backend>(backend, [this](const Backend* const backendToDestroy) noexcept
		{
			delete backendToDestroy;

			{
				const auto lock = std::lock_guard(debugMutex);
				if (backendCount.fetch_sub(1uz, std::memory_order::relaxed) == 1uz)
				{
					debug.DisableDebugLayer();
					debug.Release();
				}
			}
		});
#else
		return std::make_shared<Backend>(*application, *hub);
#endif
	}
}
