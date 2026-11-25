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

export module PonyEngine.Display:IWindow;

import std;

import PonyEngine.Math;

import :DisplayHandle;
import :WindowHandle;
import :WindowMode;

export namespace PonyEngine::Display
{
	/// @brief Window observer.
	class IWindowObserver;

	class IWindow
	{
		PONY_INTERFACE_BODY(IWindow)

		/// @brief Gets a native handle.
		/// @return Native handle.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual WindowHandle Handle() const noexcept = 0;

		/// @brief Gets a current window mode type.
		/// @return Window mode type.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::type_index ModeType() const noexcept = 0;
		/// @brief Checks if a current window mode is fullscreen.
		/// @return @a True if it's fullscreen; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		bool InInFullscreenMode() const noexcept;
		/// @brief Checks if a current window mode is windowed.
		/// @return @a True if it's windowed; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		bool IsInWindowedMode() const noexcept;
		/// @brief Switches the window mode.
		/// @param mode New window mode. Must contain supported features only.
		/// @note The function throws if @p CommonWindowFeature::ModeSwitchable isn't supported.
		/// @note The function throws if the window is in fullscreen mode but FullscreenWindowFeature::Changeable isn't supported.
		/// @note The function must be called on a main thread.
		virtual void SwitchMode(const WindowMode& mode);

		/// @brief Checks if the window is alive.
		/// @return @a True if it's alive; @a false otherwise.
		/// @remark A window may be destroyed by a user on some platforms.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsAlive() const noexcept;
		/// @brief Checks if quit on destroy is enabled on the window.
		/// @return @a True if it's enabled; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool QuitOnDestroy() const;
		/// @brief Enables or disables quit on destroy.
		/// @param quit If it's true, the feature is enabled; it's disabled otherwise.
		/// @remark If the platform doesn't support this feature.
		/// @note The function throws if @p CommonWindowFeature::QuitOnDestroy isn't supported.
		/// @note The function must be called on a main thread.
		virtual void QuitOnDestroy(bool quit);

		/// @brief Gets displays that the window intersects.
		/// @param displayHandles Display handles. May be empty.
		/// @return How many displays actually the window intersects. It may be greater than the size of the @p displayHandles.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t Displays(std::span<DisplayHandle> displayHandles = std::span<DisplayHandle>()) const = 0;
		/// @brief Gets a main window display.
		/// @return Main window display. It may be invalid if the window is out of any display.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplayHandle MainDisplay() const = 0;
		/// @brief Gets a window DPI.
		/// @return Window DPI.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::uint32_t DPI() const = 0;

		/// @brief Checks if the window is shown.
		/// @return @a True if it's shown; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsShown() const;
		/// @brief Checks if the window is hidden.
		/// @return @a True if it's hidden; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		bool IsHidden() const;
		/// @brief Sets the window show state.
		/// @param show Show state.
		/// @note The function throws if @p CommonWindowFeature::Hidable isn't supported.
		/// @note The function must be called on a main thread.
		virtual void Show(bool show = true);
		/// @brief Hides the window.
		/// @note The function throws if @p CommonWindowFeature::Hidable isn't supported.
		/// @note The function must be called on a main thread.
		void Hide();
		/// @brief Checks if the window is minimized.
		/// @return @a True if it's minimized; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsMinimized() const;

		/// @brief Gets a window size.
		/// @return Window size in pixels.
		/// @remark It reports a client area only.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual Math::Vector2<std::uint32_t> Size() const = 0;
		/// @brief Sets a window size.
		/// @param size Window size.
		/// @remark It applies to a client area only.
		/// @note The function throws if a current mode isn't windowed.
		/// @note The function throws if @p WindowedWindowFeature::Resizable isn't supported.
		/// @note The function must be called on a main thread.
		virtual void Size(const Math::Vector2<std::uint32_t>& size);
		/// @brief Gets window size limits.
		/// @return Window size limits.
		/// @remark The limits are applied to a client area.
		/// @note The function throws if a current mode isn't windowed.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> SizeLimits() const;
		/// @brief Sets window size limits.
		/// @param min Minimal size.
		/// @param max Maximal size.
		/// @remark The limits are applied to a client area.
		/// @note The function throws is any component of the @p min is greater than corresponding component of the @p max.
		/// @note The function throws if a current mode isn't windowed.
		/// @note The function throws if @p WindowedWindowFeature::ResizeLimits isn't supported.
		/// @note The function must be called on a main thread.
		virtual void SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max);
		/// @brief Checks if the window is resizable.
		/// @return @a True if it's resizable; @a false otherwise.
		/// @note The function throws if a current mode isn't windowed.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsResizable() const;
		/// @brief Allows of forbids a platform to resize the window.
		/// @param isResizable Allows if it's @a true; forbids if it's @a false.
		/// @note The function throws if a current mode isn't windowed.
		/// @note The function throws if @p WindowedWindowFeature::ResizeForbiddable isn't supported.
		/// @note The function must be called on a main thread.
		virtual void IsResizable(bool isResizable);

		/// @brief Gets the window title.
		/// @return Window title.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::string_view Title() const;
		/// @brief Sets the window title.
		/// @param title Title.
		/// @note The function throws if @p CommonWindowFeature::Title isn't supported.
		/// @note The function must be called on a main thread.
		virtual void Title(std::string_view title);

		/// @brief Ads the window observer.
		/// @param observer Observer.
		virtual void AddObserver(IWindowObserver& observer) = 0;
		/// @brief Removes the window observer.
		/// @param observer Window observer.
		virtual void RemoveObserver(IWindowObserver& observer) = 0;
	};

	/// @brief Window observer.
	class IWindowObserver
	{
		PONY_INTERFACE_BODY(IWindowObserver)

		/// @brief Invoked when the window is destroyed.
		/// @param window Destroyed window.
		/// @note It's always invoked on a main thread.
		virtual void OnDestroyed(IWindow& window) {}

		/// @brief Invoked when the window size is changed.
		/// @param window Resized window.
		/// @param size New size.
		/// @param minimized Is the window is minimized now?
		/// @note It's always invoked on a main thread.
		virtual void OnSizeChanged(IWindow& window, const Math::Vector2<std::uint32_t>& size, bool minimized) {}
	};
}

namespace PonyEngine::Display
{
	bool IWindow::InInFullscreenMode() const noexcept
	{
		return ModeType() == typeid(FullscreenWindowMode);
	}

	bool IWindow::IsInWindowedMode() const noexcept
	{
		return ModeType() == typeid(WindowedWindowMode);
	}

	void IWindow::SwitchMode(const WindowMode& mode)
	{
		throw std::logic_error("Not implemented");
	}

	bool IWindow::IsAlive() const noexcept
	{
		return true;
	}

	bool IWindow::QuitOnDestroy() const
	{
		return false;
	}

	void IWindow::QuitOnDestroy(const bool quit)
	{
		throw std::logic_error("Not implemented");
	}

	bool IWindow::IsShown() const
	{
		return true;
	}

	bool IWindow::IsHidden() const
	{
		return !IsShown();
	}

	void IWindow::Show(const bool show)
	{
		throw std::logic_error("Not implemented");
	}

	void IWindow::Hide()
	{
		Show(false);
	}

	bool IWindow::IsMinimized() const
	{
		return false;
	}

	void IWindow::Size(const Math::Vector2<std::uint32_t>& size)
	{
		throw std::logic_error("Not implemented");
	}

	std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> IWindow::SizeLimits() const
	{
		throw std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>>(std::nullopt, std::nullopt);
	}

	void IWindow::SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max)
	{
		throw std::logic_error("Not implemented");
	}

	bool IWindow::IsResizable() const
	{
		throw false;
	}

	void IWindow::IsResizable(const bool isResizable)
	{
		throw std::logic_error("Not implemented");
	}

	std::string_view IWindow::Title() const
	{
		throw std::string_view();
	}

	void IWindow::Title(const std::string_view title)
	{
		throw std::logic_error("Not implemented");
	}
}
