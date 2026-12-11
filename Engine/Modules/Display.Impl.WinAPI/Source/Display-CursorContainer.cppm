/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

export module PonyEngine.Display.Impl.WinAPI:CursorContainer;

import std;

export namespace PonyEngine::Display
{
	/// @brief Cursor container.
	/// @tparam Size Max cursor count.
	template<std::size_t Size>
	class CursorContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		CursorContainer() noexcept;
		[[nodiscard("Pure constructor")]]
		CursorContainer(const CursorContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		CursorContainer(CursorContainer&& other) noexcept = default;

		~CursorContainer() noexcept = default;

		/// @brief Gets a cursor count.
		/// @return Cursor count.
		[[nodiscard("Pure function")]]
		std::size_t Count() const noexcept;

		/// @brief Gets an index of a cursor.
		/// @param cursorHash Cursor ID hash.
		/// @return Cursor index; @p Count() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::uint32_t cursorHash) const noexcept;

		/// @brief Gets a cursor ID hash.
		/// @param index Cursor index.
		/// @return Cursor ID hash.
		[[nodiscard("Pure function")]]
		std::uint32_t CursorHash(std::size_t index) const noexcept;
		/// @brief Gets a cursor ID.
		/// @param index Cursor index.
		/// @return Cursor ID.
		[[nodiscard("Pure function")]]
		std::string_view CursorID(std::size_t index) const noexcept;
		/// @brief Gets a cursor.
		/// @param index Cursor index.
		/// @return Cursor.
		[[nodiscard("Pure function")]]
		HCURSOR Cursor(std::size_t index) const noexcept;

		/// @brief Adds a cursor.
		/// @param cursorHash Cursor ID hash.
		/// @param cursorId Cursor ID.
		/// @param cursor Cursor.
		void AddCursor(std::uint32_t cursorHash, std::string_view cursorId, HCURSOR cursor) noexcept;

		CursorContainer& operator =(const CursorContainer&) = delete;
		CursorContainer& operator =(CursorContainer&& other) noexcept = default;

	private:
		std::uint32_t count; ///< Cursor count.
		std::array<std::uint32_t, Size> cursorHashes; ///< Cursor hashes.
		std::array<std::string_view, Size> cursorIds; ///< Cursor IDs.
		std::array<HCURSOR, Size> cursors; ///< Cursors.
	};
}

namespace PonyEngine::Display
{
	template<std::size_t Size>
	CursorContainer<Size>::CursorContainer() noexcept :
		count{0uz}
	{
	}

	template<std::size_t Size>
	std::size_t CursorContainer<Size>::Count() const noexcept
	{
		return count;
	}

	template<std::size_t Size>
	std::size_t CursorContainer<Size>::IndexOf(const std::uint32_t cursorHash) const noexcept
	{
		const auto hashSpan = std::span<const std::uint32_t>(cursorHashes.data(), count);
		return std::ranges::find(hashSpan, cursorHash) - hashSpan.cbegin();
	}

	template<std::size_t Size>
	std::uint32_t CursorContainer<Size>::CursorHash(const std::size_t index) const noexcept
	{
		return cursorHashes[index];
	}

	template<std::size_t Size>
	std::string_view CursorContainer<Size>::CursorID(const std::size_t index) const noexcept
	{
		return cursorIds[index];
	}

	template<std::size_t Size>
	HCURSOR CursorContainer<Size>::Cursor(const std::size_t index) const noexcept
	{
		return cursors[index];
	}

	template<std::size_t Size>
	void CursorContainer<Size>::AddCursor(const std::uint32_t cursorHash, const std::string_view cursorId, const HCURSOR cursor) noexcept
	{
		cursorHashes[count] = cursorHash;
		cursorIds[count] = cursorId;
		cursors[count] = cursor;
		++count;
	}
}
