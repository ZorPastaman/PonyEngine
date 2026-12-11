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

export module PonyEngine.Display.Impl.WinAPI:WindowContainer;

import std;

import PonyEngine.Display;
import PonyEngine.Utility;

import :WindowState;
import :WindowStatus;

export namespace PonyEngine::Display
{
	/// @brief Window container.
	class WindowContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		WindowContainer() noexcept = default;
		[[nodiscard("Pure constructor")]]
		WindowContainer(const WindowContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		WindowContainer(WindowContainer&& other) noexcept = default;

		~WindowContainer() noexcept = default;

		/// @brief Gets the size.
		/// @return Size.
		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		/// @brief Tries to find an index of a window by its handle.
		/// @param handleId Window handle.
		/// @return Window index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(WindowHandleID handleId) const noexcept;
		/// @brief Tries to find an index of a window by its native handle.
		/// @param handle Native handle.
		/// @return Window index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(HWND handle) const noexcept;

		/// @brief Gets a window handle.
		/// @param index Window index.
		/// @return Window handle.
		[[nodiscard("Pure function")]]
		WindowHandleID Handle(std::size_t index) const noexcept;
		/// @brief Gets a window native handle.
		/// @param index Window index.
		/// @return Window native handle.
		[[nodiscard("Pure function")]]
		HWND NativeHandle(std::size_t index) const noexcept;
		/// @brief Gets a window state.
		/// @param index Window index.
		/// @return Window state.
		[[nodiscard("Pure function")]]
		WindowState& State(std::size_t index) noexcept;
		/// @brief Gets a window state.
		/// @param index Window index.
		/// @return Window state.
		[[nodiscard("Pure function")]]
		const WindowState& State(std::size_t index) const noexcept;
		/// @brief Gets a window status.
		/// @param index Window index.
		/// @return Window status.
		[[nodiscard("Pure function")]]
		WindowStatus& Status(std::size_t index) noexcept;
		/// @brief Gets a window status.
		/// @param index Window index.
		/// @return Window status.
		[[nodiscard("Pure function")]]
		const WindowStatus& Status(std::size_t index) const noexcept;

		/// @brief Adds a window.
		/// @param handleId Window handle.
		/// @param nativeHandle Window native handle.
		/// @param state Window state.
		void Add(WindowHandleID handleId, HWND nativeHandle, const WindowState& state);
		/// @brief Removes a window.
		/// @param index Window index.
		void Remove(std::size_t index) noexcept;
		/// @brief Clears the container.
		void Clear() noexcept;

		WindowContainer& operator =(const WindowContainer& other) = delete;
		WindowContainer& operator =(WindowContainer&& other) noexcept = default;

	private:
		std::vector<WindowHandleID> handleIds; ///< Window handles.
		std::vector<HWND> nativeHandles; ///< Window native handles.
		std::vector<WindowState> states; ///< Window states.
		std::vector<WindowStatus> statuses; ///< Window statuses.
	};
}

namespace PonyEngine::Display
{
	std::size_t WindowContainer::Size() const noexcept
	{
		return handleIds.size();
	}

	std::size_t WindowContainer::IndexOf(const WindowHandleID handleId) const noexcept
	{
		return std::ranges::find(handleIds, handleId) - handleIds.cbegin();
	}

	std::size_t WindowContainer::IndexOf(const HWND handle) const noexcept
	{
		return std::ranges::find(nativeHandles, handle) - nativeHandles.cbegin();
	}

	WindowHandleID WindowContainer::Handle(const std::size_t index) const noexcept
	{
		return handleIds[index];
	}

	HWND WindowContainer::NativeHandle(const std::size_t index) const noexcept
	{
		return nativeHandles[index];
	}

	WindowState& WindowContainer::State(const std::size_t index) noexcept
	{
		return states[index];
	}

	const WindowState& WindowContainer::State(const std::size_t index) const noexcept
	{
		return states[index];
	}

	WindowStatus& WindowContainer::Status(const std::size_t index) noexcept
	{
		return statuses[index];
	}

	const WindowStatus& WindowContainer::Status(const std::size_t index) const noexcept
	{
		return statuses[index];
	}

	void WindowContainer::Add(const WindowHandleID handleId, const HWND nativeHandle, const WindowState& state)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		handleIds.push_back(handleId);
		const auto handleIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { handleIds.pop_back(); }, scopeGuardFlag);
		nativeHandles.push_back(nativeHandle);
		const auto nativeHandlesScopeGuard = Utility::ScopeGuard([&]() noexcept { nativeHandles.pop_back(); }, scopeGuardFlag);
		states.push_back(state);
		const auto statesScopeGuard = Utility::ScopeGuard([&]() noexcept { states.pop_back(); }, scopeGuardFlag);
		statuses.push_back(WindowStatus{});

		scopeGuardFlag.Release();
	}

	void WindowContainer::Remove(const std::size_t index) noexcept
	{
		handleIds.erase(handleIds.cbegin() + index);
		nativeHandles.erase(nativeHandles.cbegin() + index);
		states.erase(states.cbegin() + index);
		statuses.erase(statuses.cbegin() + index);
	}

	void WindowContainer::Clear() noexcept
	{
		handleIds.clear();
		nativeHandles.clear();
		states.clear();
		statuses.clear();
	}
}
