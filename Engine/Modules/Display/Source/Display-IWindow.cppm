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

import :WindowHandle;
import :WindowMode;

export namespace PonyEngine::Display
{
	class IWindowObserver;

	class IWindow
	{
		PONY_INTERFACE_BODY(IWindow)

		[[nodiscard("Pure function")]]
		virtual WindowHandle Handle() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::type_index ModeType() const noexcept = 0;
		[[nodiscard("Pure function")]]
		bool InInFullscreenMode() const noexcept;
		[[nodiscard("Pure function")]]
		bool IsInWindowedMode() const noexcept;

		[[nodiscard("Pure function")]]
		virtual Math::Vector2<std::uint32_t> Size() const = 0;
		virtual void Size(const Math::Vector2<std::uint32_t>& size);
		[[nodiscard("Pure function")]]
		virtual std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> SizeLimits() const;
		virtual void SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max);

		virtual void AddObserver(IWindowObserver& observer) = 0;
		virtual void RemoveObserver(IWindowObserver& observer) = 0;
	};

	class IWindowObserver
	{
		PONY_INTERFACE_BODY(IWindowObserver)

		virtual void OnDestroyed(IWindow& window) {}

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

	void IWindow::Size(const Math::Vector2<std::uint32_t>& size)
	{
		throw std::logic_error("Not implemented");
	}

	std::pair<std::optional<Math::Vector2<std::uint32_t>>, std::optional<Math::Vector2<std::uint32_t>>> IWindow::SizeLimits() const
	{
		throw std::logic_error("Not implemented");
	}

	void IWindow::SizeLimits(const std::optional<Math::Vector2<std::uint32_t>>& min, const std::optional<Math::Vector2<std::uint32_t>>& max)
	{
		throw std::logic_error("Not implemented");
	}
}
