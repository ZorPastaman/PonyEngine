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

export module PonyEngine.Display:CursorSupport;

import std;

export namespace PonyEngine::Display
{
	enum class CursorFeature : std::uint8_t
	{
		None = 0,
		Shape = 1 << 0,
		Visibility = 1 << 1,
		ClippingInWindow = 1 << 2,
		ClippingInArea = 1 << 3,
		All = (1 << 4) - 1
	};

	PONY_ENUM_MASK_FEATURES(CursorFeature)

	struct CursorSupport final
	{
		CursorFeature features;
	};
}

namespace PonyEngine::Display
{
	constexpr std::array<std::string_view, 4> CursorFeatureNames
	{
		"Shape",
		"Visibility",
		"ClippingInWindow",
		"ClippingInArea"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::CursorFeature, PonyEngine::Display::CursorFeatureNames)
}
