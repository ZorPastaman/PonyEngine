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

export module PonyEngine.Display:ToggleKey;

import std;

import :KeyCode;

export namespace PonyEngine::Display
{
	enum class ToggleKey : std::uint8_t
	{
		Caps,
		Scroll,
		Num
	};

	enum class ToggleKeyMask : std::uint8_t
	{
		None = 0,
		Caps = 1 << 0,
		Scroll = 1 << 1,
		Num = 1 << 2,
		All = (1 << 3) - 1
	};

	PONY_ENUM_VALUE_MASK_FEATURES(ToggleKey, ToggleKeyMask)

	[[nodiscard("Pure function")]]
	constexpr KeyCode ToKeyCode(ToggleKey toggle) noexcept;
	[[nodiscard("Pure function")]]
	constexpr std::optional<ToggleKey> ToToggleKey(KeyCode keyCode) noexcept;
}

namespace PonyEngine::Display
{
	constexpr std::array<std::string_view, 3> ToggleKeyNames
	{
		"Caps",
		"Scroll",
		"Num"
	};

	constexpr KeyCode ToKeyCode(const ToggleKey toggle) noexcept
	{
		switch (toggle)
		{
		case ToggleKey::Caps:
			return KeyCode::CapsLock;
		case ToggleKey::Scroll:
			return KeyCode::ScrollLock;
		case ToggleKey::Num:
			return KeyCode::NumLock;
		default: [[unlikely]]
			assert(false && "Invalid toggle.");
			return KeyCode::CapsLock;
		}
	}

	constexpr std::optional<ToggleKey> ToToggleKey(const KeyCode keyCode) noexcept
	{
		switch (keyCode)
		{
		case KeyCode::CapsLock:
			return ToggleKey::Caps;
		case KeyCode::ScrollLock:
			return ToggleKey::Scroll;
		case KeyCode::NumLock:
			return ToggleKey::Num;
		default:
			return std::nullopt;
		}
	}
}

export
{
	PONY_ENUM_VALUE_MASK_FORMATTER(PonyEngine::Display::ToggleKey, PonyEngine::Display::ToggleKeyMask, PonyEngine::Display::ToggleKeyNames)
}
