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

export module PonyEngine.Display:MouseButton;

import std;

export namespace PonyEngine::Display
{
	/// @brief Mouse button.
	enum class MouseButton : std::uint8_t
	{
		Left,
		Right,
		Middle,
		X1,
		X2
	};
}

namespace PonyEngine::Display
{
	/// @brief Mouse button names.
	constexpr std::array<std::string_view, 5> MouseButtonNames
	{
		"Left",
		"Right",
		"Middle",
		"X1",
		"X2"
	};
}

export
{
	PONY_ENUM_VALUE_FORMATTER(PonyEngine::Display::MouseButton, PonyEngine::Display::MouseButtonNames)
}
