/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Body.h"

export module PonyEngine.RenderDevice:IDevice;

import std;

import :BufferProperties;
import :IAdapter;
import :IBuffer;
import :IObject;
import :ITexture;
import :HeapProperties;
import :TextureProperties;

export namespace PonyEngine::RenderDevice
{
	class IDevice : public IObject
	{
		PONY_INTERFACE_BODY(IDevice)

		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBuffer> CreateCommittedResource(const HeapProperties& heapProperties, const BufferProperties& bufferProperties) = 0;
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<ITexture> CreateCommittedResource(const HeapProperties& heapProperties, const TextureProperties& textureProperties) = 0;
	};
}
