/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"

export module PonyEngine.RenderDevice.DXGI:FormatMap;

import std;

import PonyEngine.RenderDevice.Ext;

import :Format;

export namespace PonyEngine::RenderDevice::DXGI
{
	class FormatMap final
	{
	public:
		[[nodiscard("Pure constuctor")]]
		explicit FormatMap(IRenderDeviceHub& hub);
		[[nodiscard("Pure constuctor")]]
		FormatMap(const FormatMap& other) noexcept = default;
		[[nodiscard("Pure constuctor")]]
		FormatMap(FormatMap&& other) noexcept = default;

		~FormatMap() noexcept = default;

		[[nodiscard("Pure function")]]
		std::size_t FormatIndex(TextureFormat textureFormat) const noexcept;

		[[nodiscard("Pure function")]]
		DXGI_FORMAT ToNativeFormat(TextureFormat textureFormat) const noexcept;
		[[nodiscard("Pure function")]]
		DXGI_FORMAT ToNativeFormatSafe(TextureFormat textureFormat) const noexcept;
		[[nodiscard("Pure function")]]
		TextureFormat ToEngineFormat(DXGI_FORMAT format) const noexcept;

		FormatMap& operator =(const FormatMap& other) noexcept = default;
		FormatMap& operator =(FormatMap&& other) noexcept = default;

	private:
		std::array<TextureFormat, NativeFormats.size()> engineFormats;
	};
}

namespace PonyEngine::RenderDevice::DXGI
{
	FormatMap::FormatMap(IRenderDeviceHub& hub)
	{
		for (std::size_t i = 0uz; i < NativeFormats.size(); ++i)
		{
			engineFormats[i] = hub.MakeTextureFormat(FormatInfos[i].engineFormat);
		}
	}

	std::size_t FormatMap::FormatIndex(const TextureFormat textureFormat) const noexcept
	{
		const auto engineFormatRawData = AsRawData(engineFormats);
		return std::ranges::find(engineFormatRawData, AsRawData(textureFormat)) - engineFormatRawData.cbegin();
	}

	DXGI_FORMAT FormatMap::ToNativeFormat(const TextureFormat textureFormat) const noexcept
	{
		return NativeFormats[FormatIndex(textureFormat)];
	}

	DXGI_FORMAT FormatMap::ToNativeFormatSafe(const TextureFormat textureFormat) const noexcept
	{
		const std::size_t index = FormatIndex(textureFormat);
		return index < NativeFormats.size() ? NativeFormats[index] : DXGI_FORMAT_UNKNOWN;
	}

	TextureFormat FormatMap::ToEngineFormat(const DXGI_FORMAT format) const noexcept
	{
		return engineFormats[NativeFormatIndex(format)];
	}
}
