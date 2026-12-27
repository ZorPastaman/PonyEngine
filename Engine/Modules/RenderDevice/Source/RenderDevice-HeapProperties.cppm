/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:HeapProperties;

import std;

import :CustomHeapType;
import :HeapCreationOption;
import :HeapType;

export namespace PonyEngine::RenderDevice
{
	using HeapTypeVariant = std::variant<HeapType, CustomHeapType>;

	struct HeapProperties final
	{
		HeapTypeVariant heapType = HeapType::Upload;
		HeapCreationOption options = HeapCreationOption::None;
	};
}
