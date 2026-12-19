/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice.Impl:RenderDeviceServiceModule;

import std;

import PonyEngine.Application;
import PonyEngine.RenderDevice.Ext;
import PonyEngine.Utility;

import :RenderDeviceService;

export namespace PonyEngine::RenderDevice
{
	class RenderDeviceServiceModule final : public Application::IModule
	{
	public:
		[[nodiscard("Pure constructor")]]
		RenderDeviceServiceModule() noexcept = default;
		RenderDeviceServiceModule(const RenderDeviceServiceModule&) = delete;
		RenderDeviceServiceModule(RenderDeviceServiceModule&&) = delete;

		~RenderDeviceServiceModule() noexcept = default;

		virtual void StartUp(Application::IModuleContext& context) override;
		virtual void ShutDown(Application::IModuleContext& context) override;

		RenderDeviceServiceModule& operator =(const RenderDeviceServiceModule&) = delete;
		RenderDeviceServiceModule& operator =(RenderDeviceServiceModule&&) = delete;

	private:
		std::unique_ptr<RenderDeviceService> renderDeviceService;
	};
}

namespace PonyEngine::RenderDevice
{
	void RenderDeviceServiceModule::StartUp(Application::IModuleContext& context)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		renderDeviceService = std::make_unique<RenderDeviceService>(context.Application());
		const auto renderDeviceServiceScopeGuard = Utility::ScopeGuard([&]() noexcept { renderDeviceService.reset(); }, scopeGuardFlag);
		context.AddInterface<IRenderDeviceService>(*renderDeviceService);
		const auto serviceScopeGuard = Utility::ScopeGuard([&]() noexcept { context.RemoveInterface<IRenderDeviceService>(*renderDeviceService); }, scopeGuardFlag);
		context.AddInterface<IRenderDeviceHub>(*renderDeviceService);

		scopeGuardFlag.Release();
	}

	void RenderDeviceServiceModule::ShutDown(Application::IModuleContext& context)
	{
		context.RemoveInterface<IRenderDeviceHub>(*renderDeviceService);
		context.RemoveInterface<IRenderDeviceService>(*renderDeviceService);
		renderDeviceService.reset();
	}
}
