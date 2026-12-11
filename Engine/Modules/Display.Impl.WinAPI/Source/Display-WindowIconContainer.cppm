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
	/// @brief Window icon container.
	/// @tparam Size Container size.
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

		/// @brief Gets the current count.
		/// @return Count.
		[[nodiscard("Pure function")]]
		std::size_t Count() const noexcept;

		/// @brief Tries to find an icon index by its ID hash.
		/// @param iconHash Icon ID hash.
		/// @return Icon index or @p Count() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::uint32_t iconHash) const noexcept;

		/// @brief Gets an icon ID hash.
		/// @param index Icon index.
		/// @return Icon ID hash.
		[[nodiscard("Pure function")]]
		std::uint32_t IconHash(std::size_t index) const noexcept;
		/// @brief Gets an icon ID.
		/// @param index Icon index.
		/// @return Icon ID.
		[[nodiscard("Pure function")]]
		std::string_view IconID(std::size_t index) const noexcept;
		/// @brief Gets a window icon set.
		/// @param index Icon index.
		/// @return Window icon set.
		[[nodiscard("Pure function")]]
		const WindowIconSet& IconSet(std::size_t index) const noexcept;

		/// @brief Adds the icon.
		/// @param iconHash Icon ID hash.
		/// @param iconId Icon ID.
		/// @param iconSet Window icon set.
		void AddIcon(std::uint32_t iconHash, std::string_view iconId, const WindowIconSet& iconSet) noexcept;

		WindowIconContainer& operator =(const WindowIconContainer&) = delete;
		WindowIconContainer& operator =(WindowIconContainer&& other) noexcept = default;

	private:
		std::uint32_t count; ///< Icon count.
		std::array<std::uint32_t, Size> iconHashes; ///< Icon ID hashes.
		std::array<std::string_view, Size> iconIds; ///< Icon IDs.
		std::array<WindowIconSet, Size> icons; ///< Icon sets.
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
