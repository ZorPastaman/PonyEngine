/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <cassert>

#include "PonyEngine/Log/Log.h"
#include "PonyEngine/Macro/Text.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#undef CreateWindow

export module PonyEngine.Display.Impl.WinAPI:DisplayService;

import std;

import PonyEngine.Application.WinAPI;
import PonyEngine.Display;
import PonyEngine.FileSystem.WinAPI;
import PonyEngine.Hash;
import PonyEngine.Log;
import PonyEngine.Math;
import PonyEngine.Memory;
import PonyEngine.Text.WinAPI;
import PonyEngine.Utility;

import :CursorContainer;
import :CursorList;
import :DisplayContainer;
import :DisplayState;
import :WindowContainer;
import :WindowIcon;
import :WindowIconContainer;
import :WindowIconList;
import :WindowIconSet;
import :WindowState;
import :WindowStatus;

export namespace PonyEngine::Display
{
	/// @brief Display service.
	class DisplayService final : public IDisplayService
	{
	public:
		/// @brief Creates a display service.
		/// @param application Application.
		[[nodiscard("Pure constructor")]]
		explicit DisplayService(Application::IApplication& application);
		DisplayService(const DisplayService&) = delete;
		DisplayService(DisplayService&&) = delete;

		~DisplayService() noexcept;

		[[nodiscard("Pure function")]] 
		virtual std::size_t DisplayCount() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual DisplayHandle Display(std::size_t index) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual bool IsValid(DisplayHandle displayHandle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool IsConnected(DisplayHandle displayHandle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct DisplaySourceInfo DisplaySourceInfo(DisplayHandle displayHandle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::size_t DisplayTargetCount(DisplayHandle displayHandle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct DisplayTargetInfo DisplayTargetInfo(DisplayHandle displayHandle, std::size_t targetIndex) const noexcept override;

		[[nodiscard("Pure function")]]
		virtual struct WindowSupport WindowSupport() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::size_t WindowCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual WindowHandle Window(std::size_t index) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual bool IsValid(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::optional<WindowHandle> GetActiveWindow() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::optional<WindowHandle> GetFocusedWindow() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual WindowHandle CreateWindow(const WindowParams& params) override;
		virtual void DestroyWindow(WindowHandle windowHandle) override;
		[[nodiscard("Pure function")]] 
		virtual SurfaceHandle WindowSurface(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual Math::Vector2<std::uint32_t> WindowSize(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool IsWindowMinimized(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::size_t GetWindowDisplays(WindowHandle windowHandle, std::span<DisplayHandle> displays) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::optional<DisplayHandle> MainWindowDisplay(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::uint32_t WindowDPI(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual bool IsInFullscreenMode(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual bool IsResizable(WindowHandle windowHandle) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> SizeLimits(WindowHandle windowHandle) const noexcept override;
		virtual void SwitchWindowMode(WindowHandle windowHandle, const WindowMode& mode) override;
		[[nodiscard("Pure function")]] 
		virtual bool QuitOnWindowDestruction(WindowHandle windowHandle) const noexcept override;
		virtual void QuitOnWindowDestruction(WindowHandle windowHandle, bool quit) override;
		[[nodiscard("Pure function")]] 
		virtual std::size_t GetTitle(WindowHandle windowHandle, std::span<char> title) const noexcept override;
		virtual void SetTitle(WindowHandle windowHandle, std::string_view title) override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> GetIcon(WindowHandle windowHandle) const noexcept override;
		virtual void SetIcon(WindowHandle windowHandle, std::optional<std::size_t> icon) override;
		[[nodiscard("Pure function")]]
		virtual std::size_t IconCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view IconID(std::size_t index) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindIcon(std::string_view iconId) const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual std::optional<struct CursorSupport> CursorSupport() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::size_t CursorShapeCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view CursorShapeID(std::size_t index) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindCursorShape(std::string_view cursorId) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> GetCursorShape() const noexcept override;
		virtual void SetCursorShape(std::optional<std::size_t> cursorIndex) override;
		[[nodiscard("Pure function")]]
		virtual bool IsCursorVisible() const noexcept override;
		virtual void SetCursorVisibility(bool visible) override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::pair<WindowHandle, Math::CornerRect<float>>> GetCursorClipping() const noexcept override;
		virtual void SetCursorClipping(WindowHandle windowHandle, const Math::CornerRect<float>& rect) override;
		virtual void UnsetCursorClipping() override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> GetCursorPosition() const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual bool IsKeyPressed(KeyCode keyCode) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool GetModifierState(KeyModifier modifier) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual KeyModifierMask GetModifierState() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool GetToggleState(ToggleKey toggle) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual ToggleKeyMask GetToggleState() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool IsButtonPressed(MouseButton button) const noexcept override;

		virtual void AddObserver(IDisplayObserver& observer) override;
		virtual void RemoveObserver(IDisplayObserver& observer) override;

		DisplayService& operator =(const DisplayService&) = delete;
		DisplayService& operator =(DisplayService&&) = delete;

	private:
		/// @brief Window param that is sent to WinAPI @p CreateWindow() function.
		struct WindowCreateParam final
		{
			DisplayService* displayService; ///< Display service.
			WindowHandle windowHandle; ///< Window handle.
			const WindowParams* params; ///< Window parameters.
		};

		/// @brief User data that is sent to @p MonitorProc().
		struct MonitorProcUserData final
		{
			const DisplayService* displayService; ///< Display service.
			std::span<DisplayHandle> displays; ///< Found displays.
			std::size_t* displayCount; ///< Currently found display count.
		};

		/// @brief Checks if the display handle is invalid.
		/// @param handle Display handle.
		/// @return @a True if it's invalid; @a false otherwise.
		[[nodiscard("Pure function")]]
		bool IsInvalid(DisplayHandle handle) const noexcept;
		/// @brief Creates a display handle.
		/// @return Display handle.
		[[nodiscard("Pure function")]]
		DisplayHandle CreateDisplayHandle() const;
		/// @brief Gets a display handle.
		/// @param displayHandleId Display handle ID.
		/// @return Display handle.
		[[nodiscard("Pure function")]]
		static DisplayHandle GetDisplayHandle(DisplayHandleID displayHandleId) noexcept;

		/// @brief Checks if the window handle is invalid.
		/// @param handle Handle to check.
		/// @return @a True if it's invalid; @a false otherwise.
		[[nodiscard("Pure function")]]
		bool IsInvalid(WindowHandle handle) const noexcept;
		/// @brief Create a new window handle.
		/// @return Window handle.
		[[nodiscard("Weird call")]]
		WindowHandle CreateWindowHandle();
		/// @brief Makes a new window handle.
		/// @return Window handle.
		[[nodiscard("Weird call")]]
		WindowHandle MakeWindowHandle();
		/// @brief Resurrects a window handle.
		/// @return Window handle.
		[[nodiscard("Weird call")]]
		WindowHandle ResurrectWindowHandle() noexcept;
		/// @brief Kills the window handle.
		/// @param handle Window handle to kill.
		void KillWindowHandle(WindowHandle handle) noexcept;
		/// @brief Gets a window handle.
		/// @param windowHandleId Window handle ID.
		/// @return Window handle.
		[[nodiscard("Pure function")]]
		WindowHandle GetWindowHandle(WindowHandleID windowHandleId) const noexcept;

		/// @brief Gets an icon.
		/// @param icon Icon name.
		/// @return Icon.
		[[nodiscard("Pure function")]]
		HICON GetIcon(std::string_view icon) const noexcept;
		/// @brief Gets a cursor.
		/// @param cursor Cursor name.
		/// @return Cursor.
		[[nodiscard("Pure function")]]
		HCURSOR GetCursor(std::string_view cursor) const noexcept;
		/// @brief Gets a default cursor.
		/// @return Default cursor.
		[[nodiscard("Pure function")]]
		static HCURSOR GetDefaultCursor() noexcept;

		/// @brief Checks if the hashes are unique.
		/// @param hashes Hashes to check.
		/// @return @a True if they are unique; @a false otherwise.
		[[nodiscard("Pure function")]]
		static constexpr bool AreHashesUnique(std::span<const std::uint32_t> hashes) noexcept;

		[[nodiscard("Pure function")]]
		static constexpr std::array<std::uint32_t, Icons.size()> GetCustomIconHashes() noexcept;
		void LoadCustomIcons();
		void SetIcon(HWND window, const std::optional<std::size_t>& iconIndex) const noexcept;

		[[nodiscard("Pure function")]]
		static constexpr std::array<std::uint32_t, Cursors.size()> GetCustomCursorHashes() noexcept;
		void LoadCustomCursors();
		void UpdateCursor() const noexcept;
		void UpdateCursorClipping() const noexcept;
		[[nodiscard("Pure function")]]
		std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> CalculateCursorPosition() const noexcept;
		void UpdateCursorPosition() noexcept;

		void UpdateDisplays() noexcept;
		[[nodiscard("Pure function")]]
		static std::pair<std::span<const DISPLAYCONFIG_PATH_INFO>, std::span<const DISPLAYCONFIG_MODE_INFO>> GetDisplayPaths(Application::IBuffer& buffer);
		void UpdateDisplayConnections(std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths) noexcept;
		void UpdateDisplayInfos(std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths, std::span<const DISPLAYCONFIG_MODE_INFO> displayModes) noexcept;
		bool GetDisplaySourceName(const DISPLAYCONFIG_PATH_INFO& displayPath, std::string& name) const noexcept;
		static bool GetDisplaySourceState(const DISPLAYCONFIG_PATH_INFO& displayPath, std::span<const DISPLAYCONFIG_MODE_INFO> displayModes, DisplaySourceState& state) noexcept;
		bool GetDisplayTargetStates(const DisplayID& sourceId, std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths, std::span<const DISPLAYCONFIG_MODE_INFO> displayModes,
			std::vector<DisplayTargetState>& states) const noexcept;
		static bool GetDisplayTargetBasicInfo(const DISPLAYCONFIG_PATH_INFO& displayPath, std::span<const DISPLAYCONFIG_MODE_INFO> displayModes, DisplayTargetState& state) noexcept;
		bool GetDisplayTargetName(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept;
		bool GetDisplayColorInfo(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept;
		bool GetDisplaySDRWhiteLevel(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept;

		[[nodiscard("Pure function")]]
		static std::size_t IndexOfSource(std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID) noexcept;
		[[nodiscard("Pure function")]]
		static std::size_t IndexOfSource(std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID, std::size_t targetIndex) noexcept;
		[[nodiscard("Pure function")]]
		static std::size_t SourceCount(std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID) noexcept;
		bool GetDisplayName(std::wstring_view sourceName, std::string& name) const;

		[[nodiscard("Pure function")]]
		static ColorMode ToColorMode(DISPLAYCONFIG_ADVANCED_COLOR_MODE colorMode) noexcept;

		void ApplyWindowMode(HWND windowHandle, const WindowMode& mode) const;
		void ApplyWindowMode(HWND windowHandle, const FullscreenWindowMode& mode) const;
		static void ApplyWindowMode(HWND windowHandle, const ResizableWindowMode& mode);
		static void ApplyWindowMode(HWND windowHandle, const NonResizableWindowMode& mode);

		[[nodiscard("Pure function")]]
		Math::CornerRect<int> CalculateWindowRect(HWND windowHandle, std::span<const DisplayHandle> displays) const;
		[[nodiscard("Pure function")]]
		static Math::CornerRect<int> AdjustWindowRect(const Math::CornerRect<int>& rect, DWORD style, DWORD styleEx, UINT dpi, bool fixPosition);
		[[nodiscard("Pure function")]]
		static RECT GetWindowRect(HWND windowHandle);
		static void SetWindowRect(HWND windowHandle, const Math::CornerRect<int>& rect);
		[[nodiscard("Pure function")]]
		static RECT GetWindowClientRect(HWND windowHandle);
		[[nodiscard("Pure function")]]
		static UINT GetDPI(HWND windowHandle);

		[[nodiscard("Pure function")]]
		static std::pair<DWORD, DWORD> GetWindowStyle(HWND windowHandle);
		static void SetWindowStyle(HWND windowHandle, DWORD style, DWORD styleEx);

		static void SetWindowRectAndStyle(HWND windowHandle, const Math::CornerRect<int>& clientRect, DWORD style, DWORD styleEx, bool fixPosition);

		[[nodiscard("Pure function")]]
		static WindowState MakeWindowState(const WindowParams& windowParams) noexcept;
		[[nodiscard("Pure function")]]
		static PositionSizeMode MakePositionSizeMode(const WindowMode& mode) noexcept;

		[[nodiscard("Pure function")]]
		static SHORT GetKeyState(KeyCode keyCode) noexcept;
		[[nodiscard("Pure function")]]
		static SHORT GetKeyState(MouseButton button) noexcept;
		[[nodiscard("Pure function")]]
		static KeyModifierMask GetCurrentModifierMask() noexcept;
		[[nodiscard("Pure function")]]
		static ToggleKeyMask GetCurrentToggleMask() noexcept;
		[[nodiscard("Pure function")]]
		static std::optional<KeyCode> ToEngineKeyCode(WPARAM keyCode) noexcept;

		void ObserveDisplayAdded(DisplayHandle displayHandle) const noexcept;
		void ObserveDisplayConnectionChanged(DisplayHandle displayHandle, bool isConnected) const noexcept;
		void ObserveDisplayInfoChanged(DisplayHandle displayHandle) const noexcept;

		void ObserveWindowCreated(WindowHandle windowHandle) const noexcept;
		void ObserveWindowDestroyed(WindowHandle windowHandle) const noexcept;
		void ObserveActiveWindowChanged(std::optional<WindowHandle> windowHandle) const noexcept;
		void ObserveFocusedWindowChanged(std::optional<WindowHandle> windowHandle) const noexcept;
		void ObserveWindowResized(WindowHandle windowHandle, const Math::Vector2<std::uint32_t>& size, bool minimized) const noexcept;
		void ObserveWindowDPIChanged(WindowHandle windowHandle, std::uint32_t dpi) const noexcept;

		void ObserveKeyInput(WindowHandle windowHandle, KeyInput keyInput) const noexcept;
		void ObserveCharacterInput(WindowHandle windowHandle, std::string_view character) const noexcept;
		void ObserveMouseButtonInput(WindowHandle windowHandle, MouseButtonInput buttonInput) const noexcept;
		void ObserveMouseWheelInput(WindowHandle windowHandle, MouseWheelInput wheelInput) const noexcept;

		void ObserveCursorPositionChanged(const std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>>& position) const noexcept;

		[[nodiscard("Pure function")]]
		static Math::CornerRect<int> ToCornerRect(const RECT& rect) noexcept;
		[[nodiscard("Pure function")]]
		static RECT ToNativeRect(const Math::CornerRect<int>& rect) noexcept;
		[[nodiscard("Pure function")]]
		static Math::Vector2<int> ToVector(const POINT& point) noexcept;
		[[nodiscard("Pure function")]]
		static POINT ToNativePoint(const Math::Vector2<int>& point) noexcept;

		[[nodiscard("Pure function")]]
		static void ValidateSize(const Math::Vector2<std::uint32_t>& size);

		[[nodiscard("Must be returned to system")]]
		static LRESULT CALLBACK MessageProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveDisplayChange(WPARAM wParam, LPARAM lParam) noexcept;

		[[nodiscard("Must be returned to system")]]
		static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveCreate(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveDestroy(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveActivateApplication(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveActivate(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveSetFocus(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveKillFocus(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveFocusChanged(HWND hwnd, WPARAM wParam, LPARAM lParam, bool inFocus) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveGetMinMaxInfo(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveMove(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveSize(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveDPIChanged(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		static LRESULT ObserveEraseBackground(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObservePaint(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveSetCursor(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveNonClientLeftMouseButtonDown(HWND hwnd, WPARAM wParam, LPARAM lParam) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveKey(HWND hwnd, WPARAM wParam, LPARAM lParam, bool down) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveChar(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveMouseButton(HWND hwnd, WPARAM wParam, LPARAM lParam, MouseButton button, bool down, bool doubleClick) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveMouseXButton(HWND hwnd, WPARAM wParam, LPARAM lParam, bool down, bool doubleClick) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveMouseWheel(HWND hwnd, WPARAM wParam, LPARAM lParam, MouseWheel wheel) const noexcept;
		[[nodiscard("Must be returned to system")]]
		LRESULT ObserveMouseMove(HWND hwnd, WPARAM wParam, LPARAM lParam) noexcept;

		[[nodiscard("Must be returned to system")]]
		static BOOL CALLBACK MonitorProc(HMONITOR monitor, HDC hdc, LPRECT rect, LPARAM userData) noexcept;

		static constexpr auto MinWindowSize = Math::Vector2<std::uint32_t>::Zero();
		static constexpr auto MaxWindowSize = Math::Vector2<std::uint32_t>(std::numeric_limits<SHORT>::max() - 1000);

		static constexpr DWORD FullscreenStyle = WS_POPUP;
		static constexpr DWORD WindowedStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
		static constexpr DWORD ResizableStyle = WS_THICKFRAME | WS_MAXIMIZEBOX;
		static constexpr DWORD WindowStyleEx = WS_EX_APPWINDOW;

		Application::IApplication* application;
		Log::ILogService* logService;

		HMODULE serviceModule; ///< Service module handle.
		HMODULE applicationModule; ///< Application module handle.
		ATOM messageClass; /// Message class handle.
		ATOM windowClass; ///< Window class handle.
		HWND messageWindow; ///< Message window.

		DisplayContainer displayContainer;
		WindowContainer windowContainer;
		WindowIconContainer<Icons.size()> windowIconContainer;
		CursorContainer<Cursors.size()> cursorContainer;

		HCURSOR defaultCursor;
		std::optional<std::size_t> currentCursor;
		bool isCursorVisible;
		std::optional<std::pair<HWND, Math::CornerRect<float>>> cursorClipping;
		std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> cursorPosition;

		std::vector<WindowHandleVersion> windowHandleVersions; ///< Window handle versions.
		std::vector<WindowHandleID> deadWindowHandleIds; ///< Window handle IDs.

		std::vector<IDisplayObserver*> observers;
	};
}

namespace PonyEngine::Display
{
	DisplayService::DisplayService(Application::IApplication& application) :
		application{&application},
		logService{this->application->FindInterface<Log::ILogService>()},
		serviceModule{FileSystem::GetModule()},
		applicationModule{GetModuleHandleA(nullptr)},
		defaultCursor(GetCursor(PONY_STRINGIFY_VALUE(PONY_ENGINE_DISPLAY_DEFAULT_CURSOR_SHAPE))),
		isCursorVisible{true}
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		PONY_LOG(logService, Log::LogType::Info, "Registering display message window class...");
		const auto messageClassDesc = WNDCLASSEXA
		{
			.cbSize = sizeof(WNDCLASSEXA),
			.style = 0u,
			.lpfnWndProc = &MessageProc,
			.cbClsExtra = 0,
			.cbWndExtra = 0,
			.hInstance = serviceModule,
			.hIcon = nullptr,
			.hCursor = nullptr,
			.hbrBackground = nullptr,
			.lpszMenuName = nullptr,
			.lpszClassName = "PonyEngineDisplayMessage",
			.hIconSm = nullptr
		};
		messageClass = RegisterClassExA(&messageClassDesc);
		if (!messageClass) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to register message class: ErrorCode = '0x{:X}'", GetLastError()));
		}
		const auto messageClassScopeGuard = Utility::ScopeGuard([&]() noexcept
		{
			if (!UnregisterClassA(reinterpret_cast<LPCSTR>(messageClass), serviceModule)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Error, "Failed to unregister message class on constructor failure. Error code: '0x{:X}'.", GetLastError());
			}
		}, scopeGuardFlag);
		PONY_LOG(logService, Log::LogType::Info, "Registering display message window class done. Handle: '0x{:X}'.", messageClass);

		PONY_LOG(logService, Log::LogType::Info, "Creating display message window...");
		messageWindow = CreateWindowExA(0, reinterpret_cast<LPCSTR>(messageClass), "PonyEngineDisplayMessage", 0, 0, 0, 0, 0, HWND_DESKTOP, nullptr, serviceModule, this);
		if (!messageWindow) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create message window: Error code = '0x{:X}'", GetLastError()));
		}
		const auto messageWindowScopeGuard = Utility::ScopeGuard([&]() noexcept
		{
			if (!::DestroyWindow(messageWindow)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Error, "Failed to destroy message window on constructor failure. Error code: '0x{:X}'.", GetLastError());
			}
		}, scopeGuardFlag);
		PONY_LOG(logService, Log::LogType::Info, "Creating display message window done. Handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(messageWindow));

		PONY_LOG(logService, Log::LogType::Info, "Registering display window class...");
		const auto windowClassDesc = WNDCLASSEXW
		{
			.cbSize = sizeof(WNDCLASSEXW),
			.style = CS_DBLCLKS,
			.lpfnWndProc = &WindowProc,
			.cbClsExtra = 0,
			.cbWndExtra = 0,
			.hInstance = serviceModule,
			.hIcon = GetIcon(PONY_STRINGIFY_VALUE(PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_ICON)),
			.hCursor = nullptr,
			.hbrBackground = nullptr,
			.lpszMenuName = nullptr,
			.lpszClassName = L"PonyEngineWindow",
			.hIconSm = GetIcon(PONY_STRINGIFY_VALUE(PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_SMALL_ICON))
		};
		windowClass = RegisterClassExW(&windowClassDesc);
		if (!windowClass) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to register window class: ErrorCode = '0x{:X}'", GetLastError()));
		}
		PONY_LOG(logService, Log::LogType::Info, "Registering display window class done. Handle: '0x{:X}'.", windowClass);

		PONY_LOG(logService, Log::LogType::Info, "Loading custom window icons...");
		LoadCustomIcons();
		PONY_LOG(logService, Log::LogType::Info, "Loading custom window icons done.");
		PONY_LOG(logService, Log::LogType::Info, "Loading custom cursors...");
		LoadCustomCursors();
		PONY_LOG(logService, Log::LogType::Info, "Loading custom cursors done.");

		UpdateDisplays();

		scopeGuardFlag.Release();
	}

	DisplayService::~DisplayService() noexcept
	{
		assert(observers.empty() && "Some display observers weren't removed.");

		for (std::size_t i = windowContainer.Size(); i-- > 0uz; )
		{
			const WindowHandleID handle = windowContainer.Handle(i);
			const HWND windowHandle = windowContainer.NativeHandle(i);
			const auto rawNativeHandle = reinterpret_cast<std::uintptr_t>(windowHandle);
			PONY_LOG(logService, Log::LogType::Info, "Destroying window... Handle: '0x{:X}'; Native Handle: '0x{:X}'.", handle, rawNativeHandle);
			if (!::DestroyWindow(windowHandle)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Error, "Failed to destroy window. Handle: '0x{:X}'; Native handle: '0x{:X}'.", handle, rawNativeHandle);
			}
			PONY_LOG(logService, Log::LogType::Info, "Destroying window done.");
		}

		PONY_LOG(logService, Log::LogType::Info, "Unregistering display window class... Handle: '0x{:X}'.", windowClass);
		if (!UnregisterClassW(reinterpret_cast<LPCWSTR>(windowClass), serviceModule)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to unregister window class. Error code: '0x{:X}'.", GetLastError());
		}
		PONY_LOG(logService, Log::LogType::Info, "Unregistering display window class done.");

		PONY_LOG(logService, Log::LogType::Info, "Destroying display message window... Handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(messageWindow));
		if (!::DestroyWindow(messageWindow)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to destroy message window. Error code: '0x{:X}'.", GetLastError());
		}
		PONY_LOG(logService, Log::LogType::Info, "Destroying display message window done.");

		PONY_LOG(logService, Log::LogType::Info, "Unregistering display message window class... Handle: '0x{:X}'.", messageClass);
		if (!UnregisterClassA(MAKEINTATOM(messageClass), serviceModule)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to unregister message class. Error code: '0x{:X}'.", GetLastError());
		}
		PONY_LOG(logService, Log::LogType::Info, "Unregistering display message window class done.");
	}

	std::size_t DisplayService::DisplayCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return displayContainer.Size();
	}

	DisplayHandle DisplayService::Display(const std::size_t index) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return GetDisplayHandle(displayContainer.Handle(index));
	}

	bool DisplayService::IsValid(const DisplayHandle displayHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return !IsInvalid(displayHandle);
	}

	bool DisplayService::IsConnected(const DisplayHandle displayHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(displayHandle) && "Display handle is invalid.");
		return displayContainer.IsConnected(displayContainer.IndexOf(displayHandle.id));
	}

	struct DisplaySourceInfo DisplayService::DisplaySourceInfo(const DisplayHandle displayHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(displayHandle) && "Display handle is invalid.");

		const std::size_t index = displayContainer.IndexOf(displayHandle.id);
		const std::string_view name = displayContainer.SourceName(index);
		const DisplaySourceState& state = displayContainer.SourceState(index);

		return Display::DisplaySourceInfo
		{
			.name = name,
			.resolution = state.resolution,
			.refreshRate = state.refreshRate
		};
	}

	std::size_t DisplayService::DisplayTargetCount(const DisplayHandle displayHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(displayHandle) && "Display handle is invalid.");
		return displayContainer.TargetStates(displayContainer.IndexOf(displayHandle.id)).size();
	}

	struct DisplayTargetInfo DisplayService::DisplayTargetInfo(const DisplayHandle displayHandle, const std::size_t targetIndex) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(displayHandle) && "Display handle is invalid.");

		const std::size_t index = displayContainer.IndexOf(displayHandle.id);
		const DisplayTargetState& state = displayContainer.TargetStates(index)[targetIndex];

		return Display::DisplayTargetInfo
		{
			.name = state.name,
			.friendlyName = state.friendlyName,
			.resolution = state.resolution,
			.refreshRate = state.refreshRate,
			.sdrWhiteLevel = state.sdrWhiteLevel,
			.colorMode = state.colorMode,
			.bitsPerColorChannel = state.bitsPerColorChannel
		};
	}

	struct WindowSupport DisplayService::WindowSupport() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		constexpr auto commonFeatures = CommonWindowFeature::Title | CommonWindowFeature::Icon | CommonWindowFeature::QuitOnDestroy;
		constexpr auto fullscreenFeatures = FullscreenWindowFeature::MultiWindowPerDisplay | FullscreenWindowFeature::MultiDisplayWindow;
		constexpr auto windowedFeatures = WindowedWindowFeature::Resizable | WindowedWindowFeature::NonResizable | WindowedWindowFeature::ResizeLimits;

		return Display::WindowSupport
		{
			.commonFeatures = commonFeatures,
			.fullscreen = FullscreenWindowSupport
			{
				.features = fullscreenFeatures
			},
			.windowed = WindowedWindowSupport
			{
				.minSize = MinWindowSize,
				.maxSize = MaxWindowSize,
				.features = windowedFeatures
			}
		};
	}

	std::size_t DisplayService::WindowCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return windowContainer.Size();
	}

	WindowHandle DisplayService::Window(const std::size_t index) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return GetWindowHandle(windowContainer.Handle(index));
	}

	bool DisplayService::IsValid(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return !IsInvalid(windowHandle);
	}

	std::optional<WindowHandle> DisplayService::GetActiveWindow() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const HWND activeWindow = ::GetActiveWindow();
		if (const std::size_t index = windowContainer.IndexOf(activeWindow); index < windowContainer.Size())
		{
			return GetWindowHandle(windowContainer.Handle(index));
		}

		return std::nullopt;
	}

	std::optional<WindowHandle> DisplayService::GetFocusedWindow() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const HWND focusedWindow = GetFocus();
		if (const std::size_t index = windowContainer.IndexOf(focusedWindow); index < windowContainer.Size())
		{
			return GetWindowHandle(windowContainer.Handle(index));
		}

		return std::nullopt;
	}

	WindowHandle DisplayService::CreateWindow(const WindowParams& params)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const std::string_view title = params.title ? *params.title : application->ProjectTitle();
		const std::size_t wideLength = Text::GetWideStringSize(title) + 1uz;
		const std::shared_ptr<Application::IBuffer> buffer = application->CreateBuffer(wideLength * sizeof(wchar_t));
		auto arena = Memory::Arena(buffer->Span());
		const std::span<wchar_t> titleBuffer = arena.AllocateArray<wchar_t>(wideLength);
		const std::size_t actualWideLength = Text::ConvertToWideString(title, titleBuffer);
		titleBuffer[actualWideLength] = L'\0';

		if (params.iconIndex && *params.iconIndex >= windowIconContainer.Count()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid icon");
		}

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		const WindowHandle handle = CreateWindowHandle();
		const auto handleScopeGuard = Utility::ScopeGuard([&]() noexcept { KillWindowHandle(handle); }, scopeGuardFlag);
		auto createParam = WindowCreateParam{.displayService = this, .windowHandle = handle, .params = &params};
		const HWND window = CreateWindowExW(WindowStyleEx, reinterpret_cast<LPCWSTR>(windowClass), titleBuffer.data(), WindowedStyle,
			CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, HWND_DESKTOP, nullptr, serviceModule, &createParam);
		if (!window) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create window: Error code = '0x{:X}'", GetLastError()));
		}

		scopeGuardFlag.Release();

		SetIcon(window, params.iconIndex);

		const std::size_t index = windowContainer.IndexOf(handle.id);
		WindowState& state = windowContainer.State(index);
		state.iconIndex = params.iconIndex;

		ShowWindow(window, SW_NORMAL);

		return handle;
	}

	void DisplayService::DestroyWindow(const WindowHandle windowHandle)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		if (!::DestroyWindow(nativeHandle)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to destroy window: Error code = '0x{:X}'", GetLastError()));
		}
	}

	SurfaceHandle DisplayService::WindowSurface(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		return windowContainer.NativeHandle(index);
	}

	Math::Vector2<std::uint32_t> DisplayService::WindowSize(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		RECT rect;
		if (GetClientRect(nativeHandle, &rect)) [[likely]]
		{
			return Math::Vector2<std::uint32_t>(static_cast<std::uint32_t>(rect.right - rect.left), static_cast<std::uint32_t>(rect.bottom - rect.top));
		}

		PONY_LOG(logService, Log::LogType::Error, "Failed to get window size. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.", 
			windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), GetLastError());
		return Math::Vector2<std::uint32_t>::Zero();
	}

	bool DisplayService::IsWindowMinimized(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		return IsIconic(nativeHandle);
	}

	std::size_t DisplayService::GetWindowDisplays(const WindowHandle windowHandle, const std::span<DisplayHandle> displays) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		const RECT rect = GetWindowClientRect(nativeHandle);

		std::size_t displayCount = 0uz;
		const auto monitorProcUserData = MonitorProcUserData
		{
			.displayService = this,
			.displays = displays,
			.displayCount = &displayCount
		};
		if (EnumDisplayMonitors(nullptr, &rect, &MonitorProc, reinterpret_cast<LPARAM>(&monitorProcUserData))) [[likely]]
		{
			return displayCount;
		}

		PONY_LOG(logService, Log::LogType::Error, "Failed to get window displays. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.",
			windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), GetLastError());
		return 0uz;
	}

	std::optional<DisplayHandle> DisplayService::MainWindowDisplay(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		SetLastError(ERROR_SUCCESS);

		const std::size_t windowIndex = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(windowIndex);
		if (const HMONITOR monitor = MonitorFromWindow(nativeHandle, MONITOR_DEFAULTTONEAREST)) [[likely]]
		{
			MONITORINFOEXA monitorInfo;
			monitorInfo.cbSize = sizeof(monitorInfo);
			if (GetMonitorInfoA(monitor, &monitorInfo)) [[likely]]
			{
				if (const std::size_t displayIndex = displayContainer.IndexOf(monitorInfo.szDevice); displayIndex < displayContainer.Size()) [[likely]]
				{
					return GetDisplayHandle(displayContainer.Handle(displayIndex));
				}
			}
		}

		if (const DWORD error = GetLastError(); error != ERROR_SUCCESS) [[likely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get window main display. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.",
				windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), error);
		}

		return std::nullopt;
	}

	std::uint32_t DisplayService::WindowDPI(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		if (const UINT dpi = GetDpiForWindow(nativeHandle)) [[likely]]
		{
			return dpi;
		}

		PONY_LOG(logService, Log::LogType::Error, "Failed to get window DPI. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.",
			windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), GetLastError());
		return USER_DEFAULT_SCREEN_DPI;
	}

	bool DisplayService::IsInFullscreenMode(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const WindowState& state = windowContainer.State(index);
		return std::holds_alternative<FullscreenPositionSizeMode>(state.positionSizeMode);
	}

	bool DisplayService::IsResizable(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		const auto [style, styleEx] = GetWindowStyle(nativeHandle);
		return style & ResizableStyle;
	}

	std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> DisplayService::SizeLimits(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const WindowState& state = windowContainer.State(index);
		if (std::holds_alternative<WindowedPositionSizeMode>(state.positionSizeMode))
		{
			const WindowedPositionSizeMode& mode = std::get<WindowedPositionSizeMode>(state.positionSizeMode);
			return std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>>(
				mode.minSize ? static_cast<Math::Vector2<std::uint32_t>>(*mode.minSize) : std::optional<Math::Vector2<std::uint32_t>>(),
				mode.maxSize ? static_cast<Math::Vector2<std::uint32_t>>(*mode.maxSize) : std::optional<Math::Vector2<std::uint32_t>>()
			);
		}

		return std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>>();
	}

	void DisplayService::SwitchWindowMode(const WindowHandle windowHandle, const WindowMode& mode)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);

		ApplyWindowMode(nativeHandle, mode);
		windowContainer.State(index).positionSizeMode = MakePositionSizeMode(mode);
	}

	bool DisplayService::QuitOnWindowDestruction(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		return windowContainer.State(index).quitOnDestroy;
	}

	void DisplayService::QuitOnWindowDestruction(const WindowHandle windowHandle, const bool quit)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		windowContainer.State(index).quitOnDestroy = quit;
	}

	std::size_t DisplayService::GetTitle(const WindowHandle windowHandle, const std::span<char> title) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);

		SetLastError(ERROR_SUCCESS);

		try
		{
			const int length = GetWindowTextLengthA(nativeHandle);
			if (length <= 0) [[unlikely]]
			{
				if (const DWORD errorCode = GetLastError(); errorCode != ERROR_SUCCESS) [[unlikely]]
				{
					PONY_LOG(logService, Log::LogType::Error, "Failed to get window title length. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.",
						windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), GetLastError());
				}

				return 0uz;
			}

			const int bufferSize = length + 1;
			const std::shared_ptr<Application::IBuffer> buffer = application->CreateBuffer(bufferSize);
			auto arena = Memory::Arena(buffer->Span());
			const std::span<char> windowTitleProto = arena.AllocateArray<char>(bufferSize);
			const int actualLength = GetWindowTextA(nativeHandle, windowTitleProto.data(), bufferSize);
			if (actualLength <= 0) [[unlikely]]
			{
				if (const DWORD errorCode = GetLastError(); errorCode != ERROR_SUCCESS) [[unlikely]]
				{
					PONY_LOG(logService, Log::LogType::Error, "Failed to get window title. Handle: '0x{:X}'; Native Handle: '0x{:X}' Error Code: '0x{:X}'.",
						windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle), GetLastError());
				}

				return 0uz;
			}

			const std::span<char> windowTitle = windowTitleProto.subspan(0uz, actualLength);
			if (const std::size_t copySize = std::min(title.size(), windowTitle.size()); copySize > 0uz)
			{
				std::memcpy(title.data(), windowTitle.data(), copySize);
			}

			return windowTitle.size();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting window title. Handle: '0x{:X}'; Native Handle: '0x{:X}'.",
				windowHandle.id, reinterpret_cast<std::uintptr_t>(nativeHandle));
			return 0uz;
		}
	}

	void DisplayService::SetTitle(const WindowHandle windowHandle, const std::string_view title)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);

		const std::size_t titleLength = title.size() + 1uz;
		const std::shared_ptr<Application::IBuffer> buffer = application->CreateBuffer(titleLength);
		auto arena = Memory::Arena(buffer->Span());
		const std::span<char> windowTitle = arena.AllocateArray<char>(titleLength);
		std::memcpy(windowTitle.data(), title.data(), title.size());
		windowTitle[title.size()] = '\0';

		if (!SetWindowTextA(nativeHandle, windowTitle.data())) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set window title: ErrorCode = '0x{:X}'", GetLastError()));
		}
	}

	std::optional<std::size_t> DisplayService::GetIcon(const WindowHandle windowHandle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const WindowState& state = windowContainer.State(index);
		return state.iconIndex;
	}

	void DisplayService::SetIcon(const WindowHandle windowHandle, const std::optional<std::size_t> icon)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		if (icon && icon >= windowIconContainer.Count()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid icon");
		}

		const std::size_t index = windowContainer.IndexOf(windowHandle.id);
		const HWND nativeHandle = windowContainer.NativeHandle(index);
		WindowState& state = windowContainer.State(index);
		SetIcon(nativeHandle, icon);
		state.iconIndex = icon;
	}

	std::size_t DisplayService::IconCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return windowIconContainer.Count();
	}

	std::string_view DisplayService::IconID(const std::size_t index) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return windowIconContainer.IconID(index);
	}

	std::optional<std::size_t> DisplayService::FindIcon(const std::string_view iconId) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		const std::uint32_t hash = Hash::FNV1a32(iconId);
		const std::size_t index = windowIconContainer.IndexOf(hash);
		return index < windowIconContainer.Count() && iconId == windowIconContainer.IconID(index) ? index : std::optional<std::size_t>();
	}

	std::size_t DisplayService::CursorShapeCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return cursorContainer.Count();
	}

	std::string_view DisplayService::CursorShapeID(const std::size_t index) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return cursorContainer.CursorID(index);
	}

	std::optional<std::size_t> DisplayService::FindCursorShape(const std::string_view cursorId) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		const std::uint32_t hash = Hash::FNV1a32(cursorId);
		const std::size_t index = cursorContainer.IndexOf(hash);
		return index < cursorContainer.Count() && cursorId == cursorContainer.CursorID(index) ? index : std::optional<std::size_t>();
	}

	std::optional<std::size_t> DisplayService::GetCursorShape() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return currentCursor;
	}

	void DisplayService::SetCursorShape(const std::optional<std::size_t> cursorIndex)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (currentCursor == cursorIndex)
		{
			return;
		}

		if (cursorIndex && *cursorIndex >= cursorContainer.Count()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid cursor");
		}

		currentCursor = cursorIndex;

		POINT cursorPoint;
		if (!GetCursorPos(&cursorPoint)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get cursor position. Error code: '0x{:X}'.", GetLastError());
			return;
		}

		const HWND windowUnderCursor = WindowFromPoint(cursorPoint);
		if (!windowUnderCursor || windowContainer.IndexOf(windowUnderCursor) >= windowContainer.Size())
		{
			return;
		}

		try
		{
			const RECT windowClientRect = GetWindowClientRect(windowUnderCursor);
			if (PtInRect(&windowClientRect, cursorPoint))
			{
				UpdateCursor();
			}
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On updating cursor shape.");
		}
	}

	bool DisplayService::IsCursorVisible() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return isCursorVisible;
	}

	void DisplayService::SetCursorVisibility(const bool visible)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (isCursorVisible == visible)
		{
			return;
		}

		isCursorVisible = visible;
		::ShowCursor(isCursorVisible);
	}

	std::optional<std::pair<WindowHandle, Math::CornerRect<float>>> DisplayService::GetCursorClipping() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (cursorClipping)
		{
			const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(windowContainer.IndexOf(cursorClipping->first)));
			const Math::CornerRect<float>& rect = cursorClipping->second;
			return std::pair(windowHandle, rect);
		}

		return std::nullopt;
	}

	void DisplayService::SetCursorClipping(const WindowHandle windowHandle, const Math::CornerRect<float>& rect)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		assert(!IsInvalid(windowHandle) && "Window handle is invalid.");

		if (rect.Position().X() < 0.f || rect.Position().X() > 1.f || rect.Size().X() < 0.f || rect.Size().X() > 1.f || rect.Position().X() + rect.Size().X() > 1.f ||
			rect.Position().Y() < 0.f || rect.Position().Y() > 1.f || rect.Size().Y() < 0.f || rect.Size().Y() > 1.f || rect.Position().Y() + rect.Size().Y() > 1.f) [[unlikely]]
		{
			throw std::invalid_argument("Invalid clipping rect");
		}

		cursorClipping = std::pair(windowContainer.NativeHandle(windowContainer.IndexOf(windowHandle.id)), rect);
		UpdateCursorClipping();
	}

	void DisplayService::UnsetCursorClipping()
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		cursorClipping = std::nullopt;
		UpdateCursorClipping();
	}

	std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> DisplayService::GetCursorPosition() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return cursorPosition;
	}

	bool DisplayService::IsKeyPressed(const KeyCode keyCode) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return HIBYTE(GetKeyState(keyCode));
	}

	bool DisplayService::GetModifierState(const KeyModifier modifier) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return HIBYTE(GetKeyState(ToKeyCode(modifier)));
	}

	KeyModifierMask DisplayService::GetModifierState() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return GetCurrentModifierMask();
	}

	bool DisplayService::GetToggleState(const ToggleKey toggle) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return LOBYTE(GetKeyState(ToKeyCode(toggle)));
	}

	ToggleKeyMask DisplayService::GetToggleState() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return GetCurrentToggleMask();
	}

	bool DisplayService::IsButtonPressed(const MouseButton button) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return HIBYTE(GetKeyState(button));
	}

	std::optional<struct CursorSupport> DisplayService::CursorSupport() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		return Display::CursorSupport
		{
			.features = CursorFeature::Shape | CursorFeature::Visibility | CursorFeature::ClippingInWindow | CursorFeature::ClippingInArea
		};
	}

	void DisplayService::AddObserver(IDisplayObserver& observer)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		observers.push_back(&observer);
	}

	void DisplayService::RemoveObserver(IDisplayObserver& observer)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		const auto position = std::ranges::find(observers, &observer);
		assert(position != observers.cend() && "Observer not found.");
		observers.erase(position);
	}

	bool DisplayService::IsInvalid(const DisplayHandle handle) const noexcept
	{
		return handle.id >= displayContainer.Size() || handle.version != 1u;
	}

	DisplayHandle DisplayService::CreateDisplayHandle() const
	{
		const std::size_t displayCount = displayContainer.Size();
		if (displayCount >= std::numeric_limits<DisplayHandleID>::max()) [[unlikely]]
		{
			throw std::overflow_error("No more display handles available");
		}

		return GetDisplayHandle(static_cast<DisplayHandleID>(displayCount));
	}

	DisplayHandle DisplayService::GetDisplayHandle(const DisplayHandleID displayHandleId) noexcept
	{
		return DisplayHandle{.id = displayHandleId, .version = 1u};
	}

	bool DisplayService::IsInvalid(const WindowHandle handle) const noexcept
	{
		return Math::IsEven(handle.version) || handle.id >= windowHandleVersions.size() || windowHandleVersions[handle.id] != handle.version;
	}

	WindowHandle DisplayService::CreateWindowHandle()
	{
		return deadWindowHandleIds.empty() ? MakeWindowHandle() : ResurrectWindowHandle();
	}

	WindowHandle DisplayService::MakeWindowHandle()
	{
		if (windowHandleVersions.size() >= std::numeric_limits<WindowHandleID>::max()) [[unlikely]]
		{
			throw std::overflow_error("No more window handles available");
		}

		const WindowHandleID handleId = static_cast<WindowHandleID>(windowHandleVersions.size());

		constexpr WindowHandleVersion handleVersion = 1u;
		windowHandleVersions.push_back(handleVersion);

		return WindowHandle{.id = handleId, .version = handleVersion};
	}

	WindowHandle DisplayService::ResurrectWindowHandle() noexcept
	{
		const WindowHandleID handleId = deadWindowHandleIds.back();
		deadWindowHandleIds.pop_back();

		const WindowHandleVersion handleVersion = ++windowHandleVersions[handleId];

		return WindowHandle{.id = handleId, .version = handleVersion};
	}

	void DisplayService::KillWindowHandle(const WindowHandle handle) noexcept
	{
		try
		{
			++windowHandleVersions[handle.id];
			deadWindowHandleIds.push_back(handle.id);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On killing window handle. HandleID: '0x{:X}'.", handle.id);
			// Just forget about this handle.
		}
	}

	WindowHandle DisplayService::GetWindowHandle(const WindowHandleID windowHandleId) const noexcept
	{
		return WindowHandle{.id = windowHandleId, .version = windowHandleVersions[windowHandleId]};
	}

	HICON DisplayService::GetIcon(const std::string_view icon) const noexcept
	{
		if (icon.empty())
		{
			return nullptr;
		}

		const HICON loadedIcon = LoadIconA(applicationModule, icon.data());
		PONY_LOG_IF(!loadedIcon, logService, Log::LogType::Warning, "Invalid icon: '{}'.", icon);
		return loadedIcon;
	}

	HCURSOR DisplayService::GetCursor(const std::string_view cursor) const noexcept
	{
		if (cursor.empty())
		{
			return GetDefaultCursor();
		}

		const HCURSOR loadedCursor = LoadCursorA(applicationModule, cursor.data());
		PONY_LOG_IF(!loadedCursor, logService, Log::LogType::Warning, "Invalid cursor: '{}'.", cursor);
		return loadedCursor ? loadedCursor : GetDefaultCursor();
	}

	HCURSOR DisplayService::GetDefaultCursor() noexcept
	{
		return LoadCursorA(nullptr, IDC_ARROW);
	}

	constexpr bool DisplayService::AreHashesUnique(const std::span<const std::uint32_t> hashes) noexcept
	{
		for (std::size_t i = 1uz; i < hashes.size(); ++i)
		{
			for (std::size_t j = 0uz; j < i; ++j)
			{
				if (hashes[i] == hashes[j])
				{
					return false;
				}
			}
		}

		return true;
	}

	constexpr std::array<std::uint32_t, Icons.size()> DisplayService::GetCustomIconHashes() noexcept
	{
		std::array<std::uint32_t, Icons.size()> hashes;
		for (std::size_t i = 0uz; i < hashes.size(); ++i)
		{
			hashes[i] = Hash::FNV1a32(Icons[i].first);
		}

		return hashes;
	}

	void DisplayService::LoadCustomIcons()
	{
		static constexpr std::array<std::uint32_t, Icons.size()> IconHashes = GetCustomIconHashes();
		static_assert(AreHashesUnique(IconHashes), "Hashes of icon IDs are not unique");

		for (std::size_t i = 0uz; i < Icons.size(); ++i)
		{
			const auto& [iconId, icon] = Icons[i];
			const std::string_view bigIconId = icon.bigIcon;
			const std::string_view smallIconId = icon.smallIcon;
			const HICON bigIcon = bigIconId.empty() ? nullptr : LoadIconA(applicationModule, bigIconId.data());
			const HICON smallIcon = smallIconId.empty() ? nullptr : LoadIconA(applicationModule, smallIconId.data());

			if ((!bigIconId.empty() && !bigIcon) || (!smallIconId.empty() && !smallIcon)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "Invalid icon: '{}'.", iconId);
				continue;
			}

			PONY_LOG(logService, Log::LogType::Info, "Icon ID: '{}'; Big Icon: '0x{:X}'; Small Icon: '0x{:X}'.",
				iconId, reinterpret_cast<std::uintptr_t>(bigIcon), reinterpret_cast<std::uintptr_t>(smallIcon));
			windowIconContainer.AddIcon(IconHashes[i], iconId, WindowIconSet{.bigIcon = bigIcon, .smallIcon = smallIcon});
		}
	}

	void DisplayService::SetIcon(const HWND window, const std::optional<std::size_t>& iconIndex) const noexcept
	{
		if (iconIndex)
		{
			const auto& [bigIcon, smallIcon] = windowIconContainer.IconSet(*iconIndex);
			SendMessageA(window, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(bigIcon));
			SendMessageA(window, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(smallIcon));
		}
		else
		{
			SendMessageA(window, WM_SETICON, ICON_BIG, LPARAM{0});
			SendMessageA(window, WM_SETICON, ICON_SMALL, LPARAM{0});
		}
	}

	constexpr std::array<std::uint32_t, Cursors.size()> DisplayService::GetCustomCursorHashes() noexcept
	{
		std::array<std::uint32_t, Cursors.size()> hashes;
		for (std::size_t i = 0uz; i < hashes.size(); ++i)
		{
			hashes[i] = Hash::FNV1a32(Cursors[i].first);
		}

		return hashes;
	}

	void DisplayService::LoadCustomCursors()
	{
		static constexpr std::array<std::uint32_t, Cursors.size()> CursorHashes = GetCustomCursorHashes();
		static_assert(AreHashesUnique(CursorHashes), "Hashes of cursor IDs are not unique");

		for (std::size_t i = 0uz; i < Cursors.size(); ++i)
		{
			const auto [cursorId, cursorName] = Cursors[i];
			const HCURSOR cursor = cursorName.empty() ? nullptr : LoadCursorA(applicationModule, cursorName.data());

			if (!cursorName.empty() && !cursor) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "Invalid cursor: '{}'.", cursorId);
				continue;
			}

			PONY_LOG(logService, Log::LogType::Info, "Cursor ID: '{}'; Cursor: '0x{:X}'.", cursorId, reinterpret_cast<std::uintptr_t>(cursor));
			cursorContainer.AddCursor(CursorHashes[i], cursorId, cursor);
		}
	}

	void DisplayService::UpdateCursor() const noexcept
	{
		const HCURSOR cursor = currentCursor ? cursorContainer.Cursor(*currentCursor) : defaultCursor;
		if (!SetCursor(cursor))
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to update cursor shape.");
		}
	}

	void DisplayService::UpdateCursorClipping() const noexcept
	{
		try
		{
			if (const HWND activeWindow = ::GetActiveWindow())
			{
				if (cursorClipping && cursorClipping->first == activeWindow)
				{
					const RECT windowClientRect = GetWindowClientRect(cursorClipping->first);
					const LONG clientWidth = windowClientRect.right - windowClientRect.left;
					const LONG clientHeight = windowClientRect.bottom - windowClientRect.top;
					const Math::CornerRect<float>& clipping = cursorClipping->second;
					RECT clippingRect;
					clippingRect.left = static_cast<LONG>(clientWidth * clipping.Position().X()) + windowClientRect.left;
					clippingRect.top = static_cast<LONG>(clientHeight * clipping.Position().Y()) + windowClientRect.top;
					clippingRect.right = static_cast<LONG>(clientWidth * clipping.Size().X()) + clippingRect.left;
					clippingRect.bottom = static_cast<LONG>(clientHeight * clipping.Size().Y()) + clippingRect.top;
					if (!ClipCursor(&clippingRect)) [[unlikely]]
					{
						PONY_LOG(logService, Log::LogType::Error, "Failed to set cursor clipping. Error code: '0x{:X}'.", GetLastError());
					}
				}
				else
				{
					if (!ClipCursor(nullptr)) [[unlikely]]
					{
						PONY_LOG(logService, Log::LogType::Error, "Failed to remove cursor clipping. Error code: '0x{:X}'.", GetLastError());
					}
				}
			}
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On updating cursor clipping.");
		}
	}

	std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> DisplayService::CalculateCursorPosition() const noexcept
	{
		try
		{
			const DWORD cursor = GetMessagePos();
			const auto cursorPoint = POINT
			{
				.x = static_cast<short>(LOWORD(cursor)),
				.y = static_cast<short>(HIWORD(cursor))
			};
			const HWND windowUnderCursor = WindowFromPoint(cursorPoint);
			if (!windowUnderCursor)
			{
				return std::nullopt;
			}
			const std::size_t windowIndex = windowContainer.IndexOf(windowUnderCursor);
			if (windowIndex >= windowContainer.Size())
			{
				return std::nullopt;
			}
			const RECT windowClientRect = GetWindowClientRect(windowUnderCursor);
			if (!PtInRect(&windowClientRect, cursorPoint))
			{
				return std::nullopt;
			}

			const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(windowIndex));
			const auto cursorPosition = Math::Vector2<std::uint32_t>(
				static_cast<std::uint32_t>(cursorPoint.x - windowClientRect.left),
				static_cast<std::uint32_t>(cursorPoint.y - windowClientRect.top));
			return std::pair(windowHandle, cursorPosition);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting cursor position.");
			return std::nullopt;
		}
	}

	void DisplayService::UpdateCursorPosition() noexcept
	{
		const std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>> position = CalculateCursorPosition();
		if (cursorPosition != position)
		{
			cursorPosition = position;
			ObserveCursorPositionChanged(cursorPosition);
		}
	}

	void DisplayService::UpdateDisplays() noexcept
	{
		try
		{
			PONY_LOG(logService, Log::LogType::Info, "Updating display info...");
			const std::shared_ptr<Application::IBuffer> buffer = application->CreateBuffer(1024uz);
			const auto [displayPaths, displayModes] = GetDisplayPaths(*buffer);
			UpdateDisplayConnections(displayPaths);
			UpdateDisplayInfos(displayPaths, displayModes);
			PONY_LOG(logService, Log::LogType::Info, "Updating display info done.");
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On updating displays.");
		}
	}

	std::pair<std::span<const DISPLAYCONFIG_PATH_INFO>, std::span<const DISPLAYCONFIG_MODE_INFO>> DisplayService::GetDisplayPaths(Application::IBuffer& buffer)
	{
		std::span<DISPLAYCONFIG_PATH_INFO> displayPaths;
		std::span<DISPLAYCONFIG_MODE_INFO> displayModes;

		LONG result;
		UINT32 pathCount = 0u;
		UINT32 modeCount = 0u;
		do
		{
			constexpr UINT32 flags = QDC_ONLY_ACTIVE_PATHS | QDC_VIRTUAL_MODE_AWARE | QDC_VIRTUAL_REFRESH_RATE_AWARE;

			result = GetDisplayConfigBufferSizes(flags, &pathCount, &modeCount);
			if (result != ERROR_SUCCESS) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to get display count: Result = '0x{:X}'", result));
			}

			const std::size_t bufferSize = Memory::CalculateBufferSize<DISPLAYCONFIG_MODE_INFO>(modeCount) +
				Memory::CalculateBufferSize<DISPLAYCONFIG_PATH_INFO, DISPLAYCONFIG_MODE_INFO>(pathCount);
			buffer.EnsureSize(bufferSize);
			auto arena = Memory::Arena(buffer.Span());
			displayModes = arena.AllocateArray<DISPLAYCONFIG_MODE_INFO>(modeCount);
			displayPaths = arena.AllocateArray<DISPLAYCONFIG_PATH_INFO>(pathCount);

			result = QueryDisplayConfig(flags, &pathCount, displayPaths.data(), &modeCount, displayModes.data(), nullptr);
		} while (result == ERROR_INSUFFICIENT_BUFFER);
		if (result != ERROR_SUCCESS) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get display infos: Result = '0x{:X}'", result));
		}

		displayPaths = displayPaths.subspan(0uz, pathCount);
		displayModes = displayModes.subspan(0uz, modeCount);
		return std::pair(displayPaths, displayModes);
	}

	void DisplayService::UpdateDisplayConnections(const std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths) noexcept
	{
		for (std::size_t i = 0uz; i < displayContainer.Size(); ++i)
		{
			const DisplayID& id = displayContainer.DisplayID(i);
			const std::size_t index = IndexOfSource(displayPaths, id);
			const bool isConnected = index < displayPaths.size();
			const bool wasConnected = displayContainer.IsConnected(i);
			displayContainer.IsConnected(i, isConnected);

			if (isConnected != wasConnected)
			{
				ObserveDisplayConnectionChanged(GetDisplayHandle(displayContainer.Handle(i)), isConnected);
			}
		}
	}

	void DisplayService::UpdateDisplayInfos(const std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths, const std::span<const DISPLAYCONFIG_MODE_INFO> displayModes) noexcept
	{
		for (std::size_t i = 0uz; i < displayPaths.size(); ++i)
		{
			const DISPLAYCONFIG_PATH_INFO& displayPath = displayPaths[i];
			const auto displayId = DisplayID{.adapterId = displayPath.sourceInfo.adapterId, .id = displayPath.sourceInfo.id};

			if (IndexOfSource(displayPaths, displayId) != i)
			{
				continue;
			}

			try
			{
				const std::size_t index = displayContainer.IndexOf(displayId);
				const bool found = index < displayContainer.Size();
				if (!found)
				{
					displayContainer.Add(CreateDisplayHandle().id, displayId, true);
				}

				const DisplayHandle displayHandle = GetDisplayHandle(displayContainer.Handle(index));
				bool changed = GetDisplaySourceName(displayPath, displayContainer.SourceName(index));
				changed |= GetDisplaySourceState(displayPath, displayModes, displayContainer.SourceState(index));
				changed |= GetDisplayTargetStates(displayId, displayPaths, displayModes, displayContainer.TargetStates(index));

				if (!found)
				{
					ObserveDisplayAdded(displayHandle);
				}
				else if (changed)
				{
					ObserveDisplayInfoChanged(displayHandle);
				}
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On updating display info.");
			}
		}
	}

	bool DisplayService::GetDisplaySourceName(const DISPLAYCONFIG_PATH_INFO& displayPath, std::string& name) const noexcept
	{
		auto sourceName = DISPLAYCONFIG_SOURCE_DEVICE_NAME{};
		sourceName.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
		sourceName.header.size = sizeof(sourceName);
		sourceName.header.adapterId = displayPath.sourceInfo.adapterId;
		sourceName.header.id = displayPath.sourceInfo.id;
		if (const LONG result = DisplayConfigGetDeviceInfo(&sourceName.header); result != ERROR_SUCCESS) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get display source name. Result: '0x{:X}'.", result);
			return false;
		}

		bool changed = false;

		try
		{
			changed |= GetDisplayName(sourceName.viewGdiDeviceName, name);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting display source name.");
		}

		return changed;
	}

	bool DisplayService::GetDisplaySourceState(const DISPLAYCONFIG_PATH_INFO& displayPath, const std::span<const DISPLAYCONFIG_MODE_INFO> displayModes, 
		DisplaySourceState& state) noexcept
	{
		const bool virtualMode = displayPath.flags & DISPLAYCONFIG_PATH_SUPPORT_VIRTUAL_MODE;
		const UINT32 sourceModeIndex = virtualMode ? displayPath.sourceInfo.sourceModeInfoIdx : displayPath.sourceInfo.modeInfoIdx;
		const DISPLAYCONFIG_SOURCE_MODE& sourceMode = displayModes[sourceModeIndex].sourceMode;
		const DISPLAYCONFIG_RATIONAL& refreshRate = displayPath.targetInfo.refreshRate;
		const POINTL& position = sourceMode.position;

		const auto newResolution = Math::Vector2<std::uint32_t>(sourceMode.width, sourceMode.height);
		const auto newRefreshRate = Math::Rational<std::uint32_t>(refreshRate.Numerator, refreshRate.Denominator);

		const bool changed = state.resolution != newResolution || state.refreshRate != newRefreshRate;

		state.resolution = newResolution;
		state.refreshRate = newRefreshRate;
		state.position = Math::Vector2<LONG>(position.x, position.y);

		return changed;
	}

	bool DisplayService::GetDisplayTargetStates(const DisplayID& sourceId, const std::span<const DISPLAYCONFIG_PATH_INFO> displayPaths, 
		const std::span<const DISPLAYCONFIG_MODE_INFO> displayModes, std::vector<DisplayTargetState>& states) const noexcept
	{
		const std::size_t sourceCount = SourceCount(displayPaths, sourceId);
		bool changed = sourceCount != states.size();
		try
		{
			states.resize(sourceCount);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On resizing display target states.");
			return false;
		}

		for (std::size_t i = 0uz; i < sourceCount; ++i)
		{
			DisplayTargetState& state = states[i];
			const std::size_t index = IndexOfSource(displayPaths, sourceId, i);
			const DISPLAYCONFIG_PATH_INFO& displayPath = displayPaths[index];
			changed |= GetDisplayTargetBasicInfo(displayPath, displayModes, state);
			changed |= GetDisplayTargetName(displayPath, state);
			changed |= GetDisplayColorInfo(displayPath, state);
			changed |= GetDisplaySDRWhiteLevel(displayPath, state);
		}

		return changed;
	}

	bool DisplayService::GetDisplayTargetBasicInfo(const DISPLAYCONFIG_PATH_INFO& displayPath, const std::span<const DISPLAYCONFIG_MODE_INFO> displayModes, 
		DisplayTargetState& state) noexcept
	{
		const bool virtualMode = displayPath.flags & DISPLAYCONFIG_PATH_SUPPORT_VIRTUAL_MODE;
		const UINT32 targetModeIndex = virtualMode ? displayPath.targetInfo.targetModeInfoIdx : displayPath.targetInfo.modeInfoIdx;
		const DISPLAYCONFIG_TARGET_MODE& targetMode = displayModes[targetModeIndex].targetMode;
		const DISPLAYCONFIG_VIDEO_SIGNAL_INFO& signal = targetMode.targetVideoSignalInfo;
		const DISPLAYCONFIG_2DREGION& resolution = signal.activeSize;
		const DISPLAYCONFIG_RATIONAL& refreshRate = signal.vSyncFreq;

		const auto newResolution = Math::Vector2<std::uint32_t>(resolution.cx, resolution.cy);
		const auto newRefreshRate = Math::Rational<std::uint32_t>(refreshRate.Numerator, refreshRate.Denominator);

		const bool changed = state.resolution != newResolution || state.refreshRate != newRefreshRate;

		state.resolution = newResolution;
		state.refreshRate = newRefreshRate;

		return changed;
	}

	bool DisplayService::GetDisplayTargetName(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept
	{
		auto targetName = DISPLAYCONFIG_TARGET_DEVICE_NAME{};
		targetName.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
		targetName.header.size = sizeof(targetName);
		targetName.header.adapterId = displayPath.targetInfo.adapterId;
		targetName.header.id = displayPath.targetInfo.id;
		if (const LONG result = DisplayConfigGetDeviceInfo(&targetName.header); result != ERROR_SUCCESS) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get display target name. Result: '0x{:X}'.", result);
			return false;
		}

		bool changed = false;

		try
		{
			changed |= GetDisplayName(targetName.monitorDevicePath, state.name);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting display target name.");
		}
		try
		{
			changed |= GetDisplayName(targetName.monitorFriendlyDeviceName, state.friendlyName);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting display target friendly name.");
		}

		return changed;
	}

	bool DisplayService::GetDisplayColorInfo(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept
	{
		auto colorInfo = DISPLAYCONFIG_GET_ADVANCED_COLOR_INFO_2{};
		colorInfo.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_ADVANCED_COLOR_INFO_2;
		colorInfo.header.size = sizeof(colorInfo);
		colorInfo.header.adapterId = displayPath.targetInfo.adapterId;
		colorInfo.header.id = displayPath.targetInfo.id;
		if (const LONG result = DisplayConfigGetDeviceInfo(&colorInfo.header); result != ERROR_SUCCESS) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get display color info. Result: '0x{:X}'.", result);
			return false;
		}

		const ColorMode newColorMode = ToColorMode(colorInfo.activeColorMode);
		const std::uint8_t newBitsPerColorChannel = static_cast<std::uint8_t>(colorInfo.bitsPerColorChannel);

		const bool changed = state.colorMode != newColorMode || state.bitsPerColorChannel != newBitsPerColorChannel;

		state.colorMode = newColorMode;
		state.bitsPerColorChannel = newBitsPerColorChannel;

		return changed;
	}

	bool DisplayService::GetDisplaySDRWhiteLevel(const DISPLAYCONFIG_PATH_INFO& displayPath, DisplayTargetState& state) const noexcept
	{
		auto whiteInfo = DISPLAYCONFIG_SDR_WHITE_LEVEL{};
		whiteInfo.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL;
		whiteInfo.header.size = sizeof(whiteInfo);
		whiteInfo.header.adapterId = displayPath.targetInfo.adapterId;
		whiteInfo.header.id = displayPath.targetInfo.id;
		if (const LONG result = DisplayConfigGetDeviceInfo(&whiteInfo.header); result != ERROR_SUCCESS) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to get display SDR white level. Result: '0x{:X}'.", result);
			return false;
		}

		const float newWhiteLevel = static_cast<float>(static_cast<double>(whiteInfo.SDRWhiteLevel) / 1000. * 80.);
		const bool changed = state.sdrWhiteLevel != newWhiteLevel;
		state.sdrWhiteLevel = newWhiteLevel;
		return changed;
	}

	std::size_t DisplayService::IndexOfSource(const std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID) noexcept
	{
		for (std::size_t i = 0uz; i < paths.size(); ++i)
		{
			const DISPLAYCONFIG_PATH_INFO& path = paths[i];
			if (const auto id = DisplayID{ .adapterId = path.sourceInfo.adapterId, .id = path.sourceInfo.id }; id == displayID)
			{
				return i;
			}
		}

		return paths.size();
	}

	std::size_t DisplayService::IndexOfSource(const std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID, const std::size_t targetIndex) noexcept
	{
		for (std::size_t i = 0uz, count = 0uz; i < paths.size(); ++i)
		{
			const DISPLAYCONFIG_PATH_INFO& path = paths[i];
			const auto id = DisplayID{ .adapterId = path.sourceInfo.adapterId, .id = path.sourceInfo.id };
			count += id == displayID;
			if (count > targetIndex)
			{
				return i;
			}
		}

		return paths.size();
	}

	std::size_t DisplayService::SourceCount(const std::span<const DISPLAYCONFIG_PATH_INFO> paths, const DisplayID& displayID) noexcept
	{
		std::size_t count = 0uz;
		for (const DISPLAYCONFIG_PATH_INFO& path : paths)
		{
			count += DisplayID{ .adapterId = path.sourceInfo.adapterId, .id = path.sourceInfo.id } == displayID;
		}

		return count;
	}

	bool DisplayService::GetDisplayName(const std::wstring_view sourceName, std::string& name) const
	{
		const std::size_t nameSize = Text::GetStringSize(sourceName);
		const std::shared_ptr<Application::IBuffer> buffer = application->CreateBuffer(nameSize);
		auto arena = Memory::Arena(buffer->Span());
		const std::span<char> textProto = arena.AllocateArray<char>(nameSize);
		const std::size_t actualNameSize = Text::ConvertToString(sourceName, textProto);
		const auto text = std::string_view(textProto.data(), actualNameSize);

		if (text != name)
		{
			name = text;
			return true;
		}

		return false;
	}

	ColorMode DisplayService::ToColorMode(const DISPLAYCONFIG_ADVANCED_COLOR_MODE colorMode) noexcept
	{
		switch (colorMode)
		{
		case DISPLAYCONFIG_ADVANCED_COLOR_MODE_SDR:
			return ColorMode::SDR;
		case DISPLAYCONFIG_ADVANCED_COLOR_MODE_WCG:
			return ColorMode::WCG;
		case DISPLAYCONFIG_ADVANCED_COLOR_MODE_HDR:
			return ColorMode::HDR;
		default: [[unlikely]]
			assert(false && "Invalid color mode");
			return ColorMode::SDR;
		}
	}

	void DisplayService::ApplyWindowMode(const HWND windowHandle, const WindowMode& mode) const
	{
		std::visit(Utility::Overload
		{
			[&](const FullscreenWindowMode& fullscreen)
			{
				ApplyWindowMode(windowHandle, fullscreen);
			},
			[&](const WindowedWindowMode& windowed)
			{
				std::visit(Utility::Overload
				{
					[&](const ResizableWindowMode& resizable)
					{
						ApplyWindowMode(windowHandle, resizable);
					},
					[&](const NonResizableWindowMode& nonResizable)
					{
						ApplyWindowMode(windowHandle, nonResizable);
					}
				}, windowed.resizeMode);
			}
		}, mode);
	}

	void DisplayService::ApplyWindowMode(const HWND windowHandle, const FullscreenWindowMode& mode) const
	{
		const Math::CornerRect<int> clientRect = CalculateWindowRect(windowHandle, mode.displays);
		SetWindowRectAndStyle(windowHandle, clientRect, FullscreenStyle, WindowStyleEx, false);
	}

	void DisplayService::ApplyWindowMode(const HWND windowHandle, const ResizableWindowMode& mode)
	{
		Math::CornerRect<int> clientRect = ToCornerRect(GetWindowClientRect(windowHandle));

		if (mode.minSize)
		{
			const Math::Vector2<std::uint32_t>& size = *mode.minSize;
			ValidateSize(size);
			clientRect.Size(Math::Max(clientRect.Size(), static_cast<Math::Vector2<int>>(size)));
		}
		if (mode.maxSize)
		{
			const Math::Vector2<std::uint32_t>& size = *mode.maxSize;
			ValidateSize(size);
			clientRect.Size(Math::Min(clientRect.Size(), static_cast<Math::Vector2<int>>(size)));
		}
		if (mode.minSize && mode.maxSize)
		{
			if (mode.minSize->X() > mode.maxSize->X() || mode.minSize->Y() > mode.maxSize->Y()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid min/max size");
			}
		}

		SetWindowRectAndStyle(windowHandle, clientRect, WindowedStyle | ResizableStyle, WindowStyleEx, true);
	}

	void DisplayService::ApplyWindowMode(const HWND windowHandle, const NonResizableWindowMode& mode)
	{
		Math::CornerRect<int> clientRect = ToCornerRect(GetWindowClientRect(windowHandle));

		if (mode.size)
		{
			const Math::Vector2<std::uint32_t>& size = *mode.size;
			ValidateSize(size);
			clientRect.Size(static_cast<Math::Vector2<int>>(size));
		}

		SetWindowRectAndStyle(windowHandle, clientRect, WindowedStyle, WindowStyleEx, true);
	}

	Math::CornerRect<int> DisplayService::CalculateWindowRect(const HWND windowHandle, const std::span<const DisplayHandle> displays) const
	{
		if (displays.empty())
		{
			if (const HMONITOR monitor = MonitorFromWindow(windowHandle, MONITOR_DEFAULTTONEAREST)) [[likely]]
			{
				MONITORINFO monitorInfo;
				monitorInfo.cbSize = sizeof(monitorInfo);
				if (GetMonitorInfoA(monitor, &monitorInfo)) [[likely]]
				{
					return ToCornerRect(monitorInfo.rcMonitor);
				}
			}

			return Math::CornerRect<int>(Math::Vector2<int>(GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)));
		}
		
		auto min = Math::Vector2<int>(std::numeric_limits<int>::max());
		auto max = Math::Vector2<int>(std::numeric_limits<int>::min());
		for (const DisplayHandle display : displays)
		{
			assert(!IsInvalid(display) && "Invalid display handle.");
			const std::size_t index = displayContainer.IndexOf(display.id);
			if (index >= displayContainer.Size() || !displayContainer.IsConnected(index)) [[unlikely]]
			{
				throw std::invalid_argument("Invalid display handle");
			}

			const DisplaySourceState& state = displayContainer.SourceState(index);
			const auto displayMin = static_cast<Math::Vector2<int>>(state.position);
			const auto displayMax = displayMin + static_cast<Math::Vector2<int>>(state.resolution);
			min = Math::Min(min, displayMin);
			max = Math::Max(max, displayMax);
		}

		return Math::CornerRect<int>(min, max - min);
	}

	Math::CornerRect<int> DisplayService::AdjustWindowRect(const Math::CornerRect<int>& rect, const DWORD style, const DWORD styleEx, const UINT dpi, const bool fixPosition)
	{
		RECT nativeRect = ToNativeRect(rect);
		if (!AdjustWindowRectExForDpi(&nativeRect, style, FALSE, styleEx, dpi)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to adjust window rect: Error code = '0x{:X}'", GetLastError()));
		}

		if (fixPosition)
		{
			if (const HMONITOR monitor = MonitorFromPoint(ToNativePoint(rect.Position()), MONITOR_DEFAULTTONEAREST)) [[likely]]
			{
				MONITORINFO monitorInfo;
				monitorInfo.cbSize = sizeof(monitorInfo);
				if (GetMonitorInfoA(monitor, &monitorInfo)) [[likely]]
				{
					const Math::Vector2<LONG> offset = Math::Max(
						Math::Vector2<LONG>(monitorInfo.rcMonitor.left - nativeRect.left, monitorInfo.rcMonitor.top - nativeRect.top),
						Math::Vector2<LONG>::Zero());
					nativeRect.left += offset.X();
					nativeRect.top += offset.Y();
					nativeRect.right += offset.X();
					nativeRect.bottom += offset.Y();
				}
			}
		}

		return ToCornerRect(nativeRect);
	}

	RECT DisplayService::GetWindowRect(const HWND windowHandle)
	{
		RECT rect;
		if (!::GetWindowRect(windowHandle, &rect)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get window rect: Error code = '0x{:X}'", GetLastError()));
		}

		return rect;
	}

	void DisplayService::SetWindowRect(const HWND windowHandle, const Math::CornerRect<int>& rect)
	{
		constexpr UINT flags = SWP_NOZORDER | SWP_NOSENDCHANGING;
		if (!SetWindowPos(windowHandle, HWND_TOP, rect.Position().X(), rect.Position().Y(), rect.Size().X(), rect.Size().Y(), flags)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set window rect: Error code = '0x{:X}'", GetLastError()));
		}
	}

	RECT DisplayService::GetWindowClientRect(const HWND windowHandle)
	{
		RECT rect;
		if (!GetClientRect(windowHandle, &rect)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get window client rect: Error code = '0x{:X}'", GetLastError()));
		}

		auto point = POINT{.x = rect.left, .y = rect.top};
		if (!ClientToScreen(windowHandle, &point)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to convert window client position to screen position: Error code = '0x{:X}'", GetLastError()));
		}

		const LONG width = rect.right - rect.left;
		const LONG height = rect.bottom - rect.top;
		rect.left = point.x;
		rect.top = point.y;
		rect.right = point.x + width;
		rect.bottom = point.y + height;

		return rect;
	}

	UINT DisplayService::GetDPI(const HWND windowHandle)
	{
		const UINT dpi = GetDpiForWindow(windowHandle);
		if (!dpi) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get window DPI: Error code = '0x{:X}'", GetLastError()));
		}

		return dpi;
	}

	std::pair<DWORD, DWORD> DisplayService::GetWindowStyle(const HWND windowHandle)
	{
		SetLastError(ERROR_SUCCESS);

		const LONG_PTR style = GetWindowLongPtrA(windowHandle, GWL_STYLE);
		if (!style) [[unlikely]]
		{
			if (const DWORD error = GetLastError(); error != ERROR_SUCCESS) [[likely]]
			{
				throw std::runtime_error(std::format("Failed to get style: Error code = '0x{:X}'", error));
			}
		}

		const LONG_PTR styleEx = GetWindowLongPtrA(windowHandle, GWL_EXSTYLE);
		if (!styleEx) [[unlikely]]
		{
			if (const DWORD error = GetLastError(); error != ERROR_SUCCESS) [[likely]]
			{
				throw std::runtime_error(std::format("Failed to get style ex: Error code = '0x{:X}'", error));
			}
		}

		return std::pair(static_cast<DWORD>(style), static_cast<DWORD>(styleEx));
	}

	void DisplayService::SetWindowStyle(const HWND windowHandle, const DWORD style, const DWORD styleEx)
	{
		SetLastError(ERROR_SUCCESS);

		if (!SetWindowLongPtrA(windowHandle, GWL_STYLE, style)) [[unlikely]]
		{
			if (const DWORD error = GetLastError(); error != ERROR_SUCCESS) [[likely]]
			{
				throw std::runtime_error(std::format("Failed to set style: Error code = '0x{:X}'", error));
			}
		}

		if (!SetWindowLongPtrA(windowHandle, GWL_EXSTYLE, styleEx)) [[unlikely]]
		{
			if (const DWORD error = GetLastError(); error != ERROR_SUCCESS) [[likely]]
			{
				throw std::runtime_error(std::format("Failed to set style ex: Error code = '0x{:X}'", error));
			}
		}
	}

	void DisplayService::SetWindowRectAndStyle(const HWND windowHandle, const Math::CornerRect<int>& clientRect, const DWORD style, const DWORD styleEx, const bool fixPosition)
	{
		const UINT dpi = GetDPI(windowHandle);
		const Math::CornerRect<int> windowRect = AdjustWindowRect(clientRect, style, styleEx, dpi, fixPosition);
		SetWindowStyle(windowHandle, style, styleEx);
		SetWindowRect(windowHandle, windowRect);

		if (const UINT newDpi = GetDPI(windowHandle); newDpi != dpi)
		{
			const Math::CornerRect<int> newWindowRect = AdjustWindowRect(clientRect, style, styleEx, newDpi, fixPosition);
			SetWindowRect(windowHandle, newWindowRect);
		}
	}

	WindowState DisplayService::MakeWindowState(const WindowParams& windowParams) noexcept
	{
		return WindowState
		{
			.positionSizeMode = MakePositionSizeMode(windowParams.mode),
			.quitOnDestroy = windowParams.quitOnDestroy
		};
	}

	PositionSizeMode DisplayService::MakePositionSizeMode(const WindowMode& mode) noexcept
	{
		return std::visit<PositionSizeMode>(Utility::Overload
		{
			[](const FullscreenWindowMode&) noexcept
			{
				return FullscreenPositionSizeMode{};
			},
			[](const WindowedWindowMode& windowed) noexcept
			{
				return std::visit<PositionSizeMode>(Utility::Overload
				{
					[](const ResizableWindowMode& resizable) noexcept
					{
						return WindowedPositionSizeMode
						{
							.minSize = resizable.minSize ? static_cast<Math::Vector2<int>>(*resizable.minSize) : std::optional<Math::Vector2<int>>(),
							.maxSize = resizable.maxSize ? static_cast<Math::Vector2<int>>(*resizable.maxSize) : std::optional<Math::Vector2<int>>()
						};
					},
					[](const NonResizableWindowMode&) noexcept
					{
						return WindowedPositionSizeMode
						{
							.minSize = std::nullopt,
							.maxSize = std::nullopt
						};
					}
				}, windowed.resizeMode);
			}
		}, mode);
	}

	SHORT DisplayService::GetKeyState(const KeyCode keyCode) noexcept
	{
		switch (keyCode)
		{
		case KeyCode::A:
		case KeyCode::B:
		case KeyCode::C:
		case KeyCode::D:
		case KeyCode::E:
		case KeyCode::F:
		case KeyCode::G:
		case KeyCode::H:
		case KeyCode::I:
		case KeyCode::J:
		case KeyCode::K:
		case KeyCode::L:
		case KeyCode::M:
		case KeyCode::N:
		case KeyCode::O:
		case KeyCode::P:
		case KeyCode::Q:
		case KeyCode::R:
		case KeyCode::S:
		case KeyCode::T:
		case KeyCode::U:
		case KeyCode::V:
		case KeyCode::W:
		case KeyCode::X:
		case KeyCode::Y:
		case KeyCode::Z:
			return ::GetKeyState(int{'A'} + (static_cast<int>(keyCode) - static_cast<int>(KeyCode::A)));
		case KeyCode::Number0:
		case KeyCode::Number1:
		case KeyCode::Number2:
		case KeyCode::Number3:
		case KeyCode::Number4:
		case KeyCode::Number5:
		case KeyCode::Number6:
		case KeyCode::Number7:
		case KeyCode::Number8:
		case KeyCode::Number9:
			return ::GetKeyState(int{'0'} + (static_cast<int>(keyCode) - static_cast<int>(KeyCode::Number0)));
		case KeyCode::Enter:
			return ::GetKeyState(VK_RETURN);
		case KeyCode::Escape:
			return ::GetKeyState(VK_ESCAPE);
		case KeyCode::Backspace:
			return ::GetKeyState(VK_BACK);
		case KeyCode::Tab:
			return ::GetKeyState(VK_TAB);
		case KeyCode::Space:
			return ::GetKeyState(VK_SPACE);
		case KeyCode::Dash:
			return ::GetKeyState(VK_OEM_MINUS);
		case KeyCode::Equals:
			return ::GetKeyState(VK_OEM_PLUS);
		case KeyCode::LeftBrace:
			return ::GetKeyState(VK_OEM_4);
		case KeyCode::RightBrace:
			return ::GetKeyState(VK_OEM_6);
		case KeyCode::Backslash:
			return ::GetKeyState(VK_OEM_5);
		case KeyCode::Colon:
			return ::GetKeyState(VK_OEM_1);
		case KeyCode::Apostrophe:
			return ::GetKeyState(VK_OEM_7);
		case KeyCode::Tilde:
			return ::GetKeyState(VK_OEM_3);
		case KeyCode::Comma:
			return ::GetKeyState(VK_OEM_COMMA);
		case KeyCode::Period:
			return ::GetKeyState(VK_OEM_PERIOD);
		case KeyCode::Slash:
			return ::GetKeyState(VK_OEM_2);
		case KeyCode::Pipe:
			return ::GetKeyState(VK_OEM_102);
		case KeyCode::F1:
		case KeyCode::F2:
		case KeyCode::F3:
		case KeyCode::F4:
		case KeyCode::F5:
		case KeyCode::F6:
		case KeyCode::F7:
		case KeyCode::F8:
		case KeyCode::F9:
		case KeyCode::F10:
		case KeyCode::F11:
		case KeyCode::F12:
		case KeyCode::F13:
		case KeyCode::F14:
		case KeyCode::F15:
		case KeyCode::F16:
		case KeyCode::F17:
		case KeyCode::F18:
		case KeyCode::F19:
		case KeyCode::F20:
		case KeyCode::F21:
		case KeyCode::F22:
		case KeyCode::F23:
		case KeyCode::F24:
			return ::GetKeyState(VK_F1 + (static_cast<int>(keyCode) - static_cast<int>(KeyCode::F1)));
		case KeyCode::Insert:
			return ::GetKeyState(VK_INSERT);
		case KeyCode::Delete:
			return ::GetKeyState(VK_DELETE);
		case KeyCode::Home:
			return ::GetKeyState(VK_HOME);
		case KeyCode::End:
			return ::GetKeyState(VK_END);
		case KeyCode::PageUp:
			return ::GetKeyState(VK_PRIOR);
		case KeyCode::PageDown:
			return ::GetKeyState(VK_NEXT);
		case KeyCode::Ctrl:
			return ::GetKeyState(VK_CONTROL);
		case KeyCode::Alt:
			return ::GetKeyState(VK_MENU);
		case KeyCode::Shift:
			return ::GetKeyState(VK_SHIFT);
		case KeyCode::CapsLock:
			return ::GetKeyState(VK_CAPITAL);
		case KeyCode::ScrollLock:
			return ::GetKeyState(VK_SCROLL);
		case KeyCode::NumLock:
			return ::GetKeyState(VK_NUMLOCK);
		case KeyCode::ArrowLeft:
			return ::GetKeyState(VK_LEFT);
		case KeyCode::ArrowRight:
			return ::GetKeyState(VK_RIGHT);
		case KeyCode::ArrowDown:
			return ::GetKeyState(VK_DOWN);
		case KeyCode::ArrowUp:
			return ::GetKeyState(VK_UP);
		case KeyCode::Divide:
			return ::GetKeyState(VK_DIVIDE);
		case KeyCode::Multiply:
			return ::GetKeyState(VK_MULTIPLY);
		case KeyCode::Subtract:
			return ::GetKeyState(VK_SUBTRACT);
		case KeyCode::Add:
			return ::GetKeyState(VK_ADD);
		case KeyCode::Numpad0:
		case KeyCode::Numpad1:
		case KeyCode::Numpad2:
		case KeyCode::Numpad3:
		case KeyCode::Numpad4:
		case KeyCode::Numpad5:
		case KeyCode::Numpad6:
		case KeyCode::Numpad7:
		case KeyCode::Numpad8:
		case KeyCode::Numpad9:
			return ::GetKeyState(VK_NUMPAD0 + (static_cast<int>(keyCode) - static_cast<int>(KeyCode::Numpad0)));
		case KeyCode::Decimal:
			return ::GetKeyState(VK_DECIMAL);
		case KeyCode::Separator:
			return ::GetKeyState(VK_SEPARATOR);
		case KeyCode::Clear:
			return ::GetKeyState(VK_CLEAR);
		case KeyCode::Print:
			return ::GetKeyState(VK_SNAPSHOT);
		case KeyCode::Pause:
			return ::GetKeyState(VK_PAUSE);
		case KeyCode::Break:
			return ::GetKeyState(VK_CANCEL);
		default: [[unlikely]]
			assert(false && "Invalid key code.");
			return 0;
		}
	}

	SHORT DisplayService::GetKeyState(const MouseButton button) noexcept
	{
		switch (button)
		{
		case MouseButton::Left:
			return ::GetKeyState(VK_LBUTTON);
		case MouseButton::Right:
			return ::GetKeyState(VK_RBUTTON);
		case MouseButton::Middle:
			return ::GetKeyState(VK_MBUTTON);
		case MouseButton::X1:
			return ::GetKeyState(VK_XBUTTON1);
		case MouseButton::X2:
			return ::GetKeyState(VK_XBUTTON2);
		default: [[unlikely]]
			assert(false && "Invalid mouse button.");
			return 0;
		}
	}

	KeyModifierMask DisplayService::GetCurrentModifierMask() noexcept
	{
		constexpr std::underlying_type_t<KeyModifierMask> modifierCount = std::countr_one(std::to_underlying(KeyModifierMask::All));

		auto modifiers = KeyModifierMask::None;
		for (std::underlying_type_t<KeyModifierMask> i = 0u; i < modifierCount; ++i)
		{
			const bool modifierState = HIBYTE(GetKeyState(ToKeyCode(static_cast<KeyModifier>(i))));
			modifiers |= static_cast<KeyModifierMask>(static_cast<std::underlying_type_t<KeyModifierMask>>(modifierState) << i);
		}

		return modifiers;
	}

	ToggleKeyMask DisplayService::GetCurrentToggleMask() noexcept
	{
		constexpr std::underlying_type_t<ToggleKeyMask> toggleCount = std::countr_one(std::to_underlying(ToggleKeyMask::All));

		auto toggles = ToggleKeyMask::None;
		for (std::underlying_type_t<ToggleKeyMask> i = 0u; i < toggleCount; ++i)
		{
			const bool toggleState = LOBYTE(GetKeyState(ToKeyCode(static_cast<ToggleKey>(i))));
			toggles |= static_cast<ToggleKeyMask>(static_cast<std::underlying_type_t<ToggleKeyMask>>(toggleState) << i);
		}

		return toggles;
	}

	std::optional<KeyCode> DisplayService::ToEngineKeyCode(const WPARAM keyCode) noexcept
	{
		switch (keyCode)
		{
		case VK_CANCEL:
			return KeyCode::Break;
		case VK_BACK:
			return KeyCode::Backspace;
		case VK_TAB:
			return KeyCode::Tab;
		case VK_CLEAR:
			return KeyCode::Clear;
		case VK_RETURN:
			return KeyCode::Enter;
		case VK_SHIFT:
			return KeyCode::Shift;
		case VK_CONTROL:
			return KeyCode::Ctrl;
		case VK_MENU:
			return KeyCode::Alt;
		case VK_PAUSE:
			return KeyCode::Pause;
		case VK_CAPITAL:
			return KeyCode::CapsLock;
		case VK_ESCAPE:
			return KeyCode::Escape;
		case VK_SPACE:
			return KeyCode::Space;
		case VK_PRIOR:
			return KeyCode::PageUp;
		case VK_NEXT:
			return KeyCode::PageDown;
		case VK_END:
			return KeyCode::End;
		case VK_HOME:
			return KeyCode::Home;
		case VK_LEFT:
			return KeyCode::ArrowLeft;
		case VK_UP:
			return KeyCode::ArrowUp;
		case VK_RIGHT:
			return KeyCode::ArrowRight;
		case VK_DOWN:
			return KeyCode::ArrowDown;
		case VK_SNAPSHOT:
			return KeyCode::Print;
		case VK_INSERT:
			return KeyCode::Insert;
		case VK_DELETE:
			return KeyCode::Delete;
		case 0x30:
		case 0x31:
		case 0x32:
		case 0x33:
		case 0x34:
		case 0x35:
		case 0x36:
		case 0x37:
		case 0x38:
		case 0x39:
			return static_cast<KeyCode>(static_cast<WPARAM>(KeyCode::Number0) + (keyCode - 0x30));
		case 0x41:
		case 0x42:
		case 0x43:
		case 0x44:
		case 0x45:
		case 0x46:
		case 0x47:
		case 0x48:
		case 0x49:
		case 0x4A:
		case 0x4B:
		case 0x4C:
		case 0x4D:
		case 0x4E:
		case 0x4F:
		case 0x50:
		case 0x51:
		case 0x52:
		case 0x53:
		case 0x54:
		case 0x55:
		case 0x56:
		case 0x57:
		case 0x58:
		case 0x59:
		case 0x5A:
			return static_cast<KeyCode>(static_cast<WPARAM>(KeyCode::A) + (keyCode - 0x41));
		case VK_NUMPAD0:
		case VK_NUMPAD1:
		case VK_NUMPAD2:
		case VK_NUMPAD3:
		case VK_NUMPAD4:
		case VK_NUMPAD5:
		case VK_NUMPAD6:
		case VK_NUMPAD7:
		case VK_NUMPAD8:
		case VK_NUMPAD9:
			return static_cast<KeyCode>(static_cast<WPARAM>(KeyCode::Numpad0) + (keyCode - VK_NUMPAD0));
		case VK_MULTIPLY:
			return KeyCode::Multiply;
		case VK_ADD:
			return KeyCode::Add;
		case VK_SEPARATOR:
			return KeyCode::Separator;
		case VK_SUBTRACT:
			return KeyCode::Subtract;
		case VK_DECIMAL:
			return KeyCode::Decimal;
		case VK_DIVIDE:
			return KeyCode::Divide;
		case VK_F1:
		case VK_F2:
		case VK_F3:
		case VK_F4:
		case VK_F5:
		case VK_F6:
		case VK_F7:
		case VK_F8:
		case VK_F9:
		case VK_F10:
		case VK_F11:
		case VK_F12:
		case VK_F13:
		case VK_F14:
		case VK_F15:
		case VK_F16:
		case VK_F17:
		case VK_F18:
		case VK_F19:
		case VK_F20:
		case VK_F21:
		case VK_F22:
		case VK_F23:
		case VK_F24:
			return static_cast<KeyCode>(static_cast<WPARAM>(KeyCode::F1) + (keyCode - VK_F1));
		case VK_NUMLOCK:
			return KeyCode::NumLock;
		case VK_SCROLL:
			return KeyCode::ScrollLock;
		case VK_OEM_1:
			return KeyCode::Colon;
		case VK_OEM_PLUS:
			return KeyCode::Equals;
		case VK_OEM_COMMA:
			return KeyCode::Comma;
		case VK_OEM_MINUS:
			return KeyCode::Dash;
		case VK_OEM_PERIOD:
			return KeyCode::Period;
		case VK_OEM_2:
			return KeyCode::Slash;
		case VK_OEM_3:
			return KeyCode::Tilde;
		case VK_OEM_4:
			return KeyCode::LeftBrace;
		case VK_OEM_5:
			return KeyCode::Backslash;
		case VK_OEM_6:
			return KeyCode::RightBrace;
		case VK_OEM_7:
			return KeyCode::Apostrophe;
		case VK_OEM_102:
			return KeyCode::Pipe;
		default: [[unlikely]]
			return std::nullopt;
		}
	}

	void DisplayService::ObserveDisplayAdded(const DisplayHandle displayHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnDisplayAdded(displayHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on display added.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveDisplayConnectionChanged(const DisplayHandle displayHandle, const bool isConnected) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnDisplayConnectionChanged(displayHandle, isConnected);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on display connection changed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveDisplayInfoChanged(const DisplayHandle displayHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnDisplayInfoChanged(displayHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on display info changed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveWindowCreated(const WindowHandle windowHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnWindowCreated(windowHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on window created.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveWindowDestroyed(const WindowHandle windowHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnWindowDestroyed(windowHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on window destroyed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveActiveWindowChanged(const std::optional<WindowHandle> windowHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnActiveWindowChanged(windowHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on active window changed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveFocusedWindowChanged(const std::optional<WindowHandle> windowHandle) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnFocusedWindowChanged(windowHandle);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on focused window changed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveWindowResized(const WindowHandle windowHandle, const Math::Vector2<std::uint32_t>& size, const bool minimized) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnWindowResized(windowHandle, size, minimized);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on window resized.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveWindowDPIChanged(const WindowHandle windowHandle, const std::uint32_t dpi) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnWindowDPIChanged(windowHandle, dpi);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on window dpi changed.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveKeyInput(const WindowHandle windowHandle, const KeyInput keyInput) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnKeyInput(windowHandle, keyInput);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on key input.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveCharacterInput(const WindowHandle windowHandle, const std::string_view character) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnCharacterInput(windowHandle, character);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on character input.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveMouseButtonInput(const WindowHandle windowHandle, const MouseButtonInput buttonInput) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnMouseButtonInput(windowHandle, buttonInput);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on mouse button input.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveMouseWheelInput(const WindowHandle windowHandle, const MouseWheelInput wheelInput) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnMouseWheelInput(windowHandle, wheelInput);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on mouse wheel input.", typeid(*observer).name());
			}
		}
	}

	void DisplayService::ObserveCursorPositionChanged(const std::optional<std::pair<WindowHandle, Math::Vector2<std::uint32_t>>>& position) const noexcept
	{
		for (IDisplayObserver* const observer : observers)
		{
			try
			{
				observer->OnCursorPositionChanged(position);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on cursor position changed.", typeid(*observer).name());
			}
		}
	}

	Math::CornerRect<int> DisplayService::ToCornerRect(const RECT& rect) noexcept
	{
		const auto position = Math::Vector2<int>(static_cast<int>(rect.left), static_cast<int>(rect.top));
		const auto size = Math::Vector2<int>(static_cast<int>(rect.right - rect.left), static_cast<int>(rect.bottom - rect.top));
		return Math::CornerRect<int>(position, size);
	}

	RECT DisplayService::ToNativeRect(const Math::CornerRect<int>& rect) noexcept
	{
		const auto leftTop = static_cast<Math::Vector2<LONG>>(rect.Position());
		const auto rightBottom = leftTop + static_cast<Math::Vector2<LONG>>(rect.Size());
		return RECT
		{
			.left = leftTop.X(),
			.top = leftTop.Y(),
			.right = rightBottom.X(),
			.bottom = rightBottom.Y()
		};
	}

	Math::Vector2<int> DisplayService::ToVector(const POINT& point) noexcept
	{
		return Math::Vector2<int>(static_cast<int>(point.x), static_cast<int>(point.y));
	}

	POINT DisplayService::ToNativePoint(const Math::Vector2<int>& point) noexcept
	{
		return POINT{.x = point.X(), .y = point.Y()};
	}

	void DisplayService::ValidateSize(const Math::Vector2<std::uint32_t>& size)
	{
		if (size.X() < MinWindowSize.X() || size.X() > MaxWindowSize.X() ||
			size.Y() < MinWindowSize.Y() || size.Y() > MaxWindowSize.Y()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid window size");
		}
	}

	LRESULT DisplayService::MessageProc(const HWND hwnd, const UINT msg, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (msg == WM_CREATE) [[unlikely]]
		{
			if (const auto displayService = static_cast<DisplayService*>(reinterpret_cast<const CREATESTRUCTA*>(lParam)->lpCreateParams)) [[likely]]
			{
				SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(displayService));
				return 0;
			}
			
			return -1;
		}

		if (const auto displayService = reinterpret_cast<DisplayService*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA))) [[likely]]
		{
			switch (msg)
			{
			case WM_DISPLAYCHANGE:
				return displayService->ObserveDisplayChange(wParam, lParam);
			default:
				break;
			}
		}

		return DefWindowProcA(hwnd, msg, wParam, lParam);
	}

	LRESULT DisplayService::ObserveDisplayChange(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		UpdateDisplays();
		return 0;
	}

	LRESULT DisplayService::WindowProc(const HWND hwnd, const UINT msg, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (msg == WM_CREATE) [[unlikely]]
		{
			if (const auto createParam = static_cast<const WindowCreateParam*>(reinterpret_cast<const CREATESTRUCTA*>(lParam)->lpCreateParams)) [[likely]]
			{
				if (createParam->displayService) [[likely]]
				{
					SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(createParam->displayService));
					return createParam->displayService->ObserveCreate(hwnd, wParam, lParam);
				}
				
			}
			
			return -1;
		}

		if (const auto displayService = reinterpret_cast<DisplayService*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA))) [[likely]]
		{
			switch (msg)
			{
			case WM_DESTROY: [[unlikely]]
				return displayService->ObserveDestroy(hwnd, wParam, lParam);
			case WM_ACTIVATEAPP:
				return displayService->ObserveActivateApplication(hwnd, wParam, lParam);
			case WM_ACTIVATE:
				return displayService->ObserveActivate(hwnd, wParam, lParam);
			case WM_SETFOCUS:
				return displayService->ObserveSetFocus(hwnd, wParam, lParam);
			case WM_KILLFOCUS:
				return displayService->ObserveKillFocus(hwnd, wParam, lParam);
			case WM_GETMINMAXINFO:
				return displayService->ObserveGetMinMaxInfo(hwnd, wParam, lParam);
			case WM_MOVE:
				return displayService->ObserveMove(hwnd, wParam, lParam);
			case WM_SIZE:
				return displayService->ObserveSize(hwnd, wParam, lParam);
			case WM_DPICHANGED:
				return displayService->ObserveDPIChanged(hwnd, wParam, lParam);
			case WM_ERASEBKGND:
				return displayService->ObserveEraseBackground(hwnd, wParam, lParam);
			case WM_PAINT:
				return displayService->ObservePaint(hwnd, wParam, lParam);
			case WM_SETCURSOR:
				return displayService->ObserveSetCursor(hwnd, wParam, lParam);
			case WM_NCLBUTTONDOWN:
				return displayService->ObserveNonClientLeftMouseButtonDown(hwnd, wParam, lParam);
			case WM_KEYDOWN:
			case WM_SYSKEYDOWN:
				return displayService->ObserveKey(hwnd, wParam, lParam, true);
			case WM_KEYUP:
			case WM_SYSKEYUP:
				return displayService->ObserveKey(hwnd, wParam, lParam, false);
			case WM_CHAR:
				return displayService->ObserveChar(hwnd, wParam, lParam);
			case WM_LBUTTONDOWN:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Left, true, false);
			case WM_LBUTTONUP:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Left, false, false);
			case WM_LBUTTONDBLCLK:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Left, true, true);
			case WM_RBUTTONDOWN:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Right, true, false);
			case WM_RBUTTONUP:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Right, false, false);
			case WM_RBUTTONDBLCLK:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Right, true, true);
			case WM_MBUTTONDOWN:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Middle, true, false);
			case WM_MBUTTONUP:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Middle, false ,false);
			case WM_MBUTTONDBLCLK:
				return displayService->ObserveMouseButton(hwnd, wParam, lParam, MouseButton::Middle, true, true);
			case WM_XBUTTONDOWN:
				return displayService->ObserveMouseXButton(hwnd, wParam, lParam, true, false);
			case WM_XBUTTONUP:
				return displayService->ObserveMouseXButton(hwnd, wParam, lParam, false, false);
			case WM_XBUTTONDBLCLK:
				return displayService->ObserveMouseXButton(hwnd, wParam, lParam, true, true);
			case WM_MOUSEWHEEL:
				return displayService->ObserveMouseWheel(hwnd, wParam, lParam, MouseWheel::Vertical);
			case WM_MOUSEHWHEEL:
				return displayService->ObserveMouseWheel(hwnd, wParam, lParam, MouseWheel::Horizontal);
			case WM_MOUSEMOVE:
				return displayService->ObserveMouseMove(hwnd, wParam, lParam);
			default:
				break;
			}
		}

		return DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	LRESULT DisplayService::ObserveCreate(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		const auto createParam = static_cast<const WindowCreateParam*>(reinterpret_cast<const CREATESTRUCTA*>(lParam)->lpCreateParams);
		if (IsInvalid(createParam->windowHandle) || !createParam->params) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to create window due to invalid create param.");
			return -1;
		}

		try
		{
			windowContainer.Add(createParam->windowHandle.id, hwnd, MakeWindowState(*createParam->params));
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On window registration.");
			return -1;
		}

		try
		{
			ApplyWindowMode(hwnd, createParam->params->mode);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On applying window mode.");
			windowContainer.Remove(windowContainer.IndexOf(hwnd));
			return -1;
		}

		PONY_LOG(logService, Log::LogType::Info, "Window created. Handle: '0x{:X}'; Native Handle: '0x{:X}'.", createParam->windowHandle.id, reinterpret_cast<std::uintptr_t>(hwnd));
		ObserveWindowCreated(createParam->windowHandle);

		UpdateCursorPosition();

		return 0;
	}

	LRESULT DisplayService::ObserveDestroy(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle handle = GetWindowHandle(windowContainer.Handle(index));
			const bool quitOnDestroy = windowContainer.State(index).quitOnDestroy;
			PONY_LOG(logService, Log::LogType::Info, "Window destroyed. Handle: '0x{:X}'; Native Handle: '0x{:X}'.", handle.id, reinterpret_cast<std::uintptr_t>(hwnd));
			ObserveWindowDestroyed(handle);
			windowContainer.Remove(index);

			if (quitOnDestroy)
			{
				PostQuitMessage(0);
			}
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window destroyed. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		if (cursorClipping && cursorClipping->first == hwnd)
		{
			cursorClipping = std::nullopt;
			UpdateCursorClipping();
		}

		UpdateCursorPosition();

		return 0;
	}

	LRESULT DisplayService::ObserveActivateApplication(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (!wParam)
		{
			if (!ClipCursor(nullptr)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Error, "Failed to remove cursor clipping on application deactivation. Error code: '0x{:X}'.", GetLastError());
			}
		}

		return 0;
	}

	LRESULT DisplayService::ObserveActivate(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (cursorClipping && cursorClipping->first == hwnd)
		{
			UpdateCursorClipping();
		}

		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle handle = GetWindowHandle(windowContainer.Handle(index));
			const bool active = wParam != WA_INACTIVE;
			PONY_LOG(logService, Log::LogType::Info, "Window active status changed. Handle: '0x{:X}'; Native Handle: '0x{:X}'; Active: '{}'.",
				handle.id, reinterpret_cast<std::uintptr_t>(hwnd), active);
			ObserveActiveWindowChanged(active ? handle : std::optional<WindowHandle>());
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window active status changed. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		UpdateCursorPosition();

		return 0;
	}

	LRESULT DisplayService::ObserveSetFocus(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		return ObserveFocusChanged(hwnd, wParam, lParam, true);
	}

	LRESULT DisplayService::ObserveKillFocus(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		return ObserveFocusChanged(hwnd, wParam, lParam, false);
	}

	LRESULT DisplayService::ObserveFocusChanged(const HWND hwnd, const WPARAM wParam, const LPARAM lParam, const bool inFocus) const noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle handle = GetWindowHandle(windowContainer.Handle(index));
			PONY_LOG(logService, Log::LogType::Info, "Window focus status changed. Handle: '0x{:X}'; Native Handle: '0x{:X}'; HasFocus: '{}'.",
				handle.id, reinterpret_cast<std::uintptr_t>(hwnd), inFocus);
			ObserveFocusedWindowChanged(inFocus ? handle : std::optional<WindowHandle>());
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window focus status changed. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveGetMinMaxInfo(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowState& state = windowContainer.State(index);
			if (std::holds_alternative<WindowedPositionSizeMode>(state.positionSizeMode))
			{
				const WindowedPositionSizeMode& mode = std::get<WindowedPositionSizeMode>(state.positionSizeMode);
				const auto minMaxInfo = reinterpret_cast<MINMAXINFO*>(lParam);

				if (mode.minSize)
				{
					minMaxInfo->ptMinTrackSize = ToNativePoint(*mode.minSize);
				}

				if (mode.maxSize)
				{
					const Math::Vector2<int>& size = *mode.maxSize;
					minMaxInfo->ptMaxTrackSize = ToNativePoint(size);
					const Math::Vector2<int> maxPos = ToVector(minMaxInfo->ptMaxPosition);
					const Math::Vector2<int> maxSize = ToVector(minMaxInfo->ptMaxSize);
					const Math::Vector2<int> newSize = Math::Min(maxSize, size);
					minMaxInfo->ptMaxPosition = ToNativePoint(maxPos + (maxSize - newSize) / 2);
					minMaxInfo->ptMaxSize = ToNativePoint(newSize);
				}
			}
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on GetMinMaxInfo. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveMove(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (cursorClipping && cursorClipping->first == hwnd)
		{
			UpdateCursorClipping();
		}

		UpdateCursorPosition();

		return 0;
	}

	LRESULT DisplayService::ObserveSize(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (cursorClipping && cursorClipping->first == hwnd)
		{
			UpdateCursorClipping();
		}

		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle handle = GetWindowHandle(windowContainer.Handle(index));
			const UINT width = LOWORD(lParam);
			const UINT height = HIWORD(lParam);
			const auto size = Math::Vector2<std::uint32_t>(width, height);
			const bool isMinimized = wParam == SIZE_MINIMIZED;
			ObserveWindowResized(handle, size, isMinimized);
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on Size. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		UpdateCursorPosition();

		return 0;
	}

	LRESULT DisplayService::ObserveDPIChanged(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle handle = GetWindowHandle(windowContainer.Handle(index));
			const UINT dpi = LOWORD(wParam);
			PONY_LOG(logService, Log::LogType::Info, "Window DPI changed. Handle: '0x{:X}'; Native Handle: '0x{:X}'; DPI: '{}'.",
				handle.id, reinterpret_cast<std::uintptr_t>(hwnd), dpi);
			ObserveWindowDPIChanged(handle, dpi);
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on DPIChanged. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveEraseBackground(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		return 1;
	}

	LRESULT DisplayService::ObservePaint(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (!ValidateRect(hwnd, nullptr)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to validate rect. Error code: '0x{:X}'.", GetLastError());
		}

		return 0;
	}

	LRESULT DisplayService::ObserveSetCursor(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (LOWORD(lParam) == HTCLIENT)
		{
			UpdateCursor();
			return TRUE;
		}

		return DefWindowProcW(hwnd, WM_SETCURSOR, wParam, lParam);
	}

	LRESULT DisplayService::ObserveNonClientLeftMouseButtonDown(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) const noexcept
	{
		if (cursorClipping && cursorClipping->first == hwnd)
		{
			SetActiveWindow(hwnd);
			return 0;
		}

		return DefWindowProcW(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
	}

	LRESULT DisplayService::ObserveKey(const HWND hwnd, const WPARAM wParam, const LPARAM lParam, const bool down) const noexcept
	{
		if (const std::optional<KeyCode> keyCode = ToEngineKeyCode(wParam)) [[likely]]
		{
			if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
			{
				const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(index));
				const bool wasDown = lParam & (1 << 30);

				ObserveKeyInput(windowHandle, KeyInput
				{
					.keyCode = *keyCode,
					.pressed = down,
					.repeat = down && wasDown,
					.modifiers = GetCurrentModifierMask(),
					.toggles = GetCurrentToggleMask()
				});
			}
			else [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on Key. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
			}
		}

		return 0;
	}

	LRESULT DisplayService::ObserveChar(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			WindowStatus& status = windowContainer.Status(index);

			if (const wchar_t symbol = static_cast<wchar_t>(wParam); IS_HIGH_SURROGATE(symbol))
			{
				status.highSurrogateInput = symbol;
			}
			else
			{
				try
				{
					std::array<wchar_t, 2> input;
					input[0] = status.highSurrogateInput;
					status.highSurrogateInput = L'\0';
					const bool isSurrogatePair = IS_SURROGATE_PAIR(input[0], symbol);
					input[isSurrogatePair] = symbol;

					std::array<char, 4> processedInput;
					const auto inputView = std::wstring_view(input.data(), isSurrogatePair + 1uz);
					const std::size_t length = Text::ConvertToString(inputView, processedInput);
					const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(index));
					const auto processedInputView = std::string_view(processedInput.data(), length);
					ObserveCharacterInput(windowHandle, processedInputView);
				}
				catch (...)
				{
					PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On processing Char.");
				}
			}
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on Char. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveMouseButton(const HWND hwnd, const WPARAM wParam, const LPARAM lParam, 
		const MouseButton button, const bool down, const bool doubleClick) const noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(index));
			ObserveMouseButtonInput(windowHandle, MouseButtonInput
			{
				.button = button,
				.pressed = down,
				.doubleClick = doubleClick,
				.modifiers = GetCurrentModifierMask(),
				.toggles = GetCurrentToggleMask()
			});
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on MouseButton. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveMouseXButton(const HWND hwnd, const WPARAM wParam, const LPARAM lParam, const bool down, const bool doubleClick) const noexcept
	{
		switch (GET_XBUTTON_WPARAM(wParam))
		{
		case XBUTTON1:
			(void)ObserveMouseButton(hwnd, wParam, lParam, MouseButton::X1, down, doubleClick);
			break;
		case XBUTTON2:
			(void)ObserveMouseButton(hwnd, wParam, lParam, MouseButton::X2, down, doubleClick);
			break;
		default:
			break;
		}

		return TRUE;
	}

	LRESULT DisplayService::ObserveMouseWheel(const HWND hwnd, const WPARAM wParam, const LPARAM lParam, const MouseWheel wheel) const noexcept
	{
		if (const std::size_t index = windowContainer.IndexOf(hwnd); index < windowContainer.Size()) [[likely]]
		{
			const WindowHandle windowHandle = GetWindowHandle(windowContainer.Handle(index));
			const float delta = static_cast<float>(GET_WHEEL_DELTA_WPARAM(wParam)) / WHEEL_DELTA;
			ObserveMouseWheelInput(windowHandle, MouseWheelInput
			{
				.delta = delta,
				.wheel = wheel,
				.modifiers = GetCurrentModifierMask(),
				.toggles = GetCurrentToggleMask()
			});
		}
		else [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Warning, "Unregistered window processed on MouseWheel. Native handle: '0x{:X}'.", reinterpret_cast<std::uintptr_t>(hwnd));
		}

		return 0;
	}

	LRESULT DisplayService::ObserveMouseMove(const HWND hwnd, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		UpdateCursorPosition();
		return 0;
	}

	BOOL DisplayService::MonitorProc(const HMONITOR monitor, const HDC hdc, const LPRECT rect, const LPARAM userData) noexcept
	{
		const auto monitorProcUserData = reinterpret_cast<const MonitorProcUserData*>(userData);
		if (!monitorProcUserData || !monitorProcUserData->displayService || !monitorProcUserData->displayCount) [[unlikely]]
		{
			return FALSE;
		}

		const DisplayService& service = *monitorProcUserData->displayService;
		const DisplayContainer& displayContainer = service.displayContainer;
		const std::span<DisplayHandle> displays = monitorProcUserData->displays;
		std::size_t& displayCount = *monitorProcUserData->displayCount;

		MONITORINFOEXA monitorInfo;
		monitorInfo.cbSize = sizeof(monitorInfo);
		if (GetMonitorInfoA(monitor, &monitorInfo)) [[likely]]
		{
			if (const std::size_t index = displayContainer.IndexOf(monitorInfo.szDevice); index < displayContainer.Size()) [[likely]]
			{
				if (displays.size() > displayCount)
				{
					displays[displayCount] = service.GetDisplayHandle(displayContainer.Handle(index));
				}

				++displayCount;
			}
		}

		return TRUE;
	}
}
