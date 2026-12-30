/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice.D3D12.Impl:BackendProviderModule;

import std;

import PonyEngine.Application;

import :BackendProvider;

export namespace PonyEngine::RenderDevice::D3D12
{
	class BackendProviderModule final : public Application::IModule
	{
	public:
		[[nodiscard("Pure constructor")]]
		BackendProviderModule() = default;
		BackendProviderModule(const BackendProviderModule&) = delete;
		BackendProviderModule(BackendProviderModule&&) = delete;

		~BackendProviderModule() noexcept = default;

		virtual void StartUp(Application::IModuleContext& context) override;
		virtual void ShutDown(Application::IModuleContext& context) override;

		BackendProviderModule& operator =(const BackendProviderModule&) = delete;
		BackendProviderModule& operator =(BackendProviderModule&&) = delete;

	private:
		std::unique_ptr<BackendProvider> backendProvider;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	void BackendProviderModule::StartUp(Application::IModuleContext& context)
	{
		backendProvider = std::make_unique<BackendProvider>(context.Application());
	}

	void BackendProviderModule::ShutDown(Application::IModuleContext& context)
	{
		backendProvider.reset();
	}
}
