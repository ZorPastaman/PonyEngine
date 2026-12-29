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
	struct BufferSizeRange final
	{
		std::size_t min = 0uz;
		std::size_t max = 0uz;
	};

	struct BufferSupport final
	{
		BufferSizeRange committed;
		BufferSizeRange placed;
		BufferSizeRange reserved;
	};
}
