/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display.Impl.WinAPI:WindowIcon;

import std;

export namespace PonyEngine::Display
{
	struct WindowIcon final
	{
		std::string_view bigIcon;
		std::string_view smallIcon;
	};
}
