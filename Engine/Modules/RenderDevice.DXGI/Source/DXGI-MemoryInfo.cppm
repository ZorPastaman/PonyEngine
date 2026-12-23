/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"

export module PonyEngine.RenderDevice.DXGI:MemoryInfo;

export namespace PonyEngine::RenderDevice::DXGI
{
	struct MemoryInfo final
	{
		UINT64 buffer;
		UINT64 usage;
	};
}
