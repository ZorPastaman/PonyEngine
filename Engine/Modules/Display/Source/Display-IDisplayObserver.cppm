/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Body.h"

export module PonyEngine.Display:IDisplayObserver;

import std;

import PonyEngine.Math;

import :DisplayHandle;
import :KeyInput;
import :ToggleKey;
import :WindowHandle;

export namespace PonyEngine::Display
{
	/// @brief Display observer.
	class IDisplayObserver
	{
		PONY_INTERFACE_BODY(IDisplayObserver)

		/// @brief Invoked when a new display is added.
		/// @param displayHandle Added display handle.
		virtual void OnDisplayAdded(DisplayHandle displayHandle) {}
		/// @brief Invoked when a display is removed.
		/// @param displayHandle Removed display handle.
		virtual void OnDisplayRemoved(DisplayHandle displayHandle) {}
		/// @brief Invoked when a display connection status is changed.
		/// @param displayHandle Display handle.
		/// @param isConnected Connection status.
		virtual void OnDisplayConnectionChanged(DisplayHandle displayHandle, bool isConnected) {}
		/// @brief Invoked when a display info is changed.
		/// @param displayHandle Display handle.
		virtual void OnDisplayInfoChanged(DisplayHandle displayHandle) {}

		/// @brief Invoked when a new window is created.
		/// @param windowHandle Created window handle.
		virtual void OnWindowCreated(WindowHandle windowHandle) {}
		/// @brief Invoked when a window is destroyed.
		/// @param windowHandle Destroyed window handle.
		virtual void OnWindowDestroyed(WindowHandle windowHandle) {}
		/// @brief Invoked when an active window changed.
		/// @param windowHandle Activated window handle or @p nullopt if a window is deactivated.
		virtual void OnActiveWindowChanged(std::optional<WindowHandle> windowHandle) {}
		/// @brief Invoked when a focused window changed.
		/// @param windowHandle Focused window handle or @p nullopt if a window lost focus.
		virtual void OnFocusedWindowChanged(std::optional<WindowHandle> windowHandle) {}
		/// @brief Invoked when a window size is changed.
		/// @param windowHandle Window handle.
		/// @param size New window size.
		/// @param minimized @a True if the window is minimized now; @a false otherwise.
		virtual void OnWindowResized(WindowHandle windowHandle, const Math::Vector2<std::uint32_t>& size, bool minimized) {}
		/// @brief Invoked when a window DPI is changed.
		/// @param windowHandle Window handle.
		/// @param dpi New window dpi.
		virtual void OnWindowDPIChanged(WindowHandle windowHandle, std::uint32_t dpi) {}

		virtual void OnKeyInput(WindowHandle windowHandle, KeyInput keyInput) {}
		virtual void OnCharacterInput(WindowHandle windowHandle, std::string_view character) {}
	};
}
