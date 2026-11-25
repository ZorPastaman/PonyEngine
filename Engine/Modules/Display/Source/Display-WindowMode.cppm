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
	/// @note Can be used only if @p WindowSupport::fullscreen isn't @p nullopt.
	struct FullscreenWindowMode final
	{
		/// @brief Displays.
		/// @note All the handles must be valid.
		/// @note Must have at least one handle.
		/// @note Multiple handles are valid only if @p FullscreenWindowFeature::MultiDisplayWindow is supported.
		/// @note If the FullscreenWindowFeature::MultiWindowPerDisplay isn't supported and the display already has a window, the mode is invalid.
		std::span<const DisplayHandle> displays;
	};

	/// @brief Windowed window mode.
	/// @note Can be used only if @p WindowSupport::windowed isn't @p nullopt.
	struct WindowedWindowMode final
	{
		/// @brief Window size. If nullopt, the platform chooses an optimal size.
		/// @note If @p WindowedWindowFeature::Resizable isn't supported, it must be @p nullopt.
		std::optional<Math::Vector2<std::uint32_t>> size;
		/// @brief Window minimal size. If nullopt, the platform chooses an optimal size.
		/// @note If @p WindowedWindowFeature::ResizeLimits isn't supported, it must be @p nullopt.
		std::optional<Math::Vector2<std::uint32_t>> minSize;
		/// @brief Window maximal size. If nullopt, the platform chooses an optimal size.
		/// @note If @p WindowedWindowFeature::ResizeLimits isn't supported, it must be @p nullopt.
		std::optional<Math::Vector2<std::uint32_t>> maxSize;
		/// @brief Is the window resizable?
		/// @note If @p WindowedWindowFeature::ResizeForbiddable isn't supported, it must be @a true.
		bool resizable = true;
	};

	using WindowMode = std::variant<FullscreenWindowMode, WindowedWindowMode>; ///< Window mode.
}
