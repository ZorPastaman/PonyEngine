/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BufferRequirements;

import std;

export namespace PonyEngine::RenderDevice
{
	struct CommittedBufferRequirements final
	{
		std::size_t minSize = 0uz;
		std::size_t maxSize = 0uz;
	};

	struct PlacedBufferRequirements final
	{
		std::size_t minSize = 0uz;
		std::size_t maxSize = 0uz;
		std::size_t alignment = 0uz;
	};

	struct ReservedBufferRequirements final
	{
		std::size_t minSize = 0uz;
		std::size_t maxSize = 0uz;
		std::size_t alignment = 0uz;
		std::size_t tileSize = 0uz;
	};

	struct BufferRequirements final
	{
		CommittedBufferRequirements committed;
		PlacedBufferRequirements placed;
		ReservedBufferRequirements reserved;
	};
}
