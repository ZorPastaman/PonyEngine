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

export module PonyEngine.RenderDevice:TextureLayout;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class TextureLayout : std::uint8_t
	{
		Common,
		GenericRead,
		CopySource,
		CopyDestination,
		ShaderResource,
		UnorderedAccess,
		RenderTarget,
		DepthStencilRead,
		DepthStencilWrite,
		ResolveSource,
		ResolveDestination,
		Present,
		Undefined
	};
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 13> TextureLayoutNames
	{
		"Common",
		"GenericRead",
		"CopySource",
		"CopyDestination",
		"ShaderResource",
		"UnorderedAccess",
		"RenderTarget",
		"DepthStencilRead",
		"DepthStencilWrite",
		"ResolveSource",
		"ResolveDestination",
		"Present",
		"Undefined"
	};
}

export
{
	PONY_ENUM_VALUE_FORMATTER(PonyEngine::RenderDevice::TextureLayout, PonyEngine::RenderDevice::TextureLayoutNames)
}
