/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <cassert>

#include "PonyEngine/Utility/Enum.h"

export module PonyEngine.Display:KeyModifier;

import std;

import :KeyCode;

export namespace PonyEngine::Display
{
	enum class KeyModifier : std::uint8_t
	{
		Shift,
		Ctrl,
		Alt
	};

	enum class KeyModifierMask : std::uint8_t
	{
		None = 0,
		Shift = 1 << 0,
		Ctrl = 1 << 1,
		Alt = 1 << 2,
		All = (1 << 3) - 1
	};

	PONY_ENUM_VALUE_MASK_FEATURES(KeyModifier, KeyModifierMask)

	[[nodiscard("Pure function")]]
	constexpr KeyCode ToKeyCode(KeyModifier modifier) noexcept;
	[[nodiscard("Pure function")]]
	constexpr std::optional<KeyModifier> ToKeyModifier(KeyCode keyCode) noexcept;
}

namespace PonyEngine::Display
{
	constexpr std::array<std::string_view, 3> KeyModifierNames
	{
		"Shift",
		"Ctrl",
		"Alt"
	};

	constexpr KeyCode ToKeyCode(const KeyModifier modifier) noexcept
	{
		switch (modifier)
		{
		case KeyModifier::Shift:
			return KeyCode::Shift;
		case KeyModifier::Ctrl:
			return KeyCode::Ctrl;
		case KeyModifier::Alt:
			return KeyCode::Alt;
		default: [[unlikely]]
			assert(false && "Invalid modifier.");
			return KeyCode::Shift;
		}
	}

	constexpr std::optional<KeyModifier> ToKeyModifier(const KeyCode keyCode) noexcept
	{
		switch (keyCode)
		{
		case KeyCode::Shift:
			return KeyModifier::Shift;
		case KeyCode::Ctrl:
			return KeyModifier::Ctrl;
		case KeyCode::Alt:
			return KeyModifier::Alt;
		default:
			return std::nullopt;
		}
	}
}

export
{
	PONY_ENUM_VALUE_MASK_FORMATTER(PonyEngine::Display::KeyModifier, PonyEngine::Display::KeyModifierMask, PonyEngine::Display::KeyModifierNames)
}
