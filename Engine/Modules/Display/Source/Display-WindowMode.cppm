/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:WindowMode;

import std;

import PonyEngine.Math;

import :DisplayHandle;

export namespace PonyEngine::Display
{
	/// @brief Fullscreen window mode.
	struct FullscreenWindowMode final
	{
		/// @brief Displays.
		/// @remark If empty, the display will be chosen automatically.
		/// @note All the handles must be valid, and the display must be connected.
		std::span<const DisplayHandle> displays;
	};

	/// @brief Resizable window mode.
	struct ResizableWindowMode final
	{
		std::optional<Math::Vector2<std::uint32_t>> minSize; ///< Window minimal size. If nullopt, the platform chooses an optimal size.
		std::optional<Math::Vector2<std::uint32_t>> maxSize; ///< Window maximal size. If nullopt, the platform chooses an optimal size.
	};
	/// @brief Non-resizable mode.
	struct NonResizableWindowMode final
	{
		std::optional<Math::Vector2<std::uint32_t>> size; ///< Window size. If nullopt, the platform chooses an optimal size.
	};
	using ResizeMode = std::variant<ResizableWindowMode, NonResizableWindowMode>; ///< Resize mode.

	/// @brief Windowed window mode.
	struct WindowedWindowMode final
	{
		ResizeMode resizeMode; ///< Resize mode.
	};

	using WindowMode = std::variant<FullscreenWindowMode, WindowedWindowMode>; ///< Window mode.
}
