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
import :TextureCreateOption;
import :TextureLayout;
import :TextureProperties;
import :TextureUsage;

export namespace PonyEngine::RenderDevice
{
	struct NoClearValue final
	{
	};
	using ClearValue = std::variant<NoClearValue, Math::ColorRGBA<float>, DepthStencil>;

	struct CastableFormats final
	{
		std::span<const TextureFormat> formats;
		bool srgb = false;
	};

	struct TextureParams final
	{
		TextureProperties properties;
		CastableFormats castableFormats;
		ClearValue optimizedClearValue;
		TextureLayout initialLayout = TextureLayout::Common;
		TextureCreateOption options = TextureCreateOption::None;
		TextureUsage usage = TextureUsage::None;
	};
}
