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

#define NOMINMAX
#include <d3d12.h>
#include <d3d12sdklayers.h>

export module PonyEngine.RenderDevice.D3D12.Impl:Debug;

import std;

import PonyEngine.Memory.WinAPI;

export namespace PonyEngine::RenderDevice::D3D12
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

		void EnableDebugLayer() const noexcept;
		void DisableDebugLayer() const noexcept;

		Debug& operator =(const Debug& other) noexcept = default;
		Debug& operator =(Debug&& other) noexcept = default;

	private:
		Memory::ComPtr<ID3D12Debug6> debug;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Debug::Debug(const bool enable)
	{
		if (enable)
		{
			if (const HRESULT result = D3D12GetDebugInterface(IID_PPV_ARGS(debug.GetAddress())); FAILED(result)) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to acquire debug interface: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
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

	void Debug::EnableDebugLayer() const noexcept
	{
		assert(IsValid() && "D3D12 debug is invalid.");
		debug->EnableDebugLayer();
	}

	void Debug::DisableDebugLayer() const noexcept
	{
		assert(IsValid() && "D3D12 debug is invalid.");
		debug->DisableDebugLayer();
	}
}
