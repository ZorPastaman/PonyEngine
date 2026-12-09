/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display.Impl.WinAPI:WindowIconContainer;

import std;

import :WindowIconSet;

export namespace PonyEngine::Display
{
	template<std::size_t Size>
	class WindowIconContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		WindowIconContainer() noexcept;
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(const WindowIconContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(WindowIconContainer&& other) noexcept = default;

		~WindowIconContainer() noexcept = default;

		[[nodiscard("Pure function")]]
		std::size_t Count() const noexcept;

		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::uint32_t iconHash) const noexcept;

		[[nodiscard("Pure function")]]
		std::uint32_t IconHash(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		std::string_view IconID(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		const WindowIconSet& IconSet(std::size_t index) const noexcept;

		void AddIcon(std::uint32_t iconHash, std::string_view iconId, const WindowIconSet& iconSet) noexcept;

		WindowIconContainer& operator =(const WindowIconContainer&) = delete;
		WindowIconContainer& operator =(WindowIconContainer&& other) noexcept = default;

	private:
		std::array<std::uint32_t, Size> iconHashes;
		std::array<std::string_view, Size> iconIds;
		std::array<WindowIconSet, Size> icons;
		std::size_t count;
	};
}

namespace PonyEngine::Display
{
	template<std::size_t Size>
	WindowIconContainer<Size>::WindowIconContainer() noexcept :
		count{0uz}
	{
	}

	template<std::size_t Size>
	std::size_t WindowIconContainer<Size>::Count() const noexcept
	{
		return count;
	}

	template<std::size_t Size>
	std::size_t WindowIconContainer<Size>::IndexOf(const std::uint32_t iconHash) const noexcept
	{
		const auto hashSpan = std::span<const std::uint32_t>(iconHashes.data(), count);
		return std::ranges::find(hashSpan, iconHash) - hashSpan.cbegin();
	}

	template<std::size_t Size>
	std::uint32_t WindowIconContainer<Size>::IconHash(const std::size_t index) const noexcept
	{
		return iconHashes[index];
	}

	template<std::size_t Size>
	std::string_view WindowIconContainer<Size>::IconID(const std::size_t index) const noexcept
	{
		return iconIds[index];
	}

	template<std::size_t Size>
	const WindowIconSet& WindowIconContainer<Size>::IconSet(const std::size_t index) const noexcept
	{
		return icons[index];
	}

	template<std::size_t Size>
	void WindowIconContainer<Size>::AddIcon(const std::uint32_t iconHash, const std::string_view iconId, const WindowIconSet& iconSet) noexcept
	{
		iconHashes[count] = iconHash;
		iconIds[count] = iconId;
		icons[count] = iconSet;
		++count;
	}
}
