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

export module PonyEngine.RenderDevice:CpuPageProperty;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class CpuPageProperty : std::uint8_t
	{
		NotAvailable,
		WriteCombine,
		WriteBack
	};
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 3> CpuPagePropertyNames
	{
		"NotAvailable",
		"WriteCombine",
		"WriteBack"
	};
}

export
{
	PONY_ENUM_VALUE_FORMATTER(PonyEngine::RenderDevice::CpuPageProperty, PonyEngine::RenderDevice::CpuPagePropertyNames)
}
