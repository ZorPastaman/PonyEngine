/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BufferRequirement;

import std;

export namespace PonyEngine::RenderDevice
{
	struct CommittedBufferRequirement final
	{
		std::size_t min = 0uz;
		std::size_t max = 0uz;
	};
}
