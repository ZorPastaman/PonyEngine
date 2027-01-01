/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BufferProperties;

import std;

export namespace PonyEngine::RenderDevice
{
	struct BufferProperties final
	{
		std::size_t size = 0uz;
	};
}
