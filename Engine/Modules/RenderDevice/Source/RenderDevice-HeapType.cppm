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

export module PonyEngine.RenderDevice:HeapType;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class HeapType : std::uint8_t
	{
		Default,
		Upload,
		Readback,
		LocalUpload
	};

	enum class HeapTypeMask : std::uint8_t
	{
		None = 0,
		Default = 1 << 0,
		Upload = 1 << 1,
		Readback = 1 << 2,
		LocalUpload = 1 << 3,
		All = (1 << 4) - 1
	};

	PONY_ENUM_VALUE_MASK_FEATURES(HeapType, HeapTypeMask)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 4> HeapTypeNames
	{
		"Default",
		"Upload",
		"Readback",
		"LocalUpload"
	};
}

export
{
	PONY_ENUM_VALUE_MASK_FORMATTER(PonyEngine::RenderDevice::HeapType, PonyEngine::RenderDevice::HeapTypeMask, PonyEngine::RenderDevice::HeapTypeNames)
}
