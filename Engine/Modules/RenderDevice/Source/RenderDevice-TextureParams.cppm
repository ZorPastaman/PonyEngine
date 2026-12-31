/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureParams;

import std;

import PonyEngine.Math;

import :DepthStencil;
import :TextureFormat;

export namespace PonyEngine::RenderDevice
{
	struct SampleParams final
	{
		std::uint32_t count = 1u;
		std::uint32_t quality = 0u;
	};

	using TextureSize = std::variant<Math::Vector1<std::uint32_t>, Math::Vector2<std::uint32_t>, Math::Vector3<std::uint32_t>>;

	struct TextureParams final
	{
		TextureFormat format;
		SampleParams sample;
		TextureSize size;
		std::uint32_t mipCount = 1u;
		std::uint32_t arraySize = 1u;
	};
}
