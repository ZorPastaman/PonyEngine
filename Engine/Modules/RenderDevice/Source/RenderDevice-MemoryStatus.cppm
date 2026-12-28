/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:MemoryStatus;

import std;

export namespace PonyEngine::RenderDevice
{
	struct LocalMemoryInfo
	{
		std::uintmax_t size = 0ull;
		std::uintmax_t buffer = 0ull;
		std::uintmax_t usage = 0ull;
	};

	struct SystemMemoryInfo
	{
		std::uintmax_t dedicatedSize = 0ull;
		std::uintmax_t sharedSize = 0ull;
		std::uintmax_t buffer = 0ull;
		std::uintmax_t usage = 0ull;
	};

	struct MemoryStatus final
	{
		LocalMemoryInfo local;
		SystemMemoryInfo system;
	};
}
