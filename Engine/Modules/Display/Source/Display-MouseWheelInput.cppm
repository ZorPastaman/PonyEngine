/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:MouseWheelInput;

import :KeyModifier;
import :MouseWheel;
import :ToggleKey;

export namespace PonyEngine::Display
{
	/// @brief Mouse wheel input.
	struct MouseWheelInput final
	{
		float delta = 0.f; ///< Wheel delta.
		MouseWheel wheel = MouseWheel::Horizontal; ///< Mouse wheel.
		KeyModifierMask modifiers = KeyModifierMask::None; ///< Active modifiers.
		ToggleKeyMask toggles = ToggleKeyMask::None; ///< Active toggles.
	};
}
