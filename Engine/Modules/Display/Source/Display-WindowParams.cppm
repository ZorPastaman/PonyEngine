/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:WindowParams;

import std;

import :WindowMode;

export namespace PonyEngine::Display
{
	/// @brief Window parameters.
	struct WindowParams final
	{
		WindowMode mode; ///< Window mode.
		std::optional<std::string_view> title; ///< Window title. If nullopt, the default name will be set.
		std::optional<std::size_t> iconIndex; ///< Window icon index. If nullopt, the default icon will be set.
		bool quitOnDestroy = false; ///< Should the window submits a quit request on its destruction?
	};
}
