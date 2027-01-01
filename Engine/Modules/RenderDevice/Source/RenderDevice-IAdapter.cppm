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

export module PonyEngine.RenderDevice:IAdapter;

import std;

import :BufferRequirements;
import :BufferSupport;
import :BufferUsage;
import :DeviceID;
import :HeapSupport;
import :MemoryArchitecture;
import :MemoryStatus;
import :RenderAPIInfo;
import :ShaderIRInfo;

export namespace PonyEngine::RenderDevice
{
	class IAdapter
	{
		PONY_INTERFACE_BODY(IAdapter)

		[[nodiscard("Pure function")]]
		virtual DeviceID DeviceID() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual std::string_view AdapterFriendlyName() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual bool IsSoftware() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual RenderAPIInfo RenderAPIInfo() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual ShaderIRInfo ShaderIRInfo() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual MemoryArchitecture MemoryArchitecture() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual MemoryStatus MemoryStatus() const = 0;

		[[nodiscard("Pure function")]]
		virtual HeapSupport HeapSupport() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual BufferSupport BufferSupport() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual CommittedBufferRequirements CommittedBufferRequirement(BufferUsage usage) const noexcept = 0;
	};
}
