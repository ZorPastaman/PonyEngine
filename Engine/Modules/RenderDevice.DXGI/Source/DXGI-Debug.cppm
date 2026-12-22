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

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"
#include "PonyEngine/RenderDevice/DXGI/DXGIDebug.h"

export module PonyEngine.RenderDevice.DXGI:Debug;

import std;

import PonyEngine.Memory.WinAPI;

export namespace PonyEngine::RenderDevice::DXGI
{
	class Debug final
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Debug(bool enable = false);
		[[nodiscard("Pure constructor")]]
		Debug(const Debug& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Debug(Debug&& other) noexcept = default;

		~Debug() noexcept = default;

		[[nodiscard("Pure function")]]
		bool IsValid() const noexcept;
		void Release() noexcept;

		void ReportLiveObjects() const;

		Debug& operator =(const Debug& other) noexcept = default;
		Debug& operator =(Debug&& other) noexcept = default;

	private:
		Memory::ComPtr<IDXGIDebug1> debug; ///< DXGI debug.
	};
}

namespace PonyEngine::RenderDevice::DXGI
{
	Debug::Debug(const bool enable)
	{
		if (enable)
		{
			if (const HRESULT result = DXGIGetDebugInterface1(0, IID_PPV_ARGS(debug.GetAddress())); FAILED(result)) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to acquire DXGI debug interface: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
			}
		}
	}

	bool Debug::IsValid() const noexcept
	{
		return static_cast<bool>(debug);
	}

	void Debug::Release() noexcept
	{
		debug.Reset();
	}

	void Debug::ReportLiveObjects() const
	{
		assert(IsValid() && "DXGI debug is invalid");

		if (const HRESULT result = debug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_ALL); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to report live objects. Result: '0x{:X}'.", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
	}
}
