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
		std::uint64_t size = 0ull;
		std::uint64_t buffer = 0ull;
		std::uint64_t usage = 0ull;
	};

	struct SystemMemoryInfo
	{
		std::uint64_t dedicatedSize = 0ull;
		std::uint64_t sharedSize = 0ull;
		std::uint64_t buffer = 0ull;
		std::uint64_t usage = 0ull;
	};

	struct MemoryStatus final
	{
		LocalMemoryInfo local;
		SystemMemoryInfo system;
	};
}
