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

export module PonyEngine.RenderDevice:IBuffer;

import std;

import :BufferParams;
import :BufferUsage;
import :IResource;

export namespace PonyEngine::RenderDevice
{
	class IBuffer : public IResource
	{
		PONY_INTERFACE_BODY(IBuffer)

		[[nodiscard("Pure function")]]
		virtual BufferParams Params() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual std::pair<BufferUsage, bool> Usage() const noexcept = 0;

		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map() = 0;
		virtual void Unmap() = 0;
		[[nodiscard("Weird call")]]
		virtual std::span<std::byte> Map(std::size_t offset, std::size_t size) = 0;
		virtual void Unmap(std::size_t offset, std::size_t size) = 0;
	};
}
