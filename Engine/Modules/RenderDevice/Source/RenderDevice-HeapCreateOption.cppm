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

export module PonyEngine.RenderDevice:HeapCreateOption;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class HeapCreateOption : std::uint8_t
	{
		None = 0,
		NotZeroed = 1 << 0,
		All = (1 << 1) - 1
	};

	PONY_ENUM_MASK_FEATURES(HeapCreateOption)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 1> HeapCreateOptionNames
	{
		"NotZeroed"
	};
}

export 
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::HeapCreateOption, PonyEngine::RenderDevice::HeapCreateOptionNames)
}
