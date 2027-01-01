/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Enum.h"

export module PonyEngine.RenderDevice:TextureCreateOption;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class TextureCreateOption : std::uint8_t
	{
		None = 0,
		CubeCompatible = 1 << 0,
		QueueShared = 1 << 1,
		All = (1 << 2) - 1
	};

	PONY_ENUM_MASK_FEATURES(TextureCreateOption)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 2> TextureCreateOptionNames
	{
		"CubeCompatible",
		"QueueShared"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::TextureCreateOption, PonyEngine::RenderDevice::TextureCreateOptionNames)
}
