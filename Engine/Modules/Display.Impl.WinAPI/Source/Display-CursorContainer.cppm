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

import PonyEngine.Utility;

export namespace PonyEngine::Display
{
	class CursorContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		CursorContainer() noexcept = default;
		[[nodiscard("Pure constructor")]]
		CursorContainer(const CursorContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		CursorContainer(CursorContainer&& other) noexcept = default;

		~CursorContainer() noexcept = default;

		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::uint32_t cursorHash) const noexcept;

		[[nodiscard("Pure function")]]
		std::uint32_t CursorHash(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		std::string_view CursorID(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		HCURSOR Cursor(std::size_t index) const noexcept;

		void Reserve(std::size_t count);

		void AddCursor(std::uint32_t cursorHash, std::string_view cursorId, HCURSOR cursor);
		void Remove(std::size_t index) noexcept;
		void Clear() noexcept;

		CursorContainer& operator =(const CursorContainer&) = delete;
		CursorContainer& operator =(CursorContainer&& other) noexcept = default;

	private:
		std::vector<std::uint32_t> cursorHashes;
		std::vector<std::string_view> cursorIds;
		std::vector<HCURSOR> cursors;
	};
}

namespace PonyEngine::Display
{
	std::size_t CursorContainer::Size() const noexcept
	{
		return cursorHashes.size();
	}

	std::size_t CursorContainer::IndexOf(const std::uint32_t cursorHash) const noexcept
	{
		return std::ranges::find(cursorHashes, cursorHash) - cursorHashes.cbegin();
	}

	std::uint32_t CursorContainer::CursorHash(const std::size_t index) const noexcept
	{
		return cursorHashes[index];
	}

	std::string_view CursorContainer::CursorID(const std::size_t index) const noexcept
	{
		return cursorIds[index];
	}

	HCURSOR CursorContainer::Cursor(const std::size_t index) const noexcept
	{
		return cursors[index];
	}

	void CursorContainer::Reserve(const std::size_t count)
	{
		cursorHashes.reserve(count);
		cursorIds.reserve(count);
		cursors.reserve(count);
	}

	void CursorContainer::AddCursor(const std::uint32_t cursorHash, const std::string_view cursorId, const HCURSOR cursor)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		cursorHashes.push_back(cursorHash);
		const auto cursorHashesScopeGuard = Utility::ScopeGuard([&]() noexcept { cursorHashes.pop_back(); }, scopeGuardFlag);
		cursorIds.push_back(cursorId);
		const auto cursorIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { cursorIds.pop_back(); }, scopeGuardFlag);
		cursors.push_back(cursor);

		scopeGuardFlag.Release();
	}

	void CursorContainer::Remove(const std::size_t index) noexcept
	{
		cursorHashes.erase(cursorHashes.cbegin() + index);
		cursorIds.erase(cursorIds.cbegin() + index);
		cursors.erase(cursors.cbegin() + index);
	}

	void CursorContainer::Clear() noexcept
	{
		cursorHashes.clear();
		cursorIds.clear();
		cursors.clear();
	}
}
