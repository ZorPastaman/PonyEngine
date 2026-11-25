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

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

export module PonyEngine.Display.Impl.WinAPI:Window;

import std;

import PonyEngine.Application;
import PonyEngine.Display;
import PonyEngine.Log;
import PonyEngine.Math;
import PonyEngine.Utility;

import :DisplayContainer;
import :DisplayState;

export namespace PonyEngine::Display
{
	class Window final : public IWindow
	{
	public:
		static constexpr auto MinWindowSize = Math::Vector2<std::uint32_t>::Zero();
		static constexpr auto MaxWindowSize = Math::Vector2<std::uint32_t>(std::numeric_limits<int>::max());

		[[nodiscard("Pure constructor")]]
		Window(const Application::IApplication& application, const DisplayContainer& displayContainer, ATOM windowClass, HMODULE moduleHandle, const WindowParams& params);
		Window(const Window&) = delete;
		Window(Window&&) = delete;

		~Window() noexcept;

		[[nodiscard("Pure function")]]
		static WNDCLASSEXA MakeWindowClassDesc(HMODULE moduleHandle) noexcept;

		[[nodiscard("Pure function")]]
		virtual WindowHandle Handle() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual std::type_index ModeType() const noexcept override;
		virtual void SwitchMode(const WindowMode& mode) override;

		[[nodiscard("Pure function")]]
		virtual bool IsAlive() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual bool QuitOnDestroy() const override;
		virtual void QuitOnDestroy(bool quit) override;

		[[nodiscard("Pure function")]]
		virtual std::size_t Displays(std::span<DisplayHandle> displayHandles) const override;
		[[nodiscard("Pure function")]]
		virtual DisplayHandle MainDisplay() const override;
		[[nodiscard("Pure function")]]
		virtual std::uint32_t DPI() const override;

		[[nodiscard("Pure function")]]
		virtual bool IsShown() const override;
		virtual void Show(bool show) override;
		[[nodiscard("Pure function")]]
		virtual bool IsMinimized() const override;

		[[nodiscard("Pure function")]]
		virtual Math::Vector2<std::uint32_t> Size() const override;
		virtual void Size(const Math::Vector2<std::uint32_t>& size) override;
		[[nodiscard("Pure function")]]
		virtual std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> SizeLimits() const override;
		virtual void SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max) override;
		[[nodiscard("Pure function")]]
		virtual bool IsResizable() const override;
		virtual void IsResizable(bool isResizable) override;

		[[nodiscard("Pure function")]]
		virtual std::string_view Title() const override;
		virtual void Title(std::string_view title) override;

		virtual void AddObserver(IWindowObserver& observer) override;
		virtual void RemoveObserver(IWindowObserver& observer) override;

		Window& operator =(const Window&) = delete;
		Window& operator =(Window&&) = delete;

	private:
		struct FullscreenPositionSizeMode final
		{
		};
		struct WindowedPositionSizeMode final
		{
			std::optional<Math::Vector2<int>> minSize;
			std::optional<Math::Vector2<int>> maxSize;
		};
		using PositionSizeMode = std::variant<FullscreenPositionSizeMode, WindowedPositionSizeMode>;

		using MonitorProcUserData = std::tuple<const DisplayContainer&, std::span<DisplayHandle>, std::size_t&>;

		[[nodiscard("Pure function")]]
		static PositionSizeMode CalculatePositionSizeMode(const WindowMode& mode);

		[[nodiscard("Pure function")]]
		Math::CornerRect<int> CalculateClientRect(const WindowMode& mode) const;
		[[nodiscard("Pure function")]]
		Math::CornerRect<int> CalculateClientRect(const FullscreenWindowMode& mode) const;
		[[nodiscard("Pure function")]]
		static Math::CornerRect<int> CalculateClientRect(const WindowedWindowMode& mode);
		[[nodiscard("Pure function")]]
		static Math::Vector2<int> CalculateClientSize(const WindowedWindowMode& mode);

		[[nodiscard("Pure function")]]
		static Math::CornerRect<int> CalculateWindowRect(const Math::CornerRect<int>& clientRect, DWORD style, DWORD styleEx, UINT dpi);

		[[nodiscard("Pure function")]]
		static Math::CornerRect<int> ToCornerRect(const RECT& rect) noexcept;
		[[nodiscard("Pure function")]]
		static RECT ToRect(const Math::CornerRect<int>& rect) noexcept;

		[[nodiscard("Pure function")]]
		static std::pair<DWORD, DWORD> CalculateStyle(const WindowMode& mode) noexcept;
		[[nodiscard("Pure function")]]
		static std::pair<DWORD, DWORD> CalculateStyle(const FullscreenWindowMode& mode) noexcept;
		[[nodiscard("Pure function")]]
		static std::pair<DWORD, DWORD> CalculateStyle(const WindowedWindowMode& mode) noexcept;

		static BOOL CALLBACK MonitorProc(HMONITOR monitor, HDC hdc, LPRECT rect, LPARAM userData) noexcept;

		[[nodiscard("Pure function")]]
		Math::CornerRect<int> GetClientRect(bool getScreenPosition) const;
		[[nodiscard("Pure function")]]
		Math::CornerRect<int> GetWindowRect() const;
		void SetWindowRect(const Math::CornerRect<int>& rect);
		[[nodiscard("Pure function")]]
		UINT GetDPI() const;

		[[nodiscard("Pure function")]]
		std::pair<DWORD, DWORD> GetWindowStyle() const;
		void SetWindowStyle(DWORD style, DWORD styleEx);

		[[nodiscard("Must be returned to system")]]
		static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObserveCreate(WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObserveDestroy(WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObserveGetMinMaxInfo(WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObserveSize(WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObserveEraseBackground(WPARAM wParam, LPARAM lParam) noexcept;
		[[nodiscard("Must be used")]]
		LRESULT ObservePaint(WPARAM wParam, LPARAM lParam) noexcept;

		static constexpr DWORD ResizableStyle = WS_THICKFRAME | WS_MAXIMIZEBOX;
		static constexpr DWORD FullscreenStyle = WS_POPUP;
		static constexpr DWORD FullscreenStyleEx = WS_EX_APPWINDOW;
		static constexpr DWORD WindowedStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
		static constexpr DWORD WindowedStyleEx = WS_EX_APPWINDOW;

		const Application::IApplication* application;
		const Log::ILogService* logService;

		const DisplayContainer* displayContainer;

		HWND windowHandle;

		PositionSizeMode positionSizeMode;
		bool quitOnDestroy;

		std::vector<IWindowObserver*> observers;

		mutable std::string textBuffer;
	};
}

namespace PonyEngine::Display
{
	Window::Window(const Application::IApplication& application, const DisplayContainer& displayContainer, const ATOM windowClass, const HMODULE moduleHandle,
		const WindowParams& params) :
		application{&application},
		logService{this->application->FindInterface<Log::ILogService>()},
		displayContainer{&displayContainer},
		positionSizeMode(CalculatePositionSizeMode(params.mode)),
		quitOnDestroy{params.quitOnDestroy}
	{
		const Math::CornerRect<int> clientRect = CalculateClientRect(params.mode);
		const auto [style, styleEx] = CalculateStyle(params.mode);
		textBuffer = params.title ? *params.title : this->application->ProjectTitle();

		windowHandle = CreateWindowExA(styleEx, reinterpret_cast<LPCSTR>(windowClass), textBuffer.c_str(), style,
			clientRect.Position().X(), clientRect.Position().Y(), clientRect.Size().X(), clientRect.Size().Y(), nullptr, nullptr, moduleHandle, this);
		if (!windowHandle) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create window: Error code = '0x{:X}'", GetLastError()));
		}

		try
		{
			const UINT dpi = GetDpiForWindow(windowHandle);
			const Math::CornerRect<int> currentWindowRect = GetWindowRect();
			const Math::CornerRect<int> windowRect = CalculateWindowRect(currentWindowRect, style, styleEx, dpi);
			SetWindowRect(windowRect);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On adjusting window rect");
		}

		if (!params.hidden)
		{
			ShowWindow(windowHandle, SW_NORMAL);
		}
	}

	Window::~Window() noexcept
	{
		assert(observers.empty() && "Some window observers weren't removed.");

		if (IsWindow(windowHandle))
		{
			if (!DestroyWindow(windowHandle)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Error, "Failed to destroy window. Error code: '0x{:X}'.", GetLastError());
			}
		}
	}

	WNDCLASSEXA Window::MakeWindowClassDesc(const HMODULE moduleHandle) noexcept
	{
		return WNDCLASSEXA
		{
			.cbSize = sizeof(WNDCLASSEXA),
			.style = 0u,
			.lpfnWndProc = &WindowProc,
			.cbClsExtra = 0,
			.cbWndExtra = 0,
			.hInstance = moduleHandle,
			.hIcon = nullptr,
			.hCursor = nullptr,
			.hbrBackground = nullptr,
			.lpszMenuName = nullptr,
			.lpszClassName = "PonyEngineWindow",
			.hIconSm = nullptr
		};
	}

	WindowHandle Window::Handle() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return windowHandle;
	}

	std::type_index Window::ModeType() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return std::visit(Utility::Overload
		{
			[](const FullscreenPositionSizeMode& mode) noexcept
			{
				return std::type_index(typeid(FullscreenWindowMode));
			},
			[](const WindowedPositionSizeMode& mode) noexcept
			{
				return std::type_index(typeid(WindowedWindowMode));
			}
		}, positionSizeMode);
	}

	void Window::SwitchMode(const WindowMode& mode)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const PositionSizeMode positionSizeMode = CalculatePositionSizeMode(mode);
		const Math::CornerRect<int> currentRect = GetClientRect(true);
		Math::CornerRect<int> clientRect = CalculateClientRect(mode);
		bool forcedWindowPosition = false;
		if (clientRect.Position() == Math::Vector2<int>(CW_USEDEFAULT, CW_USEDEFAULT))
		{
			clientRect.Position(currentRect.Position());
			forcedWindowPosition = std::holds_alternative<FullscreenPositionSizeMode>(this->positionSizeMode);
		}
		if (clientRect.Size() == Math::Vector2<int>(CW_USEDEFAULT, CW_USEDEFAULT))
		{
			clientRect.Size(currentRect.Size());
		}
		const auto [style, styleEx] = CalculateStyle(mode);
		const UINT dpi = GetDPI();
		Math::CornerRect<int> windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
		if (forcedWindowPosition)
		{
			windowRect.Position(clientRect.Position());
		}

		SetWindowStyle(style, styleEx);
		try
		{
			SetWindowRect(windowRect);
			if (const UINT newDpi = GetDPI(); dpi != newDpi)
			{
				windowRect = CalculateWindowRect(clientRect, style, styleEx, newDpi);
				if (forcedWindowPosition)
				{
					windowRect.Position(clientRect.Position());
				}
				SetWindowRect(windowRect);
			}
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On setting window rect on switching mode.");
		}
		this->positionSizeMode = positionSizeMode;
	}

	bool Window::IsAlive() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return IsWindow(windowHandle);
	}

	bool Window::QuitOnDestroy() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return quitOnDestroy;
	}

	void Window::QuitOnDestroy(const bool quit)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		quitOnDestroy = quit;
	}

	std::size_t Window::Displays(const std::span<DisplayHandle> displayHandles) const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const RECT clientRect = ToRect(GetClientRect(true));
		std::size_t count = 0uz;
		const auto userData = MonitorProcUserData(*displayContainer, displayHandles, count);
		if (!EnumDisplayMonitors(nullptr, &clientRect, &MonitorProc, reinterpret_cast<LPARAM>(&userData))) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to enumerate display monitors: Error code = '0x{:X}'", GetLastError()));
		}

		return count;
	}

	DisplayHandle Window::MainDisplay() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		const HMONITOR monitor = MonitorFromWindow(windowHandle, MONITOR_DEFAULTTONULL);
		if (!monitor) [[unlikely]]
		{
			return DisplayHandle{};
		}

		auto monitorInfo = MONITORINFOEXA{};
		monitorInfo.cbSize = sizeof(monitorInfo);
		if (!GetMonitorInfoA(monitor, &monitorInfo)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get monitor info"));
		}

		const std::size_t displayIndex = displayContainer->IndexOf(monitorInfo.szDevice);
		return displayIndex < displayContainer->Size() ? displayContainer->Handle(displayIndex) : DisplayHandle{};
	}

	std::uint32_t Window::DPI() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return static_cast<std::uint32_t>(GetDPI());
	}

	bool Window::IsShown() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return IsWindowVisible(windowHandle);
	}

	void Window::Show(const bool show)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		ShowWindow(windowHandle, show ? SW_SHOW : SW_HIDE);
	}

	bool Window::IsMinimized() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return IsIconic(windowHandle);
	}

	Math::Vector2<std::uint32_t> Window::Size() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		return static_cast<Math::Vector2<std::uint32_t>>(GetClientRect(false).Size());
	}

	void Window::Size(const Math::Vector2<std::uint32_t>& size)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (!std::holds_alternative<WindowedPositionSizeMode>(positionSizeMode)) [[unlikely]]
		{
			throw std::logic_error("Invalid mode");
		}
		if (size.X() > MaxWindowSize.X() || size.Y() > MaxWindowSize.Y()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid window size");
		}

		const auto clientRect = GetClientRect(true);
		const UINT dpi = GetDPI();
		const auto [style, styleEx] = GetWindowStyle();
		const Math::CornerRect<int> windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
		SetWindowRect(windowRect);
	}

	std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> Window::SizeLimits() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (!std::holds_alternative<WindowedPositionSizeMode>(positionSizeMode)) [[unlikely]]
		{
			throw std::logic_error("Invalid mode");
		}

		const WindowedPositionSizeMode& mode = std::get<WindowedPositionSizeMode>(positionSizeMode);
		const std::optional<Math::Vector2<std::uint32_t>> min = mode.minSize 
			? static_cast<Math::Vector2<std::uint32_t>>(*mode.minSize) 
			: std::optional<Math::Vector2<std::uint32_t>>();
		const std::optional<Math::Vector2<std::uint32_t>> max = mode.maxSize
			? static_cast<Math::Vector2<std::uint32_t>>(*mode.maxSize)
			: std::optional<Math::Vector2<std::uint32_t>>();
		return std::pair(min, max);
	}

	void Window::SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (!std::holds_alternative<WindowedPositionSizeMode>(positionSizeMode)) [[unlikely]]
		{
			throw std::logic_error("Invalid mode");
		}
		if (min)
		{
			if (min->X() > MaxWindowSize.X() || min->Y() > MaxWindowSize.Y()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid min size");
			}
		}
		if (max)
		{
			if (max->X() > MaxWindowSize.X() || max->Y() > MaxWindowSize.Y()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid max size");
			}
		}
		if (min && max)
		{
			if (min->X() > max->X() || min->Y() > max->Y()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid min/max sizes");
			}
		}

		WindowedPositionSizeMode& mode = std::get<WindowedPositionSizeMode>(positionSizeMode);
		mode.minSize = min ? static_cast<Math::Vector2<int>>(*min) : std::optional<Math::Vector2<int>>();
		mode.maxSize = max ? static_cast<Math::Vector2<int>>(*max) : std::optional<Math::Vector2<int>>();

		try
		{
			Math::CornerRect<int> targetWindowRect = GetWindowRect();
			const auto [style, styleEx] = GetWindowStyle();
			const UINT dpi = GetDPI();
			const bool isMaximized = IsZoomed(windowHandle);

			bool applyNewRect = false;

			if (mode.minSize && !isMaximized)
			{
				const auto clientRect = Math::CornerRect<int>(Math::Vector2<int>(mode.minSize->X(), mode.minSize->Y()));
				const auto windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
				targetWindowRect.Size(Math::Max(targetWindowRect.Size(), *mode.minSize));
				applyNewRect |= targetWindowRect.Size().X() < windowRect.Size().X() || targetWindowRect.Size().Y() < windowRect.Size().Y();
			}

			if (mode.maxSize)
			{
				const auto clientRect = Math::CornerRect<int>(Math::Vector2<int>(mode.maxSize->X(), mode.maxSize->Y()));
				const auto windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
				targetWindowRect.Size(Math::Min(targetWindowRect.Size(), *mode.maxSize));
				applyNewRect |= targetWindowRect.Size().X() > windowRect.Size().X() || targetWindowRect.Size().Y() > windowRect.Size().Y();
			}

			if (applyNewRect)
			{
				SetWindowRect(targetWindowRect);
			}
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On applying new size limits.");
		}
	}

	bool Window::IsResizable() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (!std::holds_alternative<WindowedPositionSizeMode>(positionSizeMode)) [[unlikely]]
		{
			throw std::logic_error("Invalid mode");
		}

		const auto [style, styleEx] = GetWindowStyle();
		return style & ResizableStyle;
	}

	void Window::IsResizable(const bool isResizable)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		if (!std::holds_alternative<WindowedPositionSizeMode>(positionSizeMode)) [[unlikely]]
		{
			throw std::logic_error("Invalid mode");
		}

		const auto [style, styleEx] = GetWindowStyle();
		const DWORD modifiedStyle = isResizable ? style | ResizableStyle : style & ~ResizableStyle;
		SetWindowStyle(modifiedStyle, styleEx);
	}

	std::string_view Window::Title() const
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		SetLastError(ERROR_SUCCESS);

		const int length = GetWindowTextLengthA(windowHandle);
		if (length <= 0) [[unlikely]]
		{
			if (const DWORD errorCode = GetLastError(); errorCode != ERROR_SUCCESS) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to get window title length: ErrorCode = '0x{:X}'", errorCode));
			}
			return std::string_view();
		}

		const int bufferSize = length + 1;
		textBuffer.resize(bufferSize);
		const int actualLength = GetWindowTextA(windowHandle, textBuffer.data(), bufferSize);
		if (actualLength <= 0) [[unlikely]]
		{
			if (const DWORD errorCode = GetLastError(); errorCode != ERROR_SUCCESS) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to get window title: ErrorCode = '0x{:X}'", errorCode));
			}
			return std::string_view();
		}

		textBuffer.resize(actualLength);
		return textBuffer;
	}

	void Window::Title(const std::string_view title)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");

		textBuffer = title;
		if (!SetWindowTextA(windowHandle, textBuffer.c_str())) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set window title: ErrorCode = '0x{:X}'", GetLastError()));
		}
	}

	void Window::AddObserver(IWindowObserver& observer)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		observers.push_back(&observer);
	}

	void Window::RemoveObserver(IWindowObserver& observer)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread.");
		const auto position = std::ranges::find(observers, &observer);
		assert(position != observers.cend() && "Window observer not found.");
		observers.erase(position);
	}

	Window::PositionSizeMode Window::CalculatePositionSizeMode(const WindowMode& mode)
	{
		return std::visit<PositionSizeMode>(Utility::Overload
		{
			[](const FullscreenWindowMode& mode) noexcept
			{
				return FullscreenPositionSizeMode{};
			},
			[](const WindowedWindowMode& mode)
			{
				if (mode.minSize)
				{
					if (mode.minSize->X() > MaxWindowSize.X() || mode.minSize->Y() > MaxWindowSize.Y()) [[unlikely]]
					{
						throw std::invalid_argument("Invalid min size");
					}
				}
				if (mode.maxSize)
				{
					if (mode.maxSize->X() > MaxWindowSize.X() || mode.maxSize->Y() > MaxWindowSize.Y()) [[unlikely]]
					{
						throw std::invalid_argument("Invalid max size");
					}
				}
				if (mode.minSize && mode.maxSize)
				{
					if (mode.minSize->X() > mode.maxSize->X() || mode.minSize->Y() > mode.maxSize->Y()) [[unlikely]]
					{
						throw std::invalid_argument("Invalid min/max size");
					}
				}

				return WindowedPositionSizeMode
				{
					.minSize = mode.minSize ? static_cast<Math::Vector2<int>>(*mode.minSize) : std::optional<Math::Vector2<int>>(),
					.maxSize = mode.maxSize ? static_cast<Math::Vector2<int>>(*mode.maxSize) : std::optional<Math::Vector2<int>>(),
				};
			}
		}, mode);
	}

	Math::CornerRect<int> Window::CalculateClientRect(const WindowMode& mode) const
	{
		return std::visit(Utility::Overload
		{
			[this](const FullscreenWindowMode& mode) noexcept
			{
				return CalculateClientRect(mode);
			},
			[this](const WindowedWindowMode& mode) noexcept
			{
				return CalculateClientRect(mode);
			}
		}, mode);
	}

	Math::CornerRect<int> Window::CalculateClientRect(const FullscreenWindowMode& mode) const
	{
		if (mode.displays.empty()) [[unlikely]]
		{
			throw std::invalid_argument("No display set");
		}

		for (const DisplayHandle displayHandle : mode.displays)
		{
			assert(displayContainer->IndexOf(displayHandle) < displayContainer->Size() && "Invalid display handle.");
		}

		auto minCorner = Math::Vector2<int>(std::numeric_limits<int>::max());
		auto maxCorner = Math::Vector2<int>(std::numeric_limits<int>::min());
		for (const DisplayHandle displayHandle : mode.displays)
		{
			const DisplaySourceState& state = displayContainer->SourceState(displayHandle.id);
			const auto displayMinCorner = static_cast<Math::Vector2<int>>(state.position);
			const auto displayMaxCorner = displayMinCorner + static_cast<Math::Vector2<int>>(state.resolution);
			minCorner = Math::Min(minCorner, displayMinCorner);
			maxCorner = Math::Max(maxCorner, displayMaxCorner);
		}

		return Math::CornerRect<int>(minCorner, maxCorner - minCorner);
	}

	Math::CornerRect<int> Window::CalculateClientRect(const WindowedWindowMode& mode)
	{
		constexpr auto position = Math::Vector2<int>(CW_USEDEFAULT, CW_USEDEFAULT);
		return Math::CornerRect<int>(position, CalculateClientSize(mode));
	}

	Math::Vector2<int> Window::CalculateClientSize(const WindowedWindowMode& mode)
	{
		if (!mode.size)
		{
			return Math::Vector2<int>(CW_USEDEFAULT, CW_USEDEFAULT);
		}

		if (mode.size->X() > MaxWindowSize.X() || mode.size->Y() > MaxWindowSize.Y()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid window size");
		}

		return static_cast<Math::Vector2<int>>(*mode.size);
	}

	Math::CornerRect<int> Window::CalculateWindowRect(const Math::CornerRect<int>& clientRect, const DWORD style, const DWORD styleEx, const UINT dpi)
	{
		auto rect = ToRect(clientRect);
		if (!AdjustWindowRectExForDpi(&rect, style, FALSE, styleEx, dpi)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to adjust window rect: Error code = '0x{:X}'", GetLastError()));
		}

		return ToCornerRect(rect);
	}

	Math::CornerRect<int> Window::ToCornerRect(const RECT& rect) noexcept
	{
		return Math::CornerRect<int>(Math::Vector2<int>(static_cast<int>(rect.left), static_cast<int>(rect.top)),
			Math::Vector2<int>(static_cast<int>(rect.right - rect.left), static_cast<int>(rect.bottom - rect.top)));
	}

	RECT Window::ToRect(const Math::CornerRect<int>& rect) noexcept
	{
		return RECT
		{
			.left = rect.Position().X(),
			.top = rect.Position().Y(),
			.right = rect.Position().X() + rect.Size().X(),
			.bottom = rect.Position().Y() + rect.Size().Y()
		};
	}

	std::pair<DWORD, DWORD> Window::CalculateStyle(const WindowMode& mode) noexcept
	{
		return std::visit(Utility::Overload
		{
			[](const FullscreenWindowMode& mode) noexcept
			{
				return CalculateStyle(mode);
			},
			[](const WindowedWindowMode& mode) noexcept
			{
				return CalculateStyle(mode);
			}
		}, mode);
	}

	std::pair<DWORD, DWORD> Window::CalculateStyle(const FullscreenWindowMode& mode) noexcept
	{
		return std::pair(FullscreenStyle, FullscreenStyleEx);
	}

	std::pair<DWORD, DWORD> Window::CalculateStyle(const WindowedWindowMode& mode) noexcept
	{
		DWORD style = WindowedStyle;
		style |= mode.resizable ? ResizableStyle : 0;
		return std::pair(style, WindowedStyleEx);
	}

	BOOL Window::MonitorProc(const HMONITOR monitor, const HDC hdc, const LPRECT rect, const LPARAM userData) noexcept
	{
		const MonitorProcUserData& monitorProcUserData = *reinterpret_cast<const MonitorProcUserData*>(userData);
		const DisplayContainer& displayContainer = std::get<const DisplayContainer&>(monitorProcUserData);
		const std::span<DisplayHandle> displayHandles = std::get<std::span<DisplayHandle>>(monitorProcUserData);
		std::size_t& count = get<std::size_t&>(monitorProcUserData);

		MONITORINFOEXA monitorInfo;
		monitorInfo.cbSize = sizeof(monitorInfo);
		if (GetMonitorInfoA(monitor, &monitorInfo)) [[likely]]
		{
			const std::size_t index = displayContainer.IndexOf(monitorInfo.szDevice);
			if (index < displayContainer.Size()) [[likely]]
			{
				if (displayHandles.size() > count)
				{
					displayHandles[count] = displayContainer.Handle(index);
				}

				++count;
			}
		}

		return TRUE;
	}

	Math::CornerRect<int> Window::GetClientRect(const bool getScreenPosition) const
	{
		RECT rect;
		if (!::GetClientRect(windowHandle, &rect)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get client rect: Error code = '0x{:X}'", GetLastError()));
		}

		if (getScreenPosition)
		{
			auto clientPosition = POINT{.x = rect.left, .y = rect.top};
			if (!ClientToScreen(windowHandle, &clientPosition)) [[unlikely]]
			{
				throw std::runtime_error(std::format("Failed to get client position: Error code = '0x{:X}'", GetLastError()));
			}

			rect.right += clientPosition.x - rect.left;
			rect.bottom += clientPosition.y - rect.top;
			rect.left = clientPosition.x;
			rect.top = clientPosition.y;
		}

		return ToCornerRect(rect);
	}

	Math::CornerRect<int> Window::GetWindowRect() const
	{
		RECT rect;
		if (!::GetWindowRect(windowHandle, &rect)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get window rect: Error code = '0x{:X}'", GetLastError()));
		}

		return ToCornerRect(rect);
	}

	void Window::SetWindowRect(const Math::CornerRect<int>& rect)
	{
		if (!SetWindowPos(windowHandle, HWND_TOP, rect.Position().X(), rect.Position().Y(), rect.Size().X(), rect.Size().Y(), SWP_NOZORDER | SWP_NOSENDCHANGING)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set window rect: Error code = '0x{:X}'", GetLastError()));
		}
	}

	UINT Window::GetDPI() const
	{
		const UINT dpi = GetDpiForWindow(windowHandle);
		if (!dpi) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get window DPI: Error code = '0x{:X}'", GetLastError()));
		}

		return dpi;
	}

	std::pair<DWORD, DWORD> Window::GetWindowStyle() const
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

	void Window::SetWindowStyle(const DWORD style, const DWORD styleEx)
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

	LRESULT Window::WindowProc(const HWND hwnd, const UINT msg, const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (msg == WM_CREATE) [[unlikely]]
		{
			const auto window = static_cast<Window*>(reinterpret_cast<CREATESTRUCTA*>(lParam)->lpCreateParams);
			SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
		}

		if (const auto window = reinterpret_cast<Window*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA))) [[likely]]
		{
			switch (msg)
			{
			case WM_CREATE:
				return window->ObserveCreate(wParam, lParam);
			case WM_DESTROY:
				return window->ObserveDestroy(wParam, lParam);
			case WM_GETMINMAXINFO:
				return window->ObserveGetMinMaxInfo(wParam, lParam);
			case WM_SIZE:
				return window->ObserveSize(wParam, lParam);
			case WM_ERASEBKGND:
				return window->ObserveEraseBackground(wParam, lParam);
			case WM_PAINT:
				return window->ObservePaint(wParam, lParam);
			default:
				break;
			}
		}

		return DefWindowProcA(hwnd, msg, wParam, lParam);
	}

	LRESULT Window::ObserveCreate(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		return 0;
	}

	LRESULT Window::ObserveDestroy(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (quitOnDestroy)
		{
			PostQuitMessage(0);
		}

		for (IWindowObserver* const observer : observers)
		{
			try
			{
				observer->OnDestroyed(*this);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on window destruction.", typeid(*observer).name());
			}
		}

		return 0;
	}

	LRESULT Window::ObserveGetMinMaxInfo(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		const auto minMaxInfo = reinterpret_cast<MINMAXINFO*>(lParam);
		try
		{
			std::visit(Utility::Overload
			{
				[&](const FullscreenPositionSizeMode& mode)
				{
					const Math::CornerRect<int> windowRect = GetWindowRect();
					minMaxInfo->ptMaxSize = POINT{.x = windowRect.Size().X(), .y = windowRect.Size().Y()};
					minMaxInfo->ptMaxPosition = POINT{.x = windowRect.Position().X(), .y = windowRect.Position().Y()};
					minMaxInfo->ptMinTrackSize = POINT{.x = windowRect.Size().X(), .y = windowRect.Size().Y()};
					minMaxInfo->ptMaxTrackSize = POINT{.x = windowRect.Size().X(), .y = windowRect.Size().Y()};
				},
				[&](const WindowedPositionSizeMode& mode)
				{
					const auto [style, styleEx] = GetWindowStyle();
					const UINT dpi = GetDPI();

					if (mode.minSize)
					{
						const auto clientRect = Math::CornerRect<int>(Math::Vector2<int>(mode.minSize->X(), mode.minSize->Y()));
						const auto windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
						minMaxInfo->ptMinTrackSize = POINT{.x = windowRect.Size().X(), .y = windowRect.Size().Y()};
					}

					if (mode.maxSize)
					{
						const auto clientRect = Math::CornerRect<int>(Math::Vector2<int>(mode.maxSize->X(), mode.maxSize->Y()));
						const auto windowRect = CalculateWindowRect(clientRect, style, styleEx, dpi);
						const LONG maxWidth = std::min(minMaxInfo->ptMaxSize.x, static_cast<LONG>(windowRect.Size().X()));
						const LONG maxHeight = std::min(minMaxInfo->ptMaxSize.y, static_cast<LONG>(windowRect.Size().Y()));
						minMaxInfo->ptMaxPosition.x += (minMaxInfo->ptMaxSize.x - maxWidth) / 2;
						minMaxInfo->ptMaxPosition.y += (minMaxInfo->ptMaxSize.y - maxHeight) / 2;
						minMaxInfo->ptMaxTrackSize = POINT{.x = windowRect.Size().X(), .y = windowRect.Size().Y()};
					}
				}
			}, positionSizeMode);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On getting min max info.")
		}

		return 0;
	}

	LRESULT Window::ObserveSize(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		const bool minimized = wParam == SIZE_MINIMIZED;
		const WORD width = LOWORD(lParam);
		const WORD height = HIWORD(lParam);
		const auto size = Math::Vector2<std::uint32_t>(width, height);

		for (IWindowObserver* const observer : observers)
		{
			try
			{
				observer->OnSizeChanged(*this, size, minimized);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On calling '{}' on sizing.", typeid(*observer).name());
			}
		}

		return 0;
	}

	LRESULT Window::ObserveEraseBackground(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		return 1;
	}

	LRESULT Window::ObservePaint(const WPARAM wParam, const LPARAM lParam) noexcept
	{
		if (!ValidateRect(windowHandle, nullptr)) [[unlikely]]
		{
			PONY_LOG(logService, Log::LogType::Error, "Failed to validate rect. Error code: '0x{:X}'.", GetLastError());
		}

		return 0;
	}
}
