/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureProperties;

import std;

import PonyEngine.Math;

import :DepthStencil;
import :TextureFormat;

export namespace PonyEngine::RenderDevice
{
	struct SampleProperties final
	{
		std::uint32_t count = 1u;
		std::uint32_t quality = 0u;
	};

	struct Texture1DProperties final
	{
		Math::Vector1<std::uint32_t> size = Math::Vector1<std::uint32_t>::One();
		std::uint32_t mipCount = 1u;
		std::uint32_t arraySize = 1u;
	};
	struct Texture2DProperties final
	{
		Math::Vector2<std::uint32_t> size = Math::Vector2<std::uint32_t>::One();
		std::uint32_t mipCount = 1u;
		std::uint32_t arraySize = 1u;
	};
	struct Texture2DMSProperties final
	{
		SampleProperties sample;
		Math::Vector2<std::uint32_t> size = Math::Vector2<std::uint32_t>::One();
		std::uint32_t arraySize = 1u;
	};
	struct Texture3DProperties final
	{
		Math::Vector3<std::uint32_t> size = Math::Vector3<std::uint32_t>::One();
		std::uint32_t mipCount = 1u;
	};
	using TextureDimensionProperties = std::variant<Texture1DProperties, Texture2DProperties, Texture2DMSProperties, Texture3DProperties>;

	struct TextureProperties final
	{
		TextureFormat format;
		TextureDimensionProperties dimension;
	};
}
