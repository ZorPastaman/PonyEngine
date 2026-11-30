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

export namespace PonyEngine::Display
{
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

		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		[[nodiscard("Pure function")]]
		std::size_t IndexOf(WindowHandleID handleId) const noexcept;
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(HWND handle) const noexcept;

		[[nodiscard("Pure function")]]
		WindowHandleID Handle(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		HWND NativeHandle(std::size_t index) const noexcept;
		[[nodiscard("Pure function")]]
		WindowState& State(std::size_t index) noexcept;
		[[nodiscard("Pure function")]]
		const WindowState& State(std::size_t index) const noexcept;

		void Add(WindowHandleID handleId, HWND nativeHandle, const WindowState& state);
		void Remove(std::size_t index) noexcept;
		void Clear() noexcept;

		WindowContainer& operator =(const WindowContainer& other) = delete;
		WindowContainer& operator =(WindowContainer&& other) noexcept = default;

	private:
		std::vector<WindowHandleID> handleIds;
		std::vector<HWND> nativeHandles;
		std::vector<WindowState> states;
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
		const std::size_t index = std::ranges::lower_bound(handleIds, handleId) - handleIds.cbegin();
		return index < handleIds.size() && handleIds[index] == handleId ? index : handleIds.size();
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

	void WindowContainer::Add(const WindowHandleID handleId, const HWND nativeHandle, const WindowState& state)
	{
		const std::size_t index = std::ranges::lower_bound(handleIds, handleId) - handleIds.cbegin();

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		handleIds.insert(handleIds.cbegin() + index, handleId);
		const auto handleIdsScopeGuard = Utility::ScopeGuard([&]() noexcept { handleIds.erase(handleIds.cbegin() + index); }, scopeGuardFlag);
		nativeHandles.insert(nativeHandles.cbegin() + index, nativeHandle);
		const auto nativeHandlesScopeGuard = Utility::ScopeGuard([&]() noexcept { nativeHandles.erase(nativeHandles.cbegin() + index); }, scopeGuardFlag);
		states.insert(states.cbegin() + index, state);

		scopeGuardFlag.Release();
	}

	void WindowContainer::Remove(const std::size_t index) noexcept
	{
		handleIds.erase(handleIds.cbegin() + index);
		nativeHandles.erase(nativeHandles.cbegin() + index);
		states.erase(states.cbegin() + index);
	}

	void WindowContainer::Clear() noexcept
	{
		handleIds.clear();
		nativeHandles.clear();
		states.clear();
	}
}
