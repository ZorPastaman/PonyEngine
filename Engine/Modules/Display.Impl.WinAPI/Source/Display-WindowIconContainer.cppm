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

import PonyEngine.Utility;

import :WindowIconSet;

export namespace PonyEngine::Display
{
	class WindowIconContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		WindowIconContainer() noexcept = default;
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(const WindowIconContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(WindowIconContainer&& other) noexcept = default;

		~WindowIconContainer() noexcept = default;

		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::uint32_t iconHash) const noexcept;

		[[nodiscard("Pure function")]]
		std::uint32_t IconHash(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		std::string_view IconID(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		const WindowIconSet& IconSet(std::size_t index) const noexcept;

		void Reserve(std::size_t count);

		void AddIcon(std::uint32_t iconHash, std::string_view iconId, const WindowIconSet& iconSet);
		void Remove(std::size_t index) noexcept;
		void Clear() noexcept;

		WindowIconContainer& operator =(const WindowIconContainer&) = delete;
		WindowIconContainer& operator =(WindowIconContainer&& other) noexcept = default;

	private:
		std::vector<std::uint32_t> iconHashes;
		std::vector<std::string_view> iconIds;
		std::vector<WindowIconSet> icons;
	};
}

namespace PonyEngine::Display
{
	std::size_t WindowIconContainer::Size() const noexcept
	{
		return iconHashes.size();
	}

	std::size_t WindowIconContainer::IndexOf(const std::uint32_t iconHash) const noexcept
	{
		return std::ranges::find(iconHashes, iconHash) - iconHashes.cbegin(); 
	}

	std::uint32_t WindowIconContainer::IconHash(const std::size_t index) const noexcept
	{
		return iconHashes[index];
	}

	std::string_view WindowIconContainer::IconID(const std::size_t index) const noexcept
	{
		return iconIds[index];
	}

	const WindowIconSet& WindowIconContainer::IconSet(const std::size_t index) const noexcept
	{
		return icons[index];
	}

	void WindowIconContainer::Reserve(const std::size_t count)
	{
		iconHashes.reserve(count);
		iconIds.reserve(count);
		icons.reserve(count);
	}

	void WindowIconContainer::AddIcon(const std::uint32_t iconHash, const std::string_view iconId, const WindowIconSet& iconSet)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		iconHashes.push_back(iconHash);
		const auto iconHashesScopeGuard = Utility::ScopeGuard([&]() noexcept { iconHashes.pop_back(); }, scopeGuardFlag);
		iconIds.push_back(iconId);
		const auto iconIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { iconIds.pop_back(); }, scopeGuardFlag);
		icons.push_back(iconSet);

		scopeGuardFlag.Release();
	}

	void WindowIconContainer::Remove(const std::size_t index) noexcept
	{
		iconHashes.erase(iconHashes.cbegin() + index);
		iconIds.erase(iconIds.cbegin() + index);
		icons.erase(icons.cbegin() + index);
	}

	void WindowIconContainer::Clear() noexcept
	{
		iconHashes.clear();
		iconIds.clear();
		icons.clear();
	}
}
