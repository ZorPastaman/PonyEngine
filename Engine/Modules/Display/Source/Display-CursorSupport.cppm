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
	/// @brief Cursor features.
	enum class CursorFeature : std::uint8_t
	{
		None = 0,
		Shape = 1 << 0, ///< It's possible to change a cursor shape (visual image).
		Visibility = 1 << 1, ///< It's possible to change cursor visibility.
		ClippingInWindow = 1 << 2, ///< It's possible to clip a cursor inside a window.
		ClippingInArea = 1 << 3, /// It's possible to clip a cursor inside a window area.
		All = (1 << 4) - 1
	};

	PONY_ENUM_MASK_FEATURES(CursorFeature)

	/// @brief Cursor support.
	struct CursorSupport final
	{
		CursorFeature features; ///< Cursor features.
	};
}

namespace PonyEngine::Display
{
	/// @brief Cursor feature names.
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
