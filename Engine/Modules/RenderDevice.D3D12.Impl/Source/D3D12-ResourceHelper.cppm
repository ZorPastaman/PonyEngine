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

export module PonyEngine.RenderDevice.D3D12.Impl:ResourceHelper;

import std;

import PonyEngine.Math;
import PonyEngine.RenderDevice;
import PonyEngine.Utility;

import :HeapHelper;

export namespace PonyEngine::RenderDevice::D3D12
{
	struct TextureDimension final
	{
		D3D12_RESOURCE_DIMENSION dimension;
		UINT64 width;
		UINT height;
		UINT16 depthOrArraySize;
		UINT16 mipLevels;
		DXGI_SAMPLE_DESC sample;
	};

	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferProperties& params, BufferCreateOption options, BufferUsage usage);
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(BufferCreateOption options, BufferUsage usage) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(DXGI_FORMAT format, const TextureProperties& properties, TextureCreateOption options, TextureUsage usage);
	[[nodiscard("Pure function")]]
	constexpr TextureDimension MakeDimension(const TextureDimensionProperties& dimension);
	[[nodiscard("Pure function")]]
	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(TextureCreateOption options, TextureUsage usage) noexcept;
	
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T CalculateMinSize(BufferUsage usage) noexcept;
	template<std::unsigned_integral T> [[nodiscard("Pure function")]]
	constexpr T CalculateMaxSize(UINT bitCount) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_BARRIER_LAYOUT ToLayout(TextureLayout layout) noexcept;
	[[nodiscard("Pure function")]]
	constexpr std::optional<D3D12_CLEAR_VALUE> ToClearValue(DXGI_FORMAT format, const ClearValue& clearValue) noexcept;

	[[nodiscard("Pure function")]]
	constexpr D3D12_RANGE MakeRange(std::size_t offset, std::size_t size) noexcept;
	[[nodiscard("Pure function")]]
	constexpr D3D12_RANGE MakeRange(ID3D12Resource2& resource, std::size_t offset, std::size_t size) noexcept;
	[[nodiscard("Pure function")]]
	std::span<std::byte> MapBuffer(ID3D12Resource2& resource);
	void UnmapBuffer(ID3D12Resource2& resource);
	[[nodiscard("Pure function")]]
	std::span<std::byte> MapBuffer(ID3D12Resource2& resource, std::size_t offset, std::size_t size);
	void UnmapBuffer(ID3D12Resource2& resource, std::size_t offset, std::size_t size);
	[[nodiscard("Must be used")]]
	void* Map(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
	void Unmap(ID3D12Resource2& resource, UINT subresource, const D3D12_RANGE* range);
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const BufferProperties& params, const BufferCreateOption options, const BufferUsage usage)
	{
		if constexpr (std::numeric_limits<std::size_t>::max() > std::numeric_limits<UINT64>::max())
		{
			if (params.size > std::numeric_limits<UINT64>::max()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid size");
			}
		}

		return D3D12_RESOURCE_DESC1
		{
			.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
			.Alignment = 0ull,
			.Width = static_cast<UINT64>(params.size),
			.Height = 1u,
			.DepthOrArraySize = 1u,
			.MipLevels = 1u,
			.Format = DXGI_FORMAT_UNKNOWN,
			.SampleDesc = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u},
			.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
			.Flags = MakeResourceFlags(options, usage),
			.SamplerFeedbackMipRegion = D3D12_MIP_REGION{}
		};
	}

	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(const BufferCreateOption options, const BufferUsage usage) noexcept
	{
		constexpr std::array optionFlagMap
		{
			std::pair(BufferCreateOption::QueueShared, D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS)
		};
		constexpr std::array usageFlagMap
		{
			std::pair(BufferUsage::UnorderedAccess | BufferUsage::RawUnorderedAccess | BufferUsage::TexelUnorderedAccess, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS)
		};

		D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE;
		for (const auto [optionFlag, flag] : optionFlagMap)
		{
			flags |= Any(optionFlag, options) ? flag : D3D12_RESOURCE_FLAG_NONE;
		}
		for (const auto [usageFlag, flag] : usageFlagMap)
		{
			flags |= Any(usageFlag, usage) ? flag : D3D12_RESOURCE_FLAG_NONE;
		}

		return flags;
	}

	constexpr D3D12_RESOURCE_DESC1 MakeResourceDesc(const DXGI_FORMAT format, const TextureProperties& properties, const TextureCreateOption options, const TextureUsage usage)
	{
		const TextureDimension dimension = MakeDimension(properties.dimension);
		return D3D12_RESOURCE_DESC1
		{
			.Dimension = dimension.dimension,
			.Alignment = 0ull,
			.Width = dimension.width,
			.Height = dimension.height,
			.DepthOrArraySize = dimension.depthOrArraySize,
			.MipLevels = dimension.mipLevels,
			.Format = format,
			.SampleDesc = dimension.sample,
			.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
			.Flags = MakeResourceFlags(options, usage),
			.SamplerFeedbackMipRegion = D3D12_MIP_REGION{}
		};
	}

	constexpr TextureDimension MakeDimension(const TextureDimensionProperties& dimension)
	{
		return std::visit(Utility::Overload
		{
			[](const Texture1DProperties& texture1D)
			{
				if (texture1D.arraySize > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid array size");
				}
				if (texture1D.mipCount < 1u || texture1D.mipCount > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid mip count");
				}
				return TextureDimension
				{
					.dimension = D3D12_RESOURCE_DIMENSION_TEXTURE1D,
					.width = texture1D.size.X(),
					.height = 1u,
					.depthOrArraySize = static_cast<UINT16>(texture1D.arraySize),
					.mipLevels = static_cast<UINT16>(texture1D.mipCount),
					.sample = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u}
				};
			},
			[](const Texture2DProperties& texture2D)
			{
				if (texture2D.arraySize > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid array size");
				}
				if (texture2D.mipCount < 1u || texture2D.mipCount > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid mip count");
				}
				return TextureDimension
				{
					.dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
					.width = texture2D.size.X(),
					.height = texture2D.size.Y(),
					.depthOrArraySize = static_cast<UINT16>(texture2D.arraySize),
					.mipLevels = static_cast<UINT16>(texture2D.mipCount),
					.sample = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u}
				};
			},
			[](const Texture2DMSProperties& texture2DMS)
			{
				if (texture2DMS.arraySize > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid array size");
				}
				return TextureDimension
				{
					.dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
					.width = texture2DMS.size.X(),
					.height = texture2DMS.size.Y(),
					.depthOrArraySize = static_cast<UINT16>(texture2DMS.arraySize),
					.mipLevels = 1u,
					.sample = DXGI_SAMPLE_DESC{.Count = texture2DMS.sample.count, .Quality = texture2DMS.sample.quality}
				};
			},
			[](const Texture3DProperties& texture3D)
			{
				if (texture3D.size.Z() > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid size");
				}
				if (texture3D.mipCount < 1u || texture3D.mipCount > std::numeric_limits<UINT16>::max()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid mip count");
				}
				return TextureDimension
				{
					.dimension = D3D12_RESOURCE_DIMENSION_TEXTURE3D,
					.width = texture3D.size.X(),
					.height = texture3D.size.Y(),
					.depthOrArraySize = static_cast<UINT16>(texture3D.size.Z()),
					.mipLevels = static_cast<UINT16>(texture3D.mipCount),
					.sample = DXGI_SAMPLE_DESC{.Count = 1u, .Quality = 0u}
				};
			}
		}, dimension);
	}

	constexpr D3D12_RESOURCE_FLAGS MakeResourceFlags(const TextureCreateOption options, const TextureUsage usage) noexcept
	{
		constexpr std::array optionFlagMap
		{
			std::pair(TextureCreateOption::QueueShared, D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS)
		};
		constexpr std::array usageFlagMap
		{
			std::pair(TextureUsage::RenderTarget, D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET),
			std::pair(TextureUsage::DepthStencil, D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL),
			std::pair(TextureUsage::UnorderedAccess, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS)
		};
		constexpr std::array usageOnOffFlagMap
		{
			std::tuple(TextureUsage::DepthStencil, TextureUsage::ShaderResource, D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE)
		};

		D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE;
		for (const auto [optionFlag, flag] : optionFlagMap)
		{
			flags |= Any(optionFlag, options) ? flag : D3D12_RESOURCE_FLAG_NONE;
		}
		for (const auto [usageFlag, flag] : usageFlagMap)
		{
			flags |= Any(usageFlag, usage) ? flag : D3D12_RESOURCE_FLAG_NONE;
		}
		for (const auto [usageOnFlag, usageOffFlag, flag] : usageOnOffFlagMap)
		{
			flags |= Any(usageOnFlag, usage) && None(usageOffFlag, usage) ? flag : D3D12_RESOURCE_FLAG_NONE;
		}

		return flags;
	}

	template<std::unsigned_integral T>
	constexpr T CalculateMinSize(const BufferUsage usage) noexcept
	{
		T size = T{1};
		if (Any(BufferUsage::ConstantBuffer, usage))
		{
			size = std::max(size, T{D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT});
		}
		if (Any(BufferUsage::RawShaderResource | BufferUsage::RawUnorderedAccess, usage))
		{
			size = std::max(size, sizeof(std::uint32_t));
		}

		return size;
	}

	template<std::unsigned_integral T>
	constexpr T CalculateMaxSize(const UINT bitCount) noexcept
	{
		return bitCount >= std::numeric_limits<T>::digits
			? std::numeric_limits<T>::max()
			: T{1} << std::min(bitCount, UINT{std::numeric_limits<T>::digits - 1});
	}

	constexpr D3D12_BARRIER_LAYOUT ToLayout(const TextureLayout layout) noexcept
	{
		switch (layout)
		{
		case TextureLayout::Common:
			return D3D12_BARRIER_LAYOUT_COMMON;
		case TextureLayout::GenericRead:
			return D3D12_BARRIER_LAYOUT_GENERIC_READ;
		case TextureLayout::CopySource:
			return D3D12_BARRIER_LAYOUT_COPY_SOURCE;
		case TextureLayout::CopyDestination:
			return D3D12_BARRIER_LAYOUT_COPY_DEST;
		case TextureLayout::ShaderResource:
			return D3D12_BARRIER_LAYOUT_SHADER_RESOURCE;
		case TextureLayout::UnorderedAccess:
			return D3D12_BARRIER_LAYOUT_UNORDERED_ACCESS;
		case TextureLayout::RenderTarget:
			return D3D12_BARRIER_LAYOUT_RENDER_TARGET;
		case TextureLayout::DepthStencilRead:
			return D3D12_BARRIER_LAYOUT_DEPTH_STENCIL_READ;
		case TextureLayout::DepthStencilWrite:
			return D3D12_BARRIER_LAYOUT_DEPTH_STENCIL_WRITE;
		case TextureLayout::ResolveSource:
			return D3D12_BARRIER_LAYOUT_RESOLVE_SOURCE;
		case TextureLayout::ResolveDestination:
			return D3D12_BARRIER_LAYOUT_RESOLVE_DEST;
		case TextureLayout::Present:
			return D3D12_BARRIER_LAYOUT_PRESENT;
		case TextureLayout::Undefined:
			return D3D12_BARRIER_LAYOUT_UNDEFINED;
		case TextureLayout::GraphicsQueueCommon:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_COMMON;
		case TextureLayout::GraphicsQueueGenericRead:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_GENERIC_READ;
		case TextureLayout::GraphicsQueueCopySource:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_COPY_SOURCE;
		case TextureLayout::GraphicsQueueCopyDestination:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_COPY_DEST;
		case TextureLayout::GraphicsQueueShaderResource:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_SHADER_RESOURCE;
		case TextureLayout::GraphicsQueueUnorderedAccess:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_UNORDERED_ACCESS;
		case TextureLayout::ComputeQueueCommon:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_COMMON;
		case TextureLayout::ComputeQueueGenericRead:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_GENERIC_READ;
		case TextureLayout::ComputeQueueCopySource:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_COPY_SOURCE;
		case TextureLayout::ComputeQueueCopyDestination:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_COPY_DEST;
		case TextureLayout::ComputeQueueShaderResource:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_SHADER_RESOURCE;
		case TextureLayout::ComputeQueueUnorderedAccess:
			return D3D12_BARRIER_LAYOUT_COMPUTE_QUEUE_UNORDERED_ACCESS;
		case TextureLayout::GraphicsQueueGenericReadComputeQueueAccessible:
			return D3D12_BARRIER_LAYOUT_DIRECT_QUEUE_GENERIC_READ_COMPUTE_QUEUE_ACCESSIBLE;
		default: [[unlikely]]
			assert(false && "Invalid layout.");
			return D3D12_BARRIER_LAYOUT_COMMON;
		}
	}

	constexpr std::optional<D3D12_CLEAR_VALUE> ToClearValue(const DXGI_FORMAT format, const ClearValue& clearValue) noexcept
	{
		return std::visit<std::optional<D3D12_CLEAR_VALUE>>(Utility::Overload
		{
			[](const NoClearValue) noexcept
			{
				return std::optional<D3D12_CLEAR_VALUE>();
			},
			[&](const Math::ColorRGBA<float>& color) noexcept
			{
				auto value = D3D12_CLEAR_VALUE{.Format = format};
				std::memcpy(value.Color, color.Span().data(), sizeof(value.Color));
				return value;
			},
			[&](const DepthStencil& depthStencil) noexcept
			{
				return D3D12_CLEAR_VALUE
				{
					.Format = format,
					.DepthStencil = D3D12_DEPTH_STENCIL_VALUE{.Depth = depthStencil.depth, .Stencil = depthStencil.stencil}
				};
			}
		}, clearValue);
	}

	constexpr D3D12_RANGE MakeRange(const std::size_t offset, const std::size_t size) noexcept
	{
		const auto range = D3D12_RANGE{.Begin = offset, .End = offset + size};
		assert(range.Begin <= range.End && "Invalid range.");
		return range;
	}

	constexpr D3D12_RANGE MakeRange(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size) noexcept
	{
		const D3D12_RANGE range = MakeRange(offset, size);
		assert(resource.GetDesc1().Width >= range.End && "Invalid range.");
		return range;
	}

	std::span<std::byte> MapBuffer(ID3D12Resource2& resource)
	{
		void* const mapped = Map(resource, 0u, nullptr);
		return std::span(static_cast<std::byte*>(mapped), static_cast<std::size_t>(resource.GetDesc1().Width));
	}

	void UnmapBuffer(ID3D12Resource2& resource)
	{
		Unmap(resource, 0u, nullptr);
	}

	std::span<std::byte> MapBuffer(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(resource, offset, size);
		void* const mapped = Map(resource, 0u, &range);
		return std::span(static_cast<std::byte*>(mapped) + range.Begin, range.End - range.Begin);
	}

	void UnmapBuffer(ID3D12Resource2& resource, const std::size_t offset, const std::size_t size)
	{
		const D3D12_RANGE range = MakeRange(resource, offset, size);
		Unmap(resource, 0u, &range);
	}

	void* Map(ID3D12Resource2& resource, const UINT subresource, const D3D12_RANGE* const range)
	{
		void* mapped;
		if (const HRESULT result = resource.Map(subresource, range, &mapped); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to map resource: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return mapped;
	}

	void Unmap(ID3D12Resource2& resource, const UINT subresource, const D3D12_RANGE* const range)
	{
		resource.Unmap(subresource, range);
	}
}
