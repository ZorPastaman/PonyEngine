/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:MouseButtonInput;

import :KeyModifier;
import :MouseButton;
import :ToggleKey;

export namespace PonyEngine::Display
{
	/// @brief Mouse button input.
	struct MouseButtonInput final
	{
		MouseButton button = MouseButton::Left; ///< Mouse button.
		bool pressed = false; ///< Is the button pressed?
		bool doubleClick = false; ///< Is it a double click?
		KeyModifierMask modifiers = KeyModifierMask::None; ///< Active modifiers.
		ToggleKeyMask toggles = ToggleKeyMask::None; ///< Active toggles.
	};
}
