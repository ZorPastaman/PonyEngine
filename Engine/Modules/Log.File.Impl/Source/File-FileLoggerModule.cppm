/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Macro/Text.h"

export module PonyEngine.Log.File.Impl:FileLoggerModule;

import std;

import PonyEngine.Application;
import PonyEngine.Log.Ext;
import PonyEngine.Utility;

import :FileLogger;

export namespace PonyEngine::Log::File
{
	/// @brief File logger module.
	class FileLoggerModule final : public Application::IModule
	{
	public:
		[[nodiscard("Pure constuctor")]]
		FileLoggerModule() noexcept = default;
		FileLoggerModule(const FileLoggerModule&) = delete;
		FileLoggerModule(FileLoggerModule&&) = delete;

		~FileLoggerModule() noexcept = default;

		virtual void StartUp(Application::IModuleContext& context) override;
		virtual void ShutDown(Application::IModuleContext& context) override;

		FileLoggerModule& operator =(const FileLoggerModule&) = delete;
		FileLoggerModule& operator =(FileLoggerModule&&) = delete;

	private:
		std::unique_ptr<FileLogger> logger; ///< File logger.
	};
}

namespace PonyEngine::Log::File
{
	void FileLoggerModule::StartUp(Application::IModuleContext& context)
	{
		ILogHub* const logHub = context.Application().FindInterface<ILogHub>();
		if (!logHub) [[unlikely]]
		{
			return;
		}

		const std::filesystem::path logPath = (context.Application().LocalDataDirectory() / PONY_STRINGIFY_VALUE(PONY_ENGINE_LOG_FILE_PATH)).lexically_normal();
		if (std::filesystem::exists(logPath)) [[likely]]
		{
			const std::filesystem::path prevLogPath = logPath.parent_path() / (logPath.stem().string() + "_prev" + logPath.extension().string());
			std::filesystem::copy_file(logPath, prevLogPath, std::filesystem::copy_options::overwrite_existing);
		}
		else [[unlikely]]
		{
			std::filesystem::create_directories(logPath.parent_path());
		}

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		logger = std::make_unique<FileLogger>(logPath);
		const auto loggerScopeGuard = Utility::ScopeGuard([&]() noexcept { logger.reset(); }, scopeGuardFlag);
		logHub->AddLogger(*logger);

		scopeGuardFlag.Release();
	}

	void FileLoggerModule::ShutDown(Application::IModuleContext& context)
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
