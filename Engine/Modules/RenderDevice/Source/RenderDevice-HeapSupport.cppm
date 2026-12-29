/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:HeapSupport;

import :HeapType;
import :HostPageType;

export namespace PonyEngine::RenderDevice
{
	struct HeapSupport final
	{
		HeapTypeMask bufferHeapTypes = HeapTypeMask::None;
		HeapTypeMask textureHeapTypes = HeapTypeMask::None;
		std::optional<HostPageTypeMask> localHostPageTypes;
		std::optional<HostPageTypeMask> systemHostPageTypes;
	};
}
