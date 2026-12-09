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

export module PonyEngine.Display:WindowSupport;

import std;

import PonyEngine.Math;

export namespace PonyEngine::Display
{
	/// @brief Common window features.
	enum class CommonWindowFeature : std::uint8_t
	{
		None = 0,
		Title = 1 << 0, ///< Do windows support titles?
		Icon = 1 << 1, ///< Do windows support icons?
		QuitOnDestroy = 1 << 2, ///< Can windows submit a quit request on their destruction?
		Input = 1 << 3, ///< Do windows provide keyboard and mouse input?
		All = (1 << 4) - 1
	};

	/// @brief Fullscreen window features.
	enum class FullscreenWindowFeature : std::uint8_t
	{
		None = 0,
		MultiWindowPerDisplay = 1 << 0, ///< Can one display contain multiple windows?
		MultiDisplayWindow = 1 << 1, ///< Can one window occupy multiple displays?
		All = (1 << 2) - 1
	};

	/// @brief Windowed window features.
	enum class WindowedWindowFeature : std::uint8_t
	{
		None = 0,
		Resizable = 1 << 0, ///< Is resizable mode supported?
		NonResizable = 1 << 1, ///< Is non-resizable mode supported?
		ResizeLimits = 1 << 2, ///< Are resize limits supported?
		All = (1 << 3) - 1
	};

	PONY_ENUM_MASK_FEATURES(CommonWindowFeature)
	PONY_ENUM_MASK_FEATURES(FullscreenWindowFeature)
	PONY_ENUM_MASK_FEATURES(WindowedWindowFeature)

	/// @brief Fullscreen window support.
	struct FullscreenWindowSupport final
	{
		FullscreenWindowFeature features = FullscreenWindowFeature::None; ///< Fullscreen window features.
	};

	/// @brief Windowed window support.
	struct WindowedWindowSupport final
	{
		std::optional<Math::Vector2<std::uint32_t>> minSize; ///< Minimal window size. On platforms that don't allow the code set a window minimal size, it's @p nullopt.
		std::optional<Math::Vector2<std::uint32_t>> maxSize; ///< Maximal window size. On platforms that don't allow the code set a window maximal size, it's @p nullopt.
		WindowedWindowFeature features = WindowedWindowFeature::None; ///< Windowed window features.
	};

	/// @brief Window support.
	struct WindowSupport final
	{
		CommonWindowFeature commonFeatures = CommonWindowFeature::None; ///< Common window features.
		std::optional<FullscreenWindowSupport> fullscreen; ///< Fullscreen window support. On platforms that don't support fullscreen windows, it's @p nullopt.
		std::optional<WindowedWindowSupport> windowed; ///< Windowed window support. On platforms that don't support windowed windows, it's @p nullopt.
	};
}

namespace PonyEngine::Display
{
	/// @brief Common window feature names.
	constexpr std::array<std::string_view, 4> CommonWindowFeatureNames
	{
		"Title",
		"Icon",
		"QuitOnDestroy",
		"Input"
	};

	/// @brief Fullscreen window feature names.
	constexpr std::array<std::string_view, 2> FullscreenWindowFeatureNames
	{
		"MultiWindowPerDisplay",
		"MultiDisplayWindow"
	};

	/// @brief Windowed window feature names.
	constexpr std::array<std::string_view, 3> WindowedWindowFeatureNames
	{
		"Resizable",
		"Non-Resizable",
		"ResizeLimits"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::CommonWindowFeature, PonyEngine::Display::CommonWindowFeatureNames)
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::FullscreenWindowFeature, PonyEngine::Display::FullscreenWindowFeatureNames)
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::WindowedWindowFeature, PonyEngine::Display::WindowedWindowFeatureNames)
}
