/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Log.Console.Impl:ConsoleLoggerModule;

import std;

import PonyEngine.Application;
import PonyEngine.Log.Ext;
import PonyEngine.Utility;

import :ConsoleLogger;

export namespace PonyEngine::Log::Console
{
	/// @brief Console logger module.
	class ConsoleLoggerModule final : public Application::IModule
	{
	public:
		[[nodiscard("Pure constructor")]]
		ConsoleLoggerModule() noexcept = default;
		ConsoleLoggerModule(const ConsoleLoggerModule&) = delete;
		ConsoleLoggerModule(ConsoleLoggerModule&&) = delete;

		~ConsoleLoggerModule() noexcept = default;

		virtual void StartUp(Application::IModuleContext& context) override;
		virtual void ShutDown(Application::IModuleContext& context) override;

		ConsoleLoggerModule& operator =(const ConsoleLoggerModule&) = delete;
		ConsoleLoggerModule& operator =(ConsoleLoggerModule&&) = delete;

	private:
		std::unique_ptr<ConsoleLogger> logger; ///< Console logger.
	};
}

namespace PonyEngine::Log::Console
{
	void ConsoleLoggerModule::StartUp(Application::IModuleContext& context)
	{
		ILogHub* const logHub = context.Application().FindInterface<ILogHub>();
		if (!logHub) [[unlikely]]
		{
			return;
		}

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		logger = std::make_unique<ConsoleLogger>();
		const auto loggerScopeGuard = Utility::ScopeGuard([&]() noexcept { logger.reset(); }, scopeGuardFlag);
		logHub->AddLogger(*logger);

		scopeGuardFlag.Release();
	}

	void ConsoleLoggerModule::ShutDown(Application::IModuleContext& context)
	{
		if (!logger) [[unlikely]]
		{
			return;
		}

		ILogHub& logHub = context.Application().GetInterface<ILogHub>();
		logHub.RemoveLogger(*logger);
		logger.reset();
	}
}
