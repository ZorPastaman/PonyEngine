/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureProperties;

import :TextureFormat;
import :TextureLayout;
import :TextureParams;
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

	struct TextureProperties final
	{
		TextureParams params;
		CastableFormats castableFormats;
		ClearValue clearValue;
		TextureLayout layout = TextureLayout::Common;
		TextureUsage usage = TextureUsage::None;
	};
}
