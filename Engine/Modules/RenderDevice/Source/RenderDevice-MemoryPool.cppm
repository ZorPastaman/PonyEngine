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

export module PonyEngine.RenderDevice:MemoryPool;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class MemoryPool : std::uint8_t
	{
		Local,
		System
	};
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 2> MemoryPoolNames
	{
		"Local",
		"System"
	};
}

export 
{
	PONY_ENUM_VALUE_FORMATTER(PonyEngine::RenderDevice::MemoryPool, PonyEngine::RenderDevice::MemoryPoolNames)
}
