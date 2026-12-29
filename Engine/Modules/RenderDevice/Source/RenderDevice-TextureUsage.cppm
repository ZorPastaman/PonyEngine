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

export module PonyEngine.RenderDevice:TextureUsage;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class TextureUsage : std::uint8_t
	{
		None = 0,
		CopySource = 1 << 0,
		CopyDestination = 1 << 1,
		ShaderResource = 1 << 2,
		UnorderedAccess = 1 << 3,
		RenderTarget = 1 << 4,
		DepthStencil = 1 << 5,
		QueueShared = 1 << 6,
		All = (1 << 7) - 1
	};

	PONY_ENUM_MASK_FEATURES(TextureUsage)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 7> TextureUsageNames
	{
		"CopySource",
		"CopyDestination",
		"ShaderResource",
		"UnorderedAccess",
		"RenderTarget",
		"DepthStencil",
		"QueueShared"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::TextureUsage, PonyEngine::RenderDevice::TextureUsageNames)
}
