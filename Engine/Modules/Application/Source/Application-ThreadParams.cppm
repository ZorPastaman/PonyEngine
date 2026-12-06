/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Application:ThreadParams;

import std;

export namespace PonyEngine::Application
{
	/// @brief Thread parameters.
	struct ThreadParams final
	{
		std::optional<std::size_t> roleIndex; ///< Thread role index. If @p nullopt, a default role will be applied.
		std::move_only_function<bool(std::exception_ptr) noexcept> onBeginException; ///< Called if an exception is thrown before a main thread function. If it returns @a false, the thread won't execute its main function. Optional.
		std::move_only_function<void(std::exception_ptr) noexcept> onEndException; ///< Called if an exception is thrown after a main thread function. Optional.
	};
}
