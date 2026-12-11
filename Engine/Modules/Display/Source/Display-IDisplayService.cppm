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

export module PonyEngine.Display:IDisplayService;

import std;

import PonyEngine.Math;

import :CursorSupport;
import :DisplayHandle;
import :DisplayInfo;
import :IDisplayObserver;
import :KeyCode;
import :KeyModifier;
import :MouseButton;
import :ToggleKey;
import :SurfaceHandle;
import :WindowHandle;
import :WindowParams;
import :WindowSupport;

export namespace PonyEngine::Display
{
	/// @brief Display service.
	class IDisplayService
	{
		PONY_INTERFACE_BODY(IDisplayService)

		/// @brief Gets a display count.
		/// @return Display count.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t DisplayCount() const noexcept = 0;
		/// @brief Gets a display handle.
		/// @param index Display index. Must be less than @p DisplayCount().
		/// @return Display handle.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplayHandle Display(std::size_t index) const noexcept = 0;
		/// @brief Checks if the display handle is valid.
		/// @param displayHandle Display handle.
		/// @return @a True if it's valid; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsValid(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Checks if a display is connected.
		/// @param displayHandle Display handle. Must be valid.
		/// @return @a True if it's connected; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsConnected(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Gets a display source info.
		/// @param displayHandle Display handle. Must be valid.
		/// @return Display source info.
		/// @remark If the display isn't connected, the returned value is a last known info that may be not actual.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplaySourceInfo DisplaySourceInfo(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Gets a display target count.
		/// @param displayHandle Display handle. Must be valid.
		/// @return Display target count.
		/// @remark If the display isn't connected, the returned value is a last known info that may be not actual.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t DisplayTargetCount(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Gets a display target info.
		/// @param displayHandle Display handle. Must be valid.
		/// @param targetIndex Target index. Must be less than @p DisplayTargetCount().
		/// @return Display target info.
		/// @remark If the display isn't connected, the returned value is a last known info that may be not actual.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplayTargetInfo DisplayTargetInfo(DisplayHandle displayHandle, std::size_t targetIndex) const noexcept = 0;

		/// @brief Gets a window support.
		/// @return Window support.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual WindowSupport WindowSupport() const noexcept = 0;
		/// @brief Gets a window count.
		/// @return Window count.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t WindowCount() const noexcept = 0;
		/// @brief Gets a window handle.
		/// @param index Window index. Must be less than @p WindowCount().
		/// @return Window handle.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual WindowHandle Window(std::size_t index) const noexcept = 0;
		/// @brief Checks if the window handle is valid.
		/// @param windowHandle Window handle to check.
		/// @return @a True if it's valid; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsValid(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Gets an active window.
		/// @return Active window or @p nullopt if not found.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<WindowHandle> GetActiveWindow() const noexcept = 0;
		/// @brief Gets a focused window.
		/// @return Focused window or @p nullopt if not found.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<WindowHandle> GetFocusedWindow() const noexcept = 0;
		/// @brief Creates a window.
		/// @param params Window parameters. Must contain supported features only.
		/// @return Window handle.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual WindowHandle CreateWindow(const WindowParams& params) = 0;
		/// @brief Destroys a window.
		/// @param windowHandle Window handle. Must be valid.
		/// @note The function must be called on a main thread.
		virtual void DestroyWindow(WindowHandle windowHandle) = 0;
		/// @brief Gets a surface handle of the window.
		/// @param windowHandle Window handle. Must be valid.
		/// @return Surface handle.
		/// @note The function must be called on a main thread.
		/// @note The returned handle must be used only for readonly operations or as a reference for a render target.
		///       Any other operation may provoke an undefined behavior.
		[[nodiscard("Pure function")]]
		virtual SurfaceHandle WindowSurface(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Gets a window size.
		/// @param windowHandle Window handle. Must be valid.
		/// @return Window size in pixels.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual Math::Vector2<std::uint32_t> WindowSize(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Checks if the window is minimized.
		/// @param windowHandle Window handle. Must be valid.
		/// @return @a True if it's minimized; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsWindowMinimized(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Gets displays that the window intersects.
		/// @param windowHandle Window handle. Must be valid.
		/// @param displays Display handle. May be empty.
		/// @return How many displays the window actually intersects.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t GetWindowDisplays(WindowHandle windowHandle, std::span<DisplayHandle> displays = std::span<DisplayHandle>()) const noexcept = 0;
		/// @brief Gets a main window display.
		/// @param windowHandle Window handle. Must be valid.
		/// @return Main window display or @p nullopt if no main display exists for the window.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<DisplayHandle> MainWindowDisplay(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Gets a window DPI.
		/// @param windowHandle Window handle. Must be valid.
		/// @return Window DPI.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::uint32_t WindowDPI(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Checks if the window is in fullscreen mode.
		/// @param windowHandle Window handle. Must be valid.
		/// @return @a True if it's in fullscreen mode; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsInFullscreenMode(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Checks if the window is in windowed mode.
		/// @param windowHandle Window handle. Must be valid.
		/// @return @a True if it's in windowed mode; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		bool IsInWindowedMode(WindowHandle windowHandle) const noexcept;
		/// @brief Checks if the window is resizable.
		/// @param windowHandle Window handle.
		/// @return @a True if it's resizable; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsResizable(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Gets window size limits.
		/// @param windowHandle Window handle.
		/// @return Minimum and maximum size limits. Nullopt means no restriction.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> SizeLimits(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Switches the window mode.
		/// @param windowHandle Window handle. Must be valid.
		/// @param mode New window mode. Must contain supported features only.
		/// @note The function must be called on a main thread.
		virtual void SwitchWindowMode(WindowHandle windowHandle, const WindowMode& mode) = 0;
		/// @brief Checks if quit on destroy is enabled on the window.
		/// @param windowHandle Window handle. Must be valid.
		/// @return @a True if it's enabled; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool QuitOnWindowDestruction(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Enables or disables quit on destroy.
		/// @param windowHandle Window handle. Must be valid.
		/// @param quit If it's true, the feature is enabled; it's disabled otherwise.
		/// @note The function must be called on a main thread.
		virtual void QuitOnWindowDestruction(WindowHandle windowHandle, bool quit) = 0;
		/// @brief Gets the window title.
		/// @param windowHandle Window handle. Must be valid.
		/// @param title Window title. May be empty.
		/// @return How many symbols the window title actually has.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t GetTitle(WindowHandle windowHandle, std::span<char> title = std::span<char>()) const noexcept = 0;
		/// @brief Sets the window title.
		/// @param windowHandle Window handle. Must be valid.
		/// @param title Title.
		/// @note The function must be called on a main thread.
		virtual void SetTitle(WindowHandle windowHandle, std::string_view title) = 0;
		/// @brief Gets the window icon.
		/// @param windowHandle Window handle. Must be valid.
		/// @return Window icon index.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> GetIcon(WindowHandle windowHandle) const noexcept = 0;
		/// @brief Sets the window icon.
		/// @param windowHandle Window handle. Must be valid.
		/// @param icon Icon index or @p nullopt for a default icon.
		/// @note The function must be called on a main thread.
		virtual void SetIcon(WindowHandle windowHandle, std::optional<std::size_t> icon) = 0;
		/// @brief Gets custom icon count.
		/// @return Custom icon count.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t IconCount() const noexcept = 0;
		/// @brief Gets a custom icon ID.
		/// @param index Icon index. Must be less than @p IconCount().
		/// @return Custom icon ID.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::string_view IconID(std::size_t index) const noexcept = 0;
		/// @brief Tries to find a custom icon index.
		/// @param iconId Icon ID.
		/// @return Custom icon index or @p nullopt if not found.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindIcon(std::string_view iconId) const noexcept = 0;

		/// @brief Gets a cursor support.
		/// @return Cursor support or @p nullopt if the cursor isn't supported at all.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<CursorSupport> CursorSupport() const noexcept = 0;
		/// @brief Gets a custom cursor shape count.
		/// @return Custom cursor shape count.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t CursorShapeCount() const noexcept = 0;
		/// @brief Gets a custom cursor shape ID.
		/// @param index Cursor shape index. Must be less than @p CursorShapeCount().
		/// @return Cursor shape ID.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::string_view CursorShapeID(std::size_t index) const noexcept = 0;
		/// @brief Tries to find a custom cursor shape.
		/// @param cursorId Cursor shape ID.
		/// @return Cursor shape index or @p nullopt if not found.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindCursorShape(std::string_view cursorId) const noexcept = 0;
		/// @brief Gets a current cursor shape.
		/// @return Current cursor shape index. If the current cursor shape is default, @p nullopt is returned.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> GetCursorShape() const noexcept = 0;
		/// @brief Sets a current cursor shape.
		/// @param cursorIndex Cursor shape index. @p Nullopt means a default cursor shape.
		/// @note The function must be called on a main thread.
		virtual void SetCursorShape(std::optional<std::size_t> cursorIndex) = 0;
		/// @brief Checks if the cursor is visible.
		/// @return @a True if it's visible; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsCursorVisible() const noexcept = 0;
		/// @brief Sets the cursor visibility.
		/// @param visible Cursor visibility.
		/// @note The function must be called on a main thread.
		virtual void SetCursorVisibility(bool visible) = 0;
		/// @brief Shows a cursor.
		/// @note The function must be called on a main thread.
		void ShowCursor();
		/// @brief Hides a cursor.
		/// @note The function must be called on a main thread.
		void HideCursor();
		/// @brief Gets a cursor clipping.
		/// @return Cursor clipping. The rect is normalized against the window client rect.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::pair<WindowHandle, Math::CornerRect<float>>> GetCursorClipping() const noexcept = 0;
		/// @brief Sets a cursor clipping.
		/// @param windowHandle Window handle.
		/// @param rect Clipping rect. Must be normalized against the window client rect.
		/// @remark The clipping is applied only when the window is active.
		/// @note The function must be called on a main thread.
		virtual void SetCursorClipping(WindowHandle windowHandle, const Math::CornerRect<float>& rect = Math::CornerRect<float>(Math::Vector2<float>::One())) = 0;
		/// @brief Unsets a cursor clipping.
		/// @note The function must be called on a main thread.
		virtual void UnsetCursorClipping() = 0;
		/// @brief Gets a current cursor position.
		/// @return Current cursor position.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> GetCursorPosition() const noexcept = 0;

		/// @brief Checks if the key is pressed.
		/// @param keyCode Key code.
		/// @return @a True if it's pressed; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsKeyPressed(KeyCode keyCode) const noexcept = 0;
		/// @brief Gets a modifier state.
		/// @param modifier Key modifier.
		/// @return @a True if the modifier is enabled; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool GetModifierState(KeyModifier modifier) const noexcept = 0;
		/// @brief Gets key modifiers.
		/// @return Key modifiers.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual KeyModifierMask GetModifierState() const noexcept = 0;
		/// @brief Gets a toggle state.
		/// @param toggle Key toggle.
		/// @return @a True if the toggle is enabled; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool GetToggleState(ToggleKey toggle) const noexcept = 0;
		/// @brief Gets key toggles.
		/// @return Key toggles.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual ToggleKeyMask GetToggleState() const noexcept = 0;
		/// @brief Checks if the mouse button is pressed.
		/// @param button Mouse button.
		/// @return @a True if it's pressed; @a false otherwise.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual bool IsButtonPressed(MouseButton button) const noexcept = 0;

		/// @brief Adds the display observer.
		/// @param observer Observer.
		/// @note The function must be called on a main thread.
		virtual void AddObserver(IDisplayObserver& observer) = 0;
		/// @brief Removes the display observer.
		/// @param observer Observer.
		/// @note The function must be called on a main thread.
		virtual void RemoveObserver(IDisplayObserver& observer) = 0;
	};
}

namespace PonyEngine::Display
{
	bool IDisplayService::IsInWindowedMode(const WindowHandle windowHandle) const noexcept
	{
		return !IsInFullscreenMode(windowHandle);
	}

	void IDisplayService::ShowCursor()
	{
		SetCursorVisibility(true);
	}

	void IDisplayService::HideCursor()
	{
		SetCursorVisibility(false);
	}
}
