/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Log/Log.h"

#include <dxgi1_6.h>
#ifndef NDEBUG
#include <dxgidebug.h>
#endif

export module PonyEngine.RenderDevice.DXGI:Factory;

import std;

import PonyEngine.Application;
import PonyEngine.Memory.WinAPI;
import PonyEngine.Log;

export namespace PonyEngine::RenderDevice::DXGI
{
	class Factory final
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Factory(const Application::IApplication& application);
		Factory(const Factory&) = delete;
		Factory(Factory&&) = delete;

		~Factory() noexcept;

		Factory& operator =(const Factory&) = delete;
		Factory& operator =(Factory&&) = delete;

	private:
		Log::ILogService* logService;

#ifndef NDEBUG
		Memory::ComPtr<IDXGIDebug1> debug; ///< DXGI debug.
#endif
		Memory::ComPtr<IDXGIFactory7> factory; ///< DXGI factory.
	};
}

namespace PonyEngine::RenderDevice::DXGI
{
	Factory::Factory(const Application::IApplication& application) :
		logService{application.FindInterface<Log::ILogService>()}
	{
#ifndef NDEBUG
		PONY_LOG(logService, Log::LogType::Info, "Acquiring DXGI debug interface...");
		if (const HRESULT result = DXGIGetDebugInterface1(0, IID_PPV_ARGS(debug.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire DXGI debug interface: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
		PONY_LOG(logService, Log::LogType::Info, "Acquiring DXGI debug interface done.");
#endif

		UINT factoryFlags = 0;
#ifndef NDEBUG
		factoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
#endif
		PONY_LOG(logService, Log::LogType::Info, "Acquiring DXGI factory... Factory flags: '0x{:X}'.", factoryFlags);
		if (const HRESULT result = CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(factory.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire DXGI factory: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
		PONY_LOG(logService, Log::LogType::Info, "Acquiring DXGI factory done.");
	}

	Factory::~Factory() noexcept
	{
		PONY_LOG(logService, Log::LogType::Info, "Releasing DXGI factory...");
		factory.Reset();
		PONY_LOG(logService, Log::LogType::Info, "Releasing DXGI factory done.");

#ifndef NDEBUG
		PONY_LOG(logService, Log::LogType::Info, "Reporting DXGI live objects...");
		if (const HRESULT result = debug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_ALL); FAILED(result)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to report live objects. Result: '0x{:X}'.", static_cast<std::make_unsigned_t<HRESULT>>(result));
		}
		PONY_LOG(logService, Log::LogType::Info, "Reporting DXGI live objects done.");

		PONY_LOG(logService, Log::LogType::Info, "Releasing DXGI debug interface...");
		debug.Reset();
		PONY_LOG(logService, Log::LogType::Info, "Releasing DXGI debug interface done.");
#endif
	}
}
