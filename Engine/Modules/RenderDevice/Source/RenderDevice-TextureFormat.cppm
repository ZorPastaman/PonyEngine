/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureFormat;

import std;

export namespace PonyEngine::RenderDevice
{
	struct TextureFormat final
	{
		std::uint64_t id = 0ull;

		[[nodiscard("Pure function")]]
		std::uint64_t& AsRawData() noexcept;
		[[nodiscard("Pure function")]]
		const std::uint64_t& AsRawData() const noexcept;

		[[nodiscard("Pure operator")]]
		constexpr auto operator <=>(const TextureFormat& other) const noexcept = default;
	};

	static_assert(sizeof(TextureFormat) == sizeof(std::uint64_t) && alignof(TextureFormat) == alignof(std::uint64_t), "TextureFormat is invalid");

	[[nodiscard("Pure function")]]
	std::uint64_t& AsRawData(TextureFormat& textureFormat) noexcept;
	[[nodiscard("Pure function")]]
	const std::uint64_t& AsRawData(const TextureFormat& textureFormat) noexcept;

	[[nodiscard("Pure function")]]
	std::span<std::uint64_t> AsRawData(std::span<TextureFormat> textureFormats) noexcept;
	[[nodiscard("Pure function")]]
	std::span<const std::uint64_t> AsRawData(std::span<const TextureFormat> textureFormats) noexcept;
}

namespace PonyEngine::RenderDevice
{
	std::uint64_t& TextureFormat::AsRawData() noexcept
	{
		return id;
	}

	const std::uint64_t& TextureFormat::AsRawData() const noexcept
	{
		return id;
	}

	std::uint64_t& AsRawData(TextureFormat& textureFormat) noexcept
	{
		return textureFormat.AsRawData();
	}

	const std::uint64_t& AsRawData(const TextureFormat& textureFormat) noexcept
	{
		return textureFormat.AsRawData();
	}

	std::span<std::uint64_t> AsRawData(const std::span<TextureFormat> textureFormats) noexcept
	{
		return std::span(reinterpret_cast<std::uint64_t*>(textureFormats.data()), textureFormats.size());
	}

	std::span<const std::uint64_t> AsRawData(const std::span<const TextureFormat> textureFormats) noexcept
	{
		return std::span(reinterpret_cast<const std::uint64_t*>(textureFormats.data()), textureFormats.size());
	}
}

template<>
struct std::hash<PonyEngine::RenderDevice::TextureFormat> final
{
	[[nodiscard("Pure operator")]]
	std::size_t operator ()(const PonyEngine::RenderDevice::TextureFormat textureFormat) const noexcept
	{
		return std::hash<std::uint64_t>()(textureFormat.id);
	}
};
