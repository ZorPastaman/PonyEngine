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
	/// @brief Window status.
	struct WindowStatus final
	{
		wchar_t highSurrogateCharInput = L'\0'; ///< Last high surrogate char from WM_CHAR.
	};
}
