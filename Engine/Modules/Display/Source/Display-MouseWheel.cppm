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

export module PonyEngine.Display:MouseWheel;

import std;

export namespace PonyEngine::Display
{
	/// @brief Mouse wheel.
	enum class MouseWheel : std::uint8_t
	{
		Horizontal,
		Vertical
	};
}

namespace PonyEngine::Display
{
	/// @brief Mouse wheel names.
	constexpr std::array<std::string_view, 2> MouseWheelNames
	{
		"Horizontal",
		"Vertical"
	};
}

export
{
	PONY_ENUM_VALUE_FORMATTER(PonyEngine::Display::MouseWheel, PonyEngine::Display::MouseWheelNames)
}
