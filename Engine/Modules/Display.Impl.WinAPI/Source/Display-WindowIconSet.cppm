/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

export module PonyEngine.Display.Impl.WinAPI:WindowIconSet;

export namespace PonyEngine::Display
{
	/// @brief Window icon set.
	struct WindowIconSet final
	{
		HICON bigIcon = nullptr; ///< Big icon.
		HICON smallIcon = nullptr; ///< Small icon.
	};
}
