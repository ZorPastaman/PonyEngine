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

export module PonyEngine.Display.Impl.WinAPI:WindowIconContainer;

import std;

import PonyEngine.Log;

import :WindowIcon;
import :WindowIconList;

export namespace PonyEngine::Display
{
	class WindowIconContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(HMODULE applicationModule, const Log::ILogService* logService);
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(const WindowIconContainer& other) = default;
		[[nodiscard("Pure constructor")]]
		WindowIconContainer(WindowIconContainer&& other) noexcept = default;

		~WindowIconContainer() noexcept = default;

		[[nodiscard("Pure function")]]
		static HICON GetIcon(HMODULE applicationModule, const Log::ILogService* logService, const char* icon) noexcept;

		[[nodiscard("Pure function")]]
		std::span<const std::string_view> IconIds() const noexcept;

		[[nodiscard("Pure function")]]
		bool IsValid(const std::optional<std::string_view>& icon) const noexcept;
		void SetIcon(HWND windowHandle, const std::optional<std::string_view>& icon) const noexcept;

		WindowIconContainer& operator =(const WindowIconContainer&) = delete;
		WindowIconContainer& operator =(WindowIconContainer&& other) noexcept = default;

	private:
		struct IconSet final
		{
			HICON bigIcon;
			HICON smallIcon;
		};

		std::vector<std::string_view> iconIds;
		std::vector<IconSet> icons;
	};
}

namespace PonyEngine::Display
{
	WindowIconContainer::WindowIconContainer(const HMODULE applicationModule, const Log::ILogService* const logService)
	{
		iconIds.reserve(Icons.size());
		icons.reserve(Icons.size());

		for (const auto& [iconId, icon] : Icons)
		{
			const std::string_view bigIconId = icon.bigIcon;
			const std::string_view smallIconId = icon.smallIcon;
			const HICON bigIcon = bigIconId.empty() ? nullptr : LoadIconA(applicationModule, bigIconId.data());
			const HICON smallIcon = smallIconId.empty() ? nullptr : LoadIconA(applicationModule, smallIconId.data());

			if ((!bigIconId.empty() && !bigIcon) || (!smallIconId.empty() && !smallIcon)) [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "Invalid icon: '{}'.", iconId);
				continue;
			}

			iconIds.push_back(iconId);
			icons.push_back(IconSet{.bigIcon = bigIcon, .smallIcon = smallIcon});
		}
	}

	HICON WindowIconContainer::GetIcon(const HMODULE applicationModule, const Log::ILogService* const logService, const char* const icon) noexcept
	{
		if (!icon)
		{
			return nullptr;
		}

		const HICON loadedIcon = LoadIconA(applicationModule, icon);
		PONY_LOG_IF(!loadedIcon, logService, Log::LogType::Warning, "Invalid icon: '{}'.", icon);
		return loadedIcon;
	}

	std::span<const std::string_view> WindowIconContainer::IconIds() const noexcept
	{
		return iconIds;
	}

	bool WindowIconContainer::IsValid(const std::optional<std::string_view>& icon) const noexcept
	{
		return !icon || std::ranges::contains(iconIds, *icon);
	}

	void WindowIconContainer::SetIcon(const HWND windowHandle, const std::optional<std::string_view>& icon) const noexcept
	{
		if (icon)
		{
			const std::size_t index = std::ranges::find(iconIds, *icon) - iconIds.cbegin();
			assert(index < iconIds.size() && "Invalid icon");
			const auto& [bigIcon, smallIcon] = icons[index];
			SendMessageA(windowHandle, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(bigIcon));
			SendMessageA(windowHandle, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(smallIcon));
		}
		else
		{
			SendMessageA(windowHandle, WM_SETICON, ICON_BIG, LPARAM{0});
			SendMessageA(windowHandle, WM_SETICON, ICON_SMALL, LPARAM{0});
		}
	}
}
