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
	/// @brief Display container.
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

		/// @brief Gets the container size.
		/// @return Container size.
		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		/// @brief Tries to get an index of the @p handle.
		/// @param handle Display handle.
		/// @return Index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(DisplayHandleID handle) const noexcept;
		/// @brief Tries to get an index of the @p id.
		/// @param id Display ID.
		/// @return Index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(const DisplayID& id) const noexcept;
		/// @brief Tries to find an index of the @p sourceName.
		/// @param sourceName Display source name.
		/// @return Index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(std::string_view sourceName) const noexcept;

		/// @brief Gets a display handle.
		/// @param index Display index.
		/// @return Display handle.
		[[nodiscard("Pure function")]]
		DisplayHandleID Handle(std::size_t index) const noexcept;
		/// @brief Gets a display ID.
		/// @param index Display index.
		/// @return Display ID.
		[[nodiscard("Pure function")]]
		const struct DisplayID& DisplayID(std::size_t index) const noexcept;
		/// @brief Gets a display source name.
		/// @param index Display index.
		/// @return Display source name.
		[[nodiscard("Pure function")]]
		std::string& SourceName(std::size_t index) noexcept;
		/// @brief Gets a display source name.
		/// @param index Display index.
		/// @return Display source name.
		[[nodiscard("Pure function")]]
		std::string_view SourceName(std::size_t index) const noexcept;
		/// @brief Checks if a display is connected.
		/// @param index Display index.
		/// @return @a True if it's connected; @a false otherwise.
		[[nodiscard("Pure function")]]
		bool IsConnected(std::size_t index) const noexcept;
		/// @brief Sets display connection state.
		/// @param index Display index.
		/// @param isConnected Is it connected?
		void IsConnected(std::size_t index, bool isConnected) noexcept;
		/// @brief Gets a display source state.
		/// @param index Display index.
		/// @return Display source state.
		[[nodiscard("Pure function")]]
		DisplaySourceState& SourceState(std::size_t index) noexcept;
		/// @brief Gets a display source state.
		/// @param index Display index.
		/// @return Display source state.
		[[nodiscard("Pure function")]]
		const DisplaySourceState& SourceState(std::size_t index) const noexcept;
		/// @brief Gets display target states.
		/// @param index Display index.
		/// @return Display target states.
		[[nodiscard("Pure function")]]
		std::vector<DisplayTargetState>& TargetStates(std::size_t index) noexcept;
		/// @brief Gets display target states.
		/// @param index Display index.
		/// @return Display target states.
		[[nodiscard("Pure function")]]
		std::span<const DisplayTargetState> TargetStates(std::size_t index) const noexcept;

		/// @brief Adds a display.
		/// @param handle Display handle.
		/// @param id Display ID.
		/// @param isConnected Is the display connected?
		/// @return Display index.
		std::size_t Add(DisplayHandleID handle, const struct DisplayID& id, bool isConnected);
		/// @brief Removes a display at the @p index.
		/// @param index Display index.
		void Remove(std::size_t index) noexcept;
		/// @brief Clears the container.
		void Clear() noexcept;

		DisplayContainer& operator =(const DisplayContainer&) = delete;
		DisplayContainer& operator =(DisplayContainer&& other) noexcept = default;

	private:
		std::vector<DisplayHandleID> handleIds; ///< Display handle IDs.
		std::vector<struct DisplayID> ids; ///< Display IDs.
		std::vector<std::string> sourceNames; ///< Display source names.
		std::vector<bool> connections; ///< Display connection statuses.
		std::vector<DisplaySourceState> sourceStates; ///< Display source states.
		std::vector<std::vector<DisplayTargetState>> targetStates; ///< Display target states.
	};
}

namespace PonyEngine::Display
{
	std::size_t DisplayContainer::Size() const noexcept
	{
		return handleIds.size();
	}

	std::size_t DisplayContainer::IndexOf(const DisplayHandleID handle) const noexcept
	{
		const std::size_t index = std::ranges::lower_bound(handleIds, handle) - handleIds.cbegin();
		return index < handleIds.size() && handleIds[index] == handle ? index : handleIds.size();
	}

	std::size_t DisplayContainer::IndexOf(const struct DisplayID& id) const noexcept
	{
		return std::ranges::find(ids, id) - ids.cbegin();
	}

	std::size_t DisplayContainer::IndexOf(const std::string_view sourceName) const noexcept
	{
		return std::ranges::find(sourceNames, sourceName) - sourceNames.cbegin();
	}

	DisplayHandleID DisplayContainer::Handle(const std::size_t index) const noexcept
	{
		return handleIds[index];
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

	std::size_t DisplayContainer::Add(const DisplayHandleID handle, const struct DisplayID& id, const bool isConnected)
	{
		const std::size_t index = std::ranges::lower_bound(handleIds, handle) - handleIds.cbegin();

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		handleIds.insert(handleIds.cbegin() + index, handle);
		const auto handlesIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { handleIds.erase(handleIds.cbegin() + index); }, scopeGuardFlag);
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
		ids.erase(ids.cbegin() + index);
		sourceNames.erase(sourceNames.cbegin() + index);
		connections.erase(connections.cbegin() + index);
		sourceStates.erase(sourceStates.cbegin() + index);
		targetStates.erase(targetStates.cbegin() + index);
	}

	void DisplayContainer::Clear() noexcept
	{
		handleIds.clear();
		ids.clear();
		sourceNames.clear();
		connections.clear();
		sourceStates.clear();
		targetStates.clear();
	}
}
