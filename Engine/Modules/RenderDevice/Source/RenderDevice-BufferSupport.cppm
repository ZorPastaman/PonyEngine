/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BufferSupport;

import std;

export namespace PonyEngine::RenderDevice
{
	struct BufferSupport final
	{
		std::size_t minCommittedBufferSize = 0uz;
		std::size_t maxCommittedBufferSize = 0uz;

		std::size_t minPlacedBufferSize = 0uz;
		std::size_t maxPlacedBufferSize = 0uz;

		std::size_t minReservedBufferSize = 0uz;
		std::size_t maxReservedBufferSize = 0uz;
	};
}
