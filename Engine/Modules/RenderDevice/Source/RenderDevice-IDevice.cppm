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

import :BufferParams;
import :BufferUsage;
import :IAdapter;
import :IBuffer;
import :IObject;
import :HeapProperties;

export namespace PonyEngine::RenderDevice
{
	class IDevice : public IObject
	{
		PONY_INTERFACE_BODY(IDevice)

		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBuffer> CreateCommittedResource(const HeapProperties& heapProperties, const BufferParams& params, BufferUsage usage) = 0;
	};
}
