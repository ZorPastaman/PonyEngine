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
	/// @brief Key input.
	struct KeyInput final
	{
		KeyCode keyCode = KeyCode::A; ///< Key code.
		bool pressed = false; ///< Is the key pressed now?
		bool repeat = false; ///< Is it a repeat message?
		KeyModifierMask modifiers = KeyModifierMask::None; ///< Active modifiers.
		ToggleKeyMask toggles = ToggleKeyMask::None; ///< Active toggles.
	};
}
