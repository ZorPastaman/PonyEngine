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

export module PonyEngine.RenderDevice:TextureFeature;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class TextureFeature : std::uint8_t
	{
		None = 0,
		OptimizedClearValue = 1 << 0,
		QueueOptimizedLayout = 1 << 1,
		All = (1 << 2) - 1
	};

	PONY_ENUM_MASK_FEATURES(TextureFeature)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 2> TextureFeatureNames
	{
		"OptimizedClearValue",
		"QueueOptimizedLayout"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::TextureFeature, PonyEngine::RenderDevice::TextureFeatureNames)
}
