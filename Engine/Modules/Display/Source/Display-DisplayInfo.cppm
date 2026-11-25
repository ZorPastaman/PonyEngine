/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:DisplayInfo;

import std;

import PonyEngine.Math;

import :ColorMode;

export namespace PonyEngine::Display
{
	/// @brief Display source info.
	struct DisplaySourceInfo final
	{
		std::string_view name; ///< Display source name.

		Math::Vector2<std::uint32_t> resolution; ///< Display source resolution in pixels.
		Math::Rational<std::uint32_t> refreshRate; ///< Display source refresh rate.
	};

	/// @brief Display target info.
	struct DisplayTargetInfo final
	{
		std::string_view name; ///< Display target name.
		std::string_view friendlyName; ///< Display friendly target name.

		Math::Vector2<std::uint32_t> resolution; ///< Display target resolution in pixels.
		Math::Rational<std::uint32_t> refreshRate; ///< Display target refresh rate.

		float sdrWhiteLevel = 0.f; ///< SDR mode white level in nits.
		ColorMode colorMode = ColorMode::SDR; ///< Display active color mode.
		std::uint8_t bitsPerColorChannel = 0u; ///< How many bits per color channel the display supports.
	};
}
