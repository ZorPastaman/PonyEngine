/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:KeyInput;

import :KeyCode;
import :KeyModifier;
import :ToggleKey;

export namespace PonyEngine::Display
{
	struct KeyInput final
	{
		KeyCode keyCode;
		bool pressed;
		bool repeat;
		KeyModifierMask modifiers;
		ToggleKeyMask toggles;
	};
}
