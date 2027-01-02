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

export module PonyEngine.RenderDevice:TextureFormatSupport;

import std;

export namespace PonyEngine::RenderDevice
{
	enum class TextureFormatSupport : std::uint64_t
	{
		None = 0,
		Texture1D = 1 << 0,
		Texture2D = 1 << 1,
		Texture3D = 1 << 2,
		TextureCube = 1 << 3,
		CopySource = 1 << 4,
		CopyDestination = 1 << 5,
		ShaderResource = 1 << 6,
		UnorderedAccess = 1 << 7,
		RenderTarget = 1 << 8,
		DepthStencil = 1 << 9,
		BufferTexelShaderResource = 1 << 10,
		BufferTexelUnorderedAccess = 1 << 11,
		ShaderLoad = 1 << 12,
		ShaderMultiSampleLoad = 1 << 13,
		ShaderSample = 1 << 14,
		ShaderSampleComparison = 1 << 15,
		ShaderGather = 1 << 16,
		ShaderGatherComparison = 1 << 17,
		AtomicAdd = 1 << 18,
		AtomicBitwise = 1 << 19,
		AtomicCompareStore = 1 << 20,
		AtomicExchange = 1 << 21,
		AtomicCompareExchange = 1 << 22,
		AtomicSignedMinMax = 1 << 23,
		AtomicUnsignedMinMax = 1 << 24,
		UnorderedAccessLoad = 1 << 25,
		UnorderedAccessStore = 1 << 26,
		Castable = 1 << 27,
		BackBufferCastable = 1 << 28,
		SwapChain = 1 << 29,
		SRGB = 1 << 30,
		ArithmeticBlend = 1 << 31,
		LogicBlend = 1ull << 32,
		Resolve = 1ull << 33,
		All = (1ull << 34) - 1
	};

	PONY_ENUM_MASK_FEATURES(TextureFormatSupport)
}

namespace PonyEngine::RenderDevice
{
	constexpr std::array<std::string_view, 34> TextureFormatSupportNames
	{
		"Texture1D",
		"Texture2D",
		"Texture3D",
		"TextureCube",
		"CopySource",
		"CopyDestination",
		"ShaderResource",
		"UnorderedAccess",
		"RenderTarget",
		"DepthStencil",
		"BufferTexelShaderResource",
		"BufferTexelUnorderedAccess",
		"ShaderLoad",
		"ShaderMultiSampleLoad",
		"ShaderSample",
		"ShaderSampleComparison",
		"ShaderGather",
		"ShaderGatherComparison",
		"AtomicAdd",
		"AtomicBitwise",
		"AtomicCompareStore",
		"AtomicExchange",
		"AtomicCompareExchange",
		"AtomicSignedMinMax",
		"AtomicUnsignedMinMax",
		"UnorderedAccessLoad",
		"UnorderedAccessStore",
		"Castable",
		"BackBufferCastable",
		"SwapChain",
		"SRGB",
		"ArithmeticBlend",
		"LogicBlend",
		"Resolve"
	};
}

export
{
	PONY_ENUM_MASK_FORMATTER(PonyEngine::RenderDevice::TextureFormatSupport, PonyEngine::RenderDevice::TextureFormatSupportNames)
}
