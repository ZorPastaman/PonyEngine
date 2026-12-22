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

export module PonyEngine.RenderDevice.DXGI:Factory;

import std;

import PonyEngine.Memory.WinAPI;

import :Adapter;

export namespace PonyEngine::RenderDevice::DXGI
{
	class Factory final
	{
	public:
		[[nodiscard("Pure constructor")]]
		Factory() noexcept = default;
		[[nodiscard("Pure constructor")]]
		explicit Factory(bool debug);
		[[nodiscard("Pure constructor")]]
		Factory(const Factory& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Factory(Factory&&) noexcept = default;

		~Factory() noexcept = default;

		[[nodiscard("Pure function")]]
		bool IsValid() const noexcept;
		void Release() noexcept;

		[[nodiscard("Pure function")]]
		std::optional<Adapter> Adapter(UINT index) const;

		Factory& operator =(const Factory& other) noexcept = default;
		Factory& operator =(Factory&& other) noexcept = default;

	private:
		Memory::ComPtr<IDXGIFactory7> factory; ///< DXGI factory.
	};
}

namespace PonyEngine::RenderDevice::DXGI
{
	Factory::Factory(const bool debug)
	{
		const UINT factoryFlags = debug ? DXGI_CREATE_FACTORY_DEBUG : 0u;
		if (const HRESULT result = CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(factory.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire DXGI factory: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
	}

	bool Factory::IsValid() const noexcept
	{
		return static_cast<bool>(factory);
	}

	void Factory::Release() noexcept
	{
		factory.Reset();
	}

	std::optional<Adapter> Factory::Adapter(const UINT index) const
	{
		assert(IsValid() && "DXGI factory is invalid.");

		Memory::ComPtr<IDXGIAdapter4> adapter;
		if (const HRESULT result = factory->EnumAdapterByGpuPreference(index, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(adapter.GetAddress())); FAILED(result)) [[unlikely]]
		{
			if (result != DXGI_ERROR_NOT_FOUND) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to enumerate DXGI adapter: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
			}

			return std::nullopt;
		}

		return DXGI::Adapter(std::move(adapter));
	}
}
