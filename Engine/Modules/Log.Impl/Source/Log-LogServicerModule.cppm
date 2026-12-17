/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Log.Impl:LogServiceModule;

import std;

import PonyEngine.Application;
import PonyEngine.Log.Ext;
import PonyEngine.Utility;

import :LogService;

export namespace PonyEngine::Log
{
	/// @brief Logger module.
	class LogServiceModule final : public Application::IModule
	{
	public:
		[[nodiscard("Pure constructor")]]
		LogServiceModule() noexcept = default;
		LogServiceModule(const LogServiceModule&) = delete;
		LogServiceModule(LogServiceModule&&) = delete;

		~LogServiceModule() noexcept = default;

		virtual void StartUp(Application::IModuleContext& context) override;
		virtual void ShutDown(Application::IModuleContext& context) override;

		LogServiceModule& operator =(const LogServiceModule&) = delete;
		LogServiceModule& operator =(LogServiceModule&&) = delete;

	private:
		std::unique_ptr<LogService> logService; ///< Log service.
	};
}

namespace PonyEngine::Log
{
	void LogServiceModule::StartUp(Application::IModuleContext& context)
	{
		if (std::ranges::contains(context.Application().CommandLine(), "--no-log")) [[unlikely]]
		{
			return;
		}

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		logService = std::make_unique<LogService>(context.Application());
		const auto logServiceScopeGuard = Utility::ScopeGuard([&]() noexcept { logService.reset(); }, scopeGuardFlag);
		context.AddInterface<ILogService>(*logService);
		const auto logServiceInterfaceScopeGuard = Utility::ScopeGuard([&]() noexcept { context.RemoveInterface<ILogService>(*logService); }, scopeGuardFlag);
		context.AddInterface<ILogHub>(*logService);

		scopeGuardFlag.Release();
	}

	void LogServiceModule::ShutDown(Application::IModuleContext& context)
	{
		if (!logService) [[unlikely]]
		{
			return;
		}

		context.RemoveInterface<ILogHub>(*logService);
		context.RemoveInterface<ILogService>(*logService);
		logService.reset();
	}
}
