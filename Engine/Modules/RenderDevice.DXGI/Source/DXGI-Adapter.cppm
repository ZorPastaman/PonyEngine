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

export module PonyEngine.RenderDevice.DXGI:Adapter;

import std;

import PonyEngine.Memory.WinAPI;

import :AdapterDesc;
import :AdapterFlag;
import :MemoryInfo;

export namespace PonyEngine::RenderDevice::DXGI
{
	class Adapter final
	{
	public:
		[[nodiscard("Pure constructor")]]
		Adapter() noexcept = default;
		[[nodiscard("Pure constructor")]]
		explicit Adapter(Memory::ComPtr<IDXGIAdapter4> adapter) noexcept;
		[[nodiscard("Pure constructor")]]
		Adapter(const Adapter& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Adapter(Adapter&& other) noexcept = default;

		~Adapter() noexcept = default;

		[[nodiscard("Pure function")]]
		bool IsValid() const noexcept;
		void Release() noexcept;

		[[nodiscard("Pure function")]]
		Memory::ComPtr<IUnknown> GetUnknown() const noexcept;
		[[nodiscard("Pure function")]]
		IUnknown* GetUnknownPointer() const noexcept;

		[[nodiscard("Pure function")]]
		AdapterDesc Description() const;

		[[nodiscard("Pure function")]]
		MemoryInfo MemoryStatus(bool local) const;
		
		Adapter& operator =(const Adapter& other) noexcept = default;
		Adapter& operator =(Adapter&& other) noexcept = default;

	private:
		Memory::ComPtr<IDXGIAdapter4> adapter;
	};
}

namespace PonyEngine::RenderDevice::DXGI
{
	Adapter::Adapter(Memory::ComPtr<IDXGIAdapter4> adapter) noexcept :
		adapter(std::move(adapter))
	{
	}

	bool Adapter::IsValid() const noexcept
	{
		return static_cast<bool>(adapter);
	}

	void Adapter::Release() noexcept
	{
		adapter.Reset();
	}

	Memory::ComPtr<IUnknown> Adapter::GetUnknown() const noexcept
	{
		return adapter;
	}

	IUnknown* Adapter::GetUnknownPointer() const noexcept
	{
		return adapter.Get();
	}

	AdapterDesc Adapter::Description() const
	{
		assert(IsValid() && "DXGI adapter is invalid.");

		auto desc = DXGI_ADAPTER_DESC3{};
		if (const HRESULT result = adapter->GetDesc3(&desc); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get adapter description: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		auto adapterDesc = AdapterDesc
		{
			.vendorId = desc.VendorId,
			.deviceId = desc.DeviceId,
			.subSysId = desc.SubSysId,
			.revision = desc.Revision,
			.dedicatedVideoMemory = desc.DedicatedVideoMemory,
			.dedicatedSystemMemory = desc.DedicatedSystemMemory,
			.sharedSystemMemory = desc.SharedSystemMemory,
			.adapterLuid = desc.AdapterLuid,
			.flags = ToAdapterFlags(desc.Flags)
		};
		std::memcpy(adapterDesc.description, desc.Description, sizeof(adapterDesc.description));

		return adapterDesc;
	}

	MemoryInfo Adapter::MemoryStatus(const bool local) const
	{
		assert(IsValid() && "DXGI adapter is invalid.");

		const auto group = local ? DXGI_MEMORY_SEGMENT_GROUP_LOCAL : DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL;
		auto info = DXGI_QUERY_VIDEO_MEMORY_INFO{};
		if (const HRESULT result = adapter->QueryVideoMemoryInfo(0u, group, &info); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get adapter memory info: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return MemoryInfo
		{
			.buffer = info.Budget,
			.usage = info.CurrentUsage
		};
	}
}
