/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <cassert>

#define NOMINMAX
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:HeapHelper;

import std;

import PonyEngine.RenderDevice;
import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_TYPE ToHeapType(HeapType heapType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_CPU_PAGE_PROPERTY ToCPUPageProperty(std::optional<HostPageType> hostPageType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_MEMORY_POOL ToMemoryPool(MemoryPool memoryPool) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_FLAGS ToHeapFlags(HeapCreateOption options) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(HeapTypeVariant heapType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(HeapType heapType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(CustomHeapType heapType) noexcept;

	[[nodiscard("Pure function")]]
	constexpr HeapTypeVariant ToHeapType(const D3D12_HEAP_PROPERTIES& heapProperties) noexcept;
	[[nodiscard("Pure function")]]
	constexpr std::optional<HostPageType> ToHostPageType(D3D12_CPU_PAGE_PROPERTY cpuPageProperty) noexcept;
	[[nodiscard("Pure function")]]
	constexpr MemoryPool ToMemoryPool(D3D12_MEMORY_POOL memoryPool) noexcept;
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr D3D12_HEAP_TYPE ToHeapType(const HeapType heapType) noexcept
	{
		switch (heapType)
		{
		case HeapType::Default:
			return D3D12_HEAP_TYPE_DEFAULT;
		case HeapType::Upload:
			return D3D12_HEAP_TYPE_UPLOAD;
		case HeapType::Readback:
			return D3D12_HEAP_TYPE_READBACK;
		case HeapType::LocalUpload:
			return D3D12_HEAP_TYPE_GPU_UPLOAD;
		default: [[unlikely]]
			assert(false && "Invalid heap type.");
			return D3D12_HEAP_TYPE_UPLOAD;
		}
	}

	constexpr D3D12_CPU_PAGE_PROPERTY ToCPUPageProperty(const std::optional<HostPageType> hostPageType) noexcept
	{
		if (!hostPageType)
		{
			return D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE;
		}

		switch (*hostPageType)
		{
		case HostPageType::WriteCombine:
			return D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE;
		case HostPageType::WriteBack:
			return D3D12_CPU_PAGE_PROPERTY_WRITE_BACK;
		default: [[unlikely]]
			assert(false && "Invalid host page type.");
			return D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE;
		}
	}

	constexpr D3D12_MEMORY_POOL ToMemoryPool(const MemoryPool memoryPool) noexcept
	{
		switch (memoryPool)
		{
		case MemoryPool::Local:
			return D3D12_MEMORY_POOL_L1;
		case MemoryPool::System:
			return D3D12_MEMORY_POOL_L0;
		default: [[unlikely]]
			assert(false && "Invalid memory pool.");
			return D3D12_MEMORY_POOL_L0;
		}
	}

	constexpr D3D12_HEAP_FLAGS ToHeapFlags(const HeapCreateOption options) noexcept
	{
		constexpr std::array optionMap
		{
			std::pair(HeapCreateOption::NotZeroed, D3D12_HEAP_FLAG_CREATE_NOT_ZEROED)
		};

		auto flags = D3D12_HEAP_FLAG_NONE;
		for (const auto& [option, flag] : optionMap)
		{
			flags |= Any(option, options) ? flag : D3D12_HEAP_FLAG_NONE;
		}

		return flags;
	}

	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(const HeapTypeVariant heapType) noexcept
	{
		return std::visit(Utility::Overload
		{
			[](const HeapType t) noexcept
			{
				return MakeHeapProperties(t);
			},
			[](const CustomHeapType t) noexcept
			{
				return MakeHeapProperties(t);
			}
		}, heapType);
	}

	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(const HeapType heapType) noexcept
	{
		return D3D12_HEAP_PROPERTIES
		{
			.Type = ToHeapType(heapType),
			.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN,
			.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN,
			.CreationNodeMask = 0u,
			.VisibleNodeMask = 0u
		};
	}

	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(const CustomHeapType heapType) noexcept
	{
		return D3D12_HEAP_PROPERTIES
		{
			.Type = D3D12_HEAP_TYPE_CUSTOM,
			.CPUPageProperty = ToCPUPageProperty(heapType.hostPageType),
			.MemoryPoolPreference = ToMemoryPool(heapType.memoryPool),
			.CreationNodeMask = 0u,
			.VisibleNodeMask = 0u
		};
	}

	constexpr HeapTypeVariant ToHeapType(const D3D12_HEAP_PROPERTIES& heapProperties) noexcept
	{
		switch (heapProperties.Type)
		{
		case D3D12_HEAP_TYPE_DEFAULT:
			return HeapType::Default;
		case D3D12_HEAP_TYPE_UPLOAD:
			return HeapType::Upload;
		case D3D12_HEAP_TYPE_READBACK:
			return HeapType::Readback;
		case D3D12_HEAP_TYPE_CUSTOM:
			return CustomHeapType
			{
				.memoryPool = ToMemoryPool(heapProperties.MemoryPoolPreference),
				.hostPageType = ToHostPageType(heapProperties.CPUPageProperty)
			};
		case D3D12_HEAP_TYPE_GPU_UPLOAD:
			return HeapType::LocalUpload;
		default: [[unlikely]]
			assert(false && "Invalid heap properties.");
			return HeapType::Upload;
		}
	}

	constexpr std::optional<HostPageType> ToHostPageType(const D3D12_CPU_PAGE_PROPERTY cpuPageProperty) noexcept
	{
		switch (cpuPageProperty)
		{
		case D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE:
			return std::nullopt;
		case D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE:
			return HostPageType::WriteCombine;
		case D3D12_CPU_PAGE_PROPERTY_WRITE_BACK:
			return HostPageType::WriteBack;
		default: [[unlikely]]
			assert(false && "Invalid CPU page property.");
			return std::nullopt;
		}
	}

	constexpr MemoryPool ToMemoryPool(const D3D12_MEMORY_POOL memoryPool) noexcept
	{
		switch (memoryPool)
		{
		case D3D12_MEMORY_POOL_L0:
			return MemoryPool::System;
		case D3D12_MEMORY_POOL_L1:
			return MemoryPool::Local;
		default: [[unlikely]]
			assert(false && "Invalid memory pool.");
			return MemoryPool::System;
		}
	}
}
