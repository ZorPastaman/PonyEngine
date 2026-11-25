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
		ModeSwitchable = 1 << 0, ///< Is a window mode switchable after its creation?
		Title = 1 << 1, ///< Does a window support titles?
		Icon = 1 << 2, ///< Does a window support icons?
		Hidable = 1 << 3, ///< Can a window be hidden?
		QuitOnDestroy = 1 << 4, ///< Can a window submits a quit request on its destruction?
		All = (1 << 5) - 1
	};

	/// @brief Fullscreen window features.
	enum class FullscreenWindowFeature : std::uint8_t
	{
		None = 0,
		MultiWindowPerDisplay = 1 << 0, ///< Can one display contain multiple windows?
		MultiDisplayWindow = 1 << 1, ///< Can one window occupy multiple displays?
		Changeable = 1 << 2, ///< Can a fullscreen mode be changed after a window creation?
		All = (1 << 3) - 1
	};

	/// @brief Windowed window features.
	enum class WindowedWindowFeature : std::uint8_t
	{
		None = 0,
		Resizable = 1 << 0, ///< Can the code control a window size?
		ResizeForbiddable = 1 << 1, ///< Is it possible to forbid window resizing from a platform?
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
		std::optional<Math::Vector2<std::uint32_t>> minSize; ///< Minimal window size. On platforms that don't allow the code set a window size, it's @p nullopt.
		std::optional<Math::Vector2<std::uint32_t>> maxSize; ///< Maximal window size. On platforms that don't allow the code set a window size, it's @p nullopt.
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
	constexpr std::array<std::string_view, 5> CommonWindowFeatureNames
	{
		"ModeSwitchable",
		"Title",
		"Icon",
		"Hidable",
		"QuitOnDestroy"
	};

	/// @brief Fullscreen window feature names.
	constexpr std::array<std::string_view, 3> FullscreenWindowFeatureNames
	{
		"MultiWindowPerDisplay",
		"MultiDisplayWindow",
		"Changeable"
	};

	/// @brief Windowed window feature names.
	constexpr std::array<std::string_view, 3> WindowedWindowFeatureNames
	{
		"Resizable",
		"ResizeForbiddable",
		"ResizeLimits"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::CommonWindowFeature, PonyEngine::Display::CommonWindowFeatureNames)
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::FullscreenWindowFeature, PonyEngine::Display::FullscreenWindowFeatureNames)
	PONY_ENUM_MASK_FORMATTER(PonyEngine::Display::WindowedWindowFeature, PonyEngine::Display::WindowedWindowFeatureNames)
}
