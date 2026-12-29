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

export module PonyEngine.RenderDevice:BufferUsage;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class BufferUsage : std::uint16_t
	{
		None = 0,
		CopySource = 1 << 0,
		CopyDestination = 1 << 1,
		ConstantBuffer = 1 << 2,
		ShaderResource = 1 << 3,
		RawShaderResource = 1 << 4,
		TexelShaderResource = 1 << 5,
		UnorderedAccess = 1 << 6,
		RawUnorderedAccess = 1 << 7,
		TexelUnorderedAccess = 1 << 8,
		QueueShared = 1 << 9,
		All = (1 << 10) - 1
	};

	PONY_ENUM_MASK_FEATURES(BufferUsage)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 10> BufferUsageNames
	{
		"CopySource",
		"CopyDestination",
		"ConstantBuffer",
		"ShaderResource",
		"RawShaderResource",
		"TexelShaderResource",
		"UnorderedAccess",
		"RawUnorderedAccess",
		"TexelUnorderedAccess",
		"QueueShared"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::BufferUsage, PonyEngine::RenderDevice::BufferUsageNames)
}
