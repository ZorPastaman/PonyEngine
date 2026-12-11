/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display.Impl.WinAPI:WindowState;

import std;

import PonyEngine.Display;
import PonyEngine.Math;

export namespace PonyEngine::Display
{
	/// @brief Fullscreen position size mode.
	struct FullscreenPositionSizeMode final
	{
	};
	/// @brief Windowed position size mode.
	struct WindowedPositionSizeMode final
	{
		std::optional<Math::Vector2<int>> minSize; ///< Minimal size.
		std::optional<Math::Vector2<int>> maxSize; ///< Maximal size.
	};
	using PositionSizeMode = std::variant<FullscreenPositionSizeMode, WindowedPositionSizeMode>; ///< Position size mode.

	/// @brief Window state.
	struct WindowState final
	{
		PositionSizeMode positionSizeMode; ///< Position size mode.
		std::optional<std::size_t> iconIndex; ///< Icon index.
		bool quitOnDestroy = false; ///< Is quit on destroy enabled?
	};
}
