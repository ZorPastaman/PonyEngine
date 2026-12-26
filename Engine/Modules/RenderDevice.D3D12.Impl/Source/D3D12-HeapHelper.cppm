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
	constexpr D3D12_CPU_PAGE_PROPERTY ToCPUPageProperty(CpuPageProperty cpuPageProperty) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_MEMORY_POOL ToMemoryPool(MemoryPool memoryPool) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_FLAGS ToHeapFlags(HeapCreationOption options) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(std::variant<HeapType, CustomHeapType> heapType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(HeapType heapType) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(CustomHeapType heapType) noexcept;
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
		case HeapType::GpuUpload:
			return D3D12_HEAP_TYPE_GPU_UPLOAD;
		default: [[unlikely]]
			assert(false && "Invalid heap type.");
			return D3D12_HEAP_TYPE_UPLOAD;
		}
	}

	constexpr D3D12_CPU_PAGE_PROPERTY ToCPUPageProperty(const CpuPageProperty cpuPageProperty) noexcept
	{
		switch (cpuPageProperty)
		{
		case CpuPageProperty::NotAvailable:
			return D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE;
		case CpuPageProperty::WriteCombine:
			return D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE;
		case CpuPageProperty::WriteBack:
			return D3D12_CPU_PAGE_PROPERTY_WRITE_BACK;
		default: [[unlikely]]
			assert(false && "Invalid CPU page property.");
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

	constexpr D3D12_HEAP_FLAGS ToHeapFlags(const HeapCreationOption options) noexcept
	{
		return Any(HeapCreationOption::NotZeroed, options) ? D3D12_HEAP_FLAG_CREATE_NOT_ZEROED : D3D12_HEAP_FLAG_NONE;
	}

	constexpr D3D12_HEAP_PROPERTIES MakeHeapProperties(std::variant<HeapType, CustomHeapType> heapType) noexcept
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
			.CPUPageProperty = ToCPUPageProperty(heapType.cpuPageProperty),
			.MemoryPoolPreference = ToMemoryPool(heapType.memoryPool),
			.CreationNodeMask = 0u,
			.VisibleNodeMask = 0u
		};
	}
}
