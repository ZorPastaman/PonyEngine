/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display.Impl.WinAPI:WindowStatus;

export namespace PonyEngine::Display
{
	struct WindowStatus final
	{
		wchar_t highSurrogateInput = L'\0';
	};
}
