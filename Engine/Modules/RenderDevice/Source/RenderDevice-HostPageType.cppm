/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Enum.h"

export module PonyEngine.RenderDevice:HostPageType;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class HostPageType : std::uint8_t
	{
		WriteCombine,
		WriteBack
	};

	enum class HostPageTypeMask : std::uint8_t
	{
		None = 0,
		WriteCombine = 1 << 0,
		WriteBack = 1 << 1,
		All = (1 << 2) - 1
	};

	PONY_ENUM_VALUE_MASK_FEATURES(HostPageType, HostPageTypeMask)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 2> HostPageTypeNames
	{
		"WriteCombine",
		"WriteBack"
	};
}

export
{
	PONY_ENUM_VALUE_MASK_FORMATTER(PonyEngine::RenderDevice::HostPageType, PonyEngine::RenderDevice::HostPageTypeMask, PonyEngine::RenderDevice::HostPageTypeNames)
}
