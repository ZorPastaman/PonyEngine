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

export module PonyEngine.Application.Impl:IProcess;

import std;

import PonyEngine.Application;

export namespace PonyEngine::Application
{
	/// @brief Process.
	class IProcess
	{
		PONY_INTERFACE_BODY(IProcess)

		/// @brief Gets the process ID.
		/// @return Process ID.
		[[nodiscard("Pure function")]]
		virtual ProcessID ProcessID() const noexcept = 0;

		/// @brief Gets a current memory status.
		/// @return Memory status.
		[[nodiscard("Pure function")]]
		virtual MemoryStatus GetMemoryStatus() const = 0;

		/// @brief Gets a thread role count.
		/// @return Thread role count.
		[[nodiscard("Pure function")]]
		virtual std::size_t ThreadRoleCount() const noexcept = 0;
		/// @brief Gets a thread role.
		/// @param index Thread role index.
		/// @return Thread role.
		[[nodiscard("Pure function")]]
		virtual std::string_view ThreadRole(std::size_t index) const noexcept = 0;
		/// @brief Gets a thread role description.
		/// @param index Thread role index.
		/// @return Thread role description.
		[[nodiscard("Pure function")]]
		virtual std::string ThreadRoleDescription(std::size_t index) = 0;
		/// @brief Tries to find a thread role index.
		/// @param role Thread role.
		/// @return Thread role index or @p nullopt if not found.
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindThreadRole(std::string_view role) const noexcept = 0;
		/// @brief Creates a thread.
		/// @param func Thread function.
		/// @param params Thread parameters.
		/// @return Thread.
		/// @note The function is thread-safe.
		[[nodiscard("Pure function")]]
		virtual std::thread CreateThread(std::move_only_function<void()> func, ThreadParams params) = 0;

		/// @brief Creates a sleeper.
		/// @return Sleeper.
		/// @note The function is thread-safe.
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<ISleeper> CreateSleeper() = 0;
	};
}
