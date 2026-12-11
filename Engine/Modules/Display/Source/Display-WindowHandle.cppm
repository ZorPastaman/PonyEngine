/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display:WindowHandle;

import std;

export namespace PonyEngine::Display
{
	using WindowHandleID = std::uint32_t;
	using WindowHandleVersion = std::uint32_t;

	/// @brief Window handle.
	struct alignas(std::uint64_t) WindowHandle final
	{
		WindowHandleID id = std::numeric_limits<WindowHandleID>::max(); ///< ID.
		WindowHandleVersion version = std::numeric_limits<WindowHandleVersion>::min(); ///< Version.

		/// @brief Returns the window handle as std::uint64_t.
		/// @return Raw data.
		[[nodiscard("Pure function")]]
		std::uint64_t& AsRawData() noexcept;
		/// @brief Returns the window handle as std::uint64_t.
		/// @return Raw data.
		[[nodiscard("Pure function")]]
		const std::uint64_t& AsRawData() const noexcept;

		[[nodiscard("Pure operator")]]
		constexpr auto operator <=>(const WindowHandle& other) const noexcept = default;
	};

	static_assert(sizeof(WindowHandle) == sizeof(std::uint64_t) && alignof(WindowHandle) == alignof(std::uint64_t), "WindowHandle is invalid");

	/// @brief Returns the window handle as std::uint64_t.
	/// @param windowHandle Window handle.
	/// @return Raw data.
	[[nodiscard("Pure function")]]
	std::uint64_t& AsRawData(WindowHandle& windowHandle) noexcept;
	/// @brief Returns the window handle as std::uint64_t.
	/// @param windowHandle Window handle.
	/// @return Raw data.
	[[nodiscard("Pure function")]]
	const std::uint64_t& AsRawData(const WindowHandle& windowHandle) noexcept;

	/// @brief Returns the span of window handles as a span of std::uint64_t.
	/// @param windowHandles Window handles.
	/// @return Raw data.
	[[nodiscard("Pure function")]]
	std::span<std::uint64_t> AsRawData(std::span<WindowHandle> windowHandles) noexcept;
	/// @brief Returns the span of window handles as a span of std::uint64_t.
	/// @param windowHandles Window handles.
	/// @return Raw data.
	[[nodiscard("Pure function")]]
	std::span<const std::uint64_t> AsRawData(std::span<const WindowHandle> windowHandles) noexcept;
}

namespace PonyEngine::Display
{
	std::uint64_t& WindowHandle::AsRawData() noexcept
	{
		return Display::AsRawData(*this);
	}

	const std::uint64_t& WindowHandle::AsRawData() const noexcept
	{
		return Display::AsRawData(*this);
	}

	std::uint64_t& AsRawData(WindowHandle& windowHandle) noexcept
	{
		return reinterpret_cast<std::uint64_t&>(windowHandle);
	}

	const std::uint64_t& AsRawData(const WindowHandle& windowHandle) noexcept
	{
		return reinterpret_cast<const std::uint64_t&>(windowHandle);
	}

	std::span<std::uint64_t> AsRawData(const std::span<WindowHandle> windowHandles) noexcept
	{
		return std::span(reinterpret_cast<std::uint64_t*>(windowHandles.data()), windowHandles.size());
	}

	std::span<const std::uint64_t> AsRawData(const std::span<const WindowHandle> windowHandles) noexcept
	{
		return std::span(reinterpret_cast<const std::uint64_t*>(windowHandles.data()), windowHandles.size());
	}
}

template<>
struct std::hash<PonyEngine::Display::WindowHandle> final
{
	[[nodiscard("Pure function")]]
	size_t operator ()(const PonyEngine::Display::WindowHandle& handle) const noexcept
	{
		return std::hash<std::uint64_t>()(handle.AsRawData());
	}
};
