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

import :DisplayHandle;
import :DisplayInfo;
import :IDisplayObserver;
import :IWindow;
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
		virtual bool IsConnected(DisplayHandle displayHandle) const noexcept =0;
		/// @brief Gets a display source info.
		/// @param displayHandle Display handle. Must be valid.
		/// @return Display source info.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplaySourceInfo DisplaySourceInfo(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Gets a display target count.
		/// @param displayHandle Display handle. Must be valid.
		/// @return Display target count.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::size_t DisplayTargetCount(DisplayHandle displayHandle) const noexcept = 0;
		/// @brief Gets a display target info.
		/// @param displayHandle Display handle. Must be valid.
		/// @param targetIndex Target index.
		/// @return Display target info.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual DisplayTargetInfo DisplayTargetInfo(DisplayHandle displayHandle, std::size_t targetIndex) const noexcept = 0;

		/// @brief Gets a window support.
		/// @return Window support.
		[[nodiscard("Pure function")]]
		virtual struct WindowSupport WindowSupport() const noexcept = 0;
		/// @brief Creates a window.
		/// @param params Window parameters. Must contain only supported features.
		/// @return Window.
		/// @note The function must be called on a main thread.
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IWindow> CreateWindow(const WindowParams& params) = 0;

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
