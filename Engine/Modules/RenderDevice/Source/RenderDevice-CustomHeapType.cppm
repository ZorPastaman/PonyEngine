/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:CustomHeapType;

import :HostPageType;
import :MemoryPool;

export namespace PonyEngine::RenderDevice
{
	struct CustomHeapType final
	{
		MemoryPool memoryPool = MemoryPool::System;
		std::optional<HostPageType> hostPageType;
	};
}
