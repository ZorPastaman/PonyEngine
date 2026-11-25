/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Display.Impl.WinAPI:DisplayContainer;

import std;

import PonyEngine.Display;
import PonyEngine.Utility;

import :DisplayID;
import :DisplayState;

export namespace PonyEngine::Display
{
	class DisplayContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		DisplayContainer() noexcept = default;
		[[nodiscard("Pure constructor")]]
		DisplayContainer(const DisplayContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		DisplayContainer(DisplayContainer&& other) noexcept = default;

		~DisplayContainer() noexcept = default;

		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		[[nodiscard("Pure function")]]
		std::size_t IndexOf(DisplayHandle handle) const noexcept;
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(const DisplayID& id) const noexcept;
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::string_view sourceName) const noexcept;

		[[nodiscard("Pure function")]]
		DisplayHandle Handle(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		const struct DisplayID& DisplayID(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		std::string& SourceName(std::size_t index) noexcept;
		[[nodiscard("Pure function")]]
		std::string_view SourceName(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		bool IsConnected(std::size_t index) const noexcept;
		void IsConnected(std::size_t index, bool isConnected) noexcept;
		[[nodiscard("Pure function")]]
		DisplaySourceState& SourceState(std::size_t index) noexcept;
		[[nodiscard("Pure function")]]
		const DisplaySourceState& SourceState(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		std::vector<DisplayTargetState>& TargetStates(std::size_t index) noexcept;
		[[nodiscard("Pure function")]]
		std::span<const DisplayTargetState> TargetStates(std::size_t index) const noexcept;

		std::size_t Add(DisplayHandle handle, const struct DisplayID& id, bool isConnected);
		void Remove(std::size_t index) noexcept;
		void Clear() noexcept;

		DisplayContainer& operator =(const DisplayContainer&) = delete;
		DisplayContainer& operator =(DisplayContainer&& other) noexcept = default;

	private:
		std::vector<DisplayHandleID> handleIds;
		std::vector<DisplayHandleVersion> handleVersions;
		std::vector<struct DisplayID> ids;
		std::vector<std::string> sourceNames;
		std::vector<bool> connections;
		std::vector<DisplaySourceState> sourceStates;
		std::vector<std::vector<DisplayTargetState>> targetStates;
	};
}

namespace PonyEngine::Display
{
	std::size_t DisplayContainer::Size() const noexcept
	{
		return handleIds.size();
	}

	std::size_t DisplayContainer::IndexOf(const DisplayHandle handle) const noexcept
	{
		const std::size_t index = std::ranges::lower_bound(handleIds, handle.id) - handleIds.cbegin();
		return index < handleIds.size() && handleIds[index] == handle.id && handleVersions[index] == handle.version ? index : handleIds.size();
	}

	std::size_t DisplayContainer::IndexOf(const struct DisplayID& id) const noexcept
	{
		return std::ranges::find(ids, id) - ids.cbegin();
	}

	std::size_t DisplayContainer::IndexOf(const std::string_view sourceName) const noexcept
	{
		return std::ranges::find(sourceNames, sourceName) - sourceNames.cbegin();
	}

	DisplayHandle DisplayContainer::Handle(const std::size_t index) const noexcept
	{
		return DisplayHandle{.id = handleIds[index], .version = handleVersions[index]};
	}

	std::string& DisplayContainer::SourceName(const std::size_t index) noexcept
	{
		return sourceNames[index];
	}

	std::string_view DisplayContainer::SourceName(const std::size_t index) const noexcept
	{
		return sourceNames[index];
	}

	bool DisplayContainer::IsConnected(const std::size_t index) const noexcept
	{
		return connections[index];
	}

	void DisplayContainer::IsConnected(const std::size_t index, const bool isConnected) noexcept
	{
		connections[index] = isConnected;
	}

	DisplaySourceState& DisplayContainer::SourceState(const std::size_t index) noexcept
	{
		return sourceStates[index];
	}

	const DisplaySourceState& DisplayContainer::SourceState(const std::size_t index) const noexcept
	{
		return sourceStates[index];
	}

	std::vector<DisplayTargetState>& DisplayContainer::TargetStates(const std::size_t index) noexcept
	{
		return targetStates[index];
	}

	std::span<const DisplayTargetState> DisplayContainer::TargetStates(const std::size_t index) const noexcept
	{
		return targetStates[index];
	}

	const struct DisplayID& DisplayContainer::DisplayID(const std::size_t index) const noexcept
	{
		return ids[index];
	}

	std::size_t DisplayContainer::Add(const DisplayHandle handle, const struct DisplayID& id, const bool isConnected)
	{
		const std::size_t index = std::ranges::lower_bound(handleIds, handle.id) - handleIds.cbegin();

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		handleIds.insert(handleIds.cbegin() + index, handle.id);
		const auto handlesIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { handleIds.erase(handleIds.cbegin() + index); }, scopeGuardFlag);
		handleVersions.insert(handleVersions.cbegin() + index, handle.version);
		const auto handleVersionsScopeGuard = Utility::ScopeGuard([&]() noexcept { handleVersions.erase(handleVersions.cbegin() + index); }, scopeGuardFlag);
		ids.insert(ids.cbegin() + index, id);
		const auto idsScopeGuard = Utility::ScopeGuard([&]() noexcept { ids.erase(ids.cbegin() + index); }, scopeGuardFlag);
		sourceNames.insert(sourceNames.cbegin() + index, std::string());
		const auto sourceNamesScopeGuard = Utility::ScopeGuard([&]() noexcept { sourceNames.erase(sourceNames.cbegin() + index); }, scopeGuardFlag);
		connections.insert(connections.cbegin() + index, isConnected);
		const auto connectionsScopeGuard = Utility::ScopeGuard([&]() noexcept { connections.erase(connections.cbegin() + index); }, scopeGuardFlag);
		sourceStates.insert(sourceStates.cbegin() + index, DisplaySourceState{});
		const auto sourceStatesScopeGuard = Utility::ScopeGuard([&]() noexcept { sourceStates.erase(sourceStates.cbegin() + index); }, scopeGuardFlag);
		targetStates.insert(targetStates.cbegin() + index, std::vector<DisplayTargetState>());

		scopeGuardFlag.Release();

		return index;
	}

	void DisplayContainer::Remove(const std::size_t index) noexcept
	{
		handleIds.erase(handleIds.cbegin() + index);
		handleVersions.erase(handleVersions.cbegin() + index);
		ids.erase(ids.cbegin() + index);
		sourceNames.erase(sourceNames.cbegin() + index);
		connections.erase(connections.cbegin() + index);
		sourceStates.erase(sourceStates.cbegin() + index);
		targetStates.erase(targetStates.cbegin() + index);
	}

	void DisplayContainer::Clear() noexcept
	{
		handleIds.clear();
		handleVersions.clear();
		ids.clear();
		sourceNames.clear();
		connections.clear();
		sourceStates.clear();
		targetStates.clear();
	}
}
