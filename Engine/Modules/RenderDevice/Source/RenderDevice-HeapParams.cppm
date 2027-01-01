/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:HeapParams;

import std;

import :BufferUsage;
import :CustomHeapType;
import :HeapCreateOption;
import :HeapType;
import :TextureUsage;

export namespace PonyEngine::RenderDevice
{
	using HeapTypeVariant = std::variant<HeapType, CustomHeapType>;

	struct CommittedHeapParams final
	{
		HeapTypeVariant heapType = HeapType::Upload;
		HeapCreateOption options = HeapCreateOption::None;
	};

	struct HeapParams final
	{
		HeapTypeVariant heapType = HeapType::Upload;
		HeapCreateOption options = HeapCreateOption::None;
		BufferUsage bufferUsage = BufferUsage::None;
		TextureUsage textureUsage = TextureUsage::None;
	};
}
