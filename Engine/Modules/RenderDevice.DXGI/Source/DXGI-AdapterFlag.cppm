/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"
#include "PonyEngine/Utility/Enum.h"

export module PonyEngine.RenderDevice.DXGI:AdapterFlag;

import std;

export namespace PonyEngine::RenderDevice::DXGI
{
	enum class AdapterFlag : std::uint8_t
	{
		None = 0,
		Remote = 1 << 0,
		Software = 1 << 1,
		ACGCompatible = 1 << 2,
		SupportMonitoredFences = 1 << 3,
		SupportNonMonitoredFences = 1 << 4,
		KeyedMutexConformance = 1 << 5,
		All = (1 << 6) - 1
	};

	PONY_ENUM_MASK_FEATURES(AdapterFlag)

	[[nodiscard("Pure function")]]
	constexpr AdapterFlag ToAdapterFlags(DXGI_ADAPTER_FLAG3 flags) noexcept;
}

namespace PonyEngine::RenderDevice::DXGI
{
	constexpr AdapterFlag ToAdapterFlags(const DXGI_ADAPTER_FLAG3 flags) noexcept
	{
		constexpr std::array flagMap
		{
			std::pair(DXGI_ADAPTER_FLAG3_REMOTE, AdapterFlag::Remote),
			std::pair(DXGI_ADAPTER_FLAG3_SOFTWARE, AdapterFlag::Software),
			std::pair(DXGI_ADAPTER_FLAG3_ACG_COMPATIBLE, AdapterFlag::ACGCompatible),
			std::pair(DXGI_ADAPTER_FLAG3_SUPPORT_MONITORED_FENCES, AdapterFlag::SupportMonitoredFences),
			std::pair(DXGI_ADAPTER_FLAG3_SUPPORT_NON_MONITORED_FENCES, AdapterFlag::SupportNonMonitoredFences),
			std::pair(DXGI_ADAPTER_FLAG3_KEYED_MUTEX_CONFORMANCE, AdapterFlag::KeyedMutexConformance)
		};

		auto answer = AdapterFlag::None;
		for (const auto [dxgiFlag, adapterFlag] : flagMap)
		{
			answer |= flags & dxgiFlag ? adapterFlag : AdapterFlag::None;
		}

		return answer;
	}

	std::array<std::string_view, 6> AdapterFlagNames
	{
		"Remote",
		"Software",
		"ACGCompatible",
		"SupportMonitoredFences",
		"SupportNonMonitoredFences",
		"KeyedMutexConformance"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::DXGI::AdapterFlag, PonyEngine::RenderDevice::DXGI::AdapterFlagNames)
}
