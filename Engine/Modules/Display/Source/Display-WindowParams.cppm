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
		WindowMode mode; ///< Window mode. Must be of a supported type.
		std::optional<std::string_view> title; ///< Window title. Must be @p nullopt on platforms that don't support titles. On other platform @p nullopt means a default name.
		bool hidden = false; ///< Is the window hidden? Must be false on platforms that don't support hidden windows.
		bool quitOnDestroy = false; ///< Should the window submits a quit request on its destruction?
	};
}
