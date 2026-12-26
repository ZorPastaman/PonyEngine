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
	enum class BufferUsage : std::uint8_t
	{
		None = 0,
		ConstantBuffer = 1 << 0,
		ShaderResource = 1 << 1,
		RawShaderResource = 1 << 2,
		UnorderedAccess = 1 << 3,
		All = (1 << 4) - 1
	};

	PONY_ENUM_MASK_FEATURES(BufferUsage)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 4> BufferUsageNames
	{
		"ConstantBuffer",
		"ShaderResource",
		"RawShaderResource",
		"UnorderedAccess"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::BufferUsage, PonyEngine::RenderDevice::BufferUsageNames)
}
