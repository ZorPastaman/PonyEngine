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
import :MouseButtonInput;
import :MouseWheelInput;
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

		/// @brief Invoked when a key input is received.
		/// @param windowHandle Window handle.
		/// @param keyInput Key input.
		virtual void OnKeyInput(WindowHandle windowHandle, KeyInput keyInput) {}
		/// @brief Invoked when a character input is received.
		/// @param windowHandle Window handle.
		/// @param character Character. It's always 1 UTF-8 symbol.
		virtual void OnCharacterInput(WindowHandle windowHandle, std::string_view character) {}
		/// @brief Invoked when a mouse button input is received.
		/// @param windowHandle Window handle.
		/// @param buttonInput Mouse button input.
		virtual void OnMouseButtonInput(WindowHandle windowHandle, MouseButtonInput buttonInput) {}
		/// @brief Invoked when a mouse wheel input is received.
		/// @param windowHandle Window handle.
		/// @param wheelInput Mouse wheel input
		virtual void OnMouseWheelInput(WindowHandle windowHandle, MouseWheelInput wheelInput) {}

		/// @brief Invoked when a cursor position is changed.
		/// @param position New cursor position. If it doesn't hover any application window, it's @p nullopt.
		virtual void OnCursorPositionChanged(const std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>>& position) {}
	};
}
