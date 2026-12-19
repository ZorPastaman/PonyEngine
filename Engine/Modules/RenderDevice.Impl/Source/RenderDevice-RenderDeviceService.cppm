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

export module PonyEngine.RenderDevice.Impl:RenderDeviceService;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice.Ext;

export namespace PonyEngine::RenderDevice
{
	class RenderDeviceService final : public IRenderDeviceService, public IRenderDeviceHub
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit RenderDeviceService(Application::IApplication& application);
		RenderDeviceService(const RenderDeviceService&) = delete;
		RenderDeviceService(RenderDeviceService&&) = delete;

		~RenderDeviceService() noexcept;

		[[nodiscard("Pure function")]] 
		virtual std::size_t BackendProviderCount() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual IBackendProvider& BackendProvider(std::size_t index) noexcept override;
		[[nodiscard("Pure function")]]
		virtual const IBackendProvider& BackendProvider(std::size_t index) const noexcept override;

		virtual void AddBackendProvider(IBackendProvider& backendProvider) override;
		virtual void RemoveBackendProvider(IBackendProvider& backendProvider) override;

		RenderDeviceService& operator =(const RenderDeviceService&) = delete;
		RenderDeviceService& operator =(RenderDeviceService&&) = delete;

	private:
		Application::IApplication* application;

		std::vector<IBackendProvider*> backendProviders;
	};
}

namespace PonyEngine::RenderDevice
{
	RenderDeviceService::RenderDeviceService(Application::IApplication& application) :
		application{&application}
	{
	}

	RenderDeviceService::~RenderDeviceService() noexcept
	{
	}

	std::size_t RenderDeviceService::BackendProviderCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return backendProviders.size();
	}

	IBackendProvider& RenderDeviceService::BackendProvider(const std::size_t index) noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return *backendProviders[index];
	}

	const IBackendProvider& RenderDeviceService::BackendProvider(const std::size_t index) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return *backendProviders[index];
	}

	void RenderDeviceService::AddBackendProvider(IBackendProvider& backendProvider)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		assert(!std::ranges::contains(backendProviders, &backendProvider) && "Backend provider already added");
		backendProviders.push_back(&backendProvider);
	}

	void RenderDeviceService::RemoveBackendProvider(IBackendProvider& backendProvider)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		const auto position = std::ranges::find(backendProviders, &backendProvider);
		assert(position != backendProviders.end() && "Backend provider not found");
		backendProviders.erase(position);
	}
}
