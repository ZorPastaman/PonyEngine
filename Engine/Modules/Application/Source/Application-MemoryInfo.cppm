/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Application:MemoryInfo;

import std;

export namespace PonyEngine::Application
{
	/// @brief Memory info.
	struct MemoryInfo final
	{
		std::uintmax_t total = 0u; ///< Total memory in bytes.
		std::uintmax_t available = 0u; ///< Available memory in bytes.
	};
}
