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
#include "PonyEngine/RenderDevice/DXGI/DXGI.h"
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:Adapter;

import std;

import PonyEngine.Memory.WinAPI;
import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;
import PonyEngine.RenderDevice.D3D;
import PonyEngine.Text.WinAPI;

import :FormatHelper;
import :HeapHelper;
import :ObjectHelper;
import :ResourceHelper;
import :ShaderModelHelper;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Adapter final : public IAdapter
	{
	public:
		static constexpr D3D_FEATURE_LEVEL BaseFeatureLevel = D3D_FEATURE_LEVEL_11_0;
		static constexpr D3D_FEATURE_LEVEL MinimumFeatureLevel = D3D_FEATURE_LEVEL_12_2;
		static constexpr D3D_FEATURE_LEVEL TargetFeatureLevel = D3D_FEATURE_LEVEL_12_2;
		static constexpr D3D_SHADER_MODEL MinimumShaderModel = D3D_SHADER_MODEL_6_8;
		static constexpr D3D_SHADER_MODEL TargetShaderModel = D3D_SHADER_MODEL_6_9;

		static_assert(MinimumFeatureLevel >= BaseFeatureLevel && TargetFeatureLevel >= MinimumFeatureLevel, "Invalid feature levels.");
		static_assert(TargetShaderModel >= MinimumShaderModel, "Invalid shader models.");

		static constexpr std::string_view RenderAPIName = RenderAPI::Direct3D12;
		static constexpr Utility::Version MinimumRenderAPIVersion = D3D::ToVersion(MinimumFeatureLevel);
		static constexpr Utility::Version TargetRenderAPIVersion = D3D::ToVersion(TargetFeatureLevel);
		static constexpr std::string_view ShaderIRName = ShaderIR::DXIL;

		[[nodiscard("Pure constructor")]]
		Adapter(const DXGI::FormatMap& formatMap, DXGI::Adapter adapter);
		Adapter(const Adapter&) = delete;
		Adapter(Adapter&&) = delete;

		~Adapter() noexcept = default;

		[[nodiscard("Pure function")]]
		static bool CheckForD3D12Support(const DXGI::Adapter& adapter) noexcept;

		[[nodiscard("Pure function")]]
		bool IsSupported() const noexcept;

		[[nodiscard("Pure function")]]
		virtual struct DeviceID DeviceID() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view AdapterFriendlyName() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual bool IsSoftware() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual struct RenderAPIInfo RenderAPIInfo() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct ShaderIRInfo ShaderIRInfo() const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual struct MemoryArchitecture MemoryArchitecture() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct MemoryStatus MemoryStatus() const override;

		[[nodiscard("Pure function")]]
		virtual struct HeapSupport HeapSupport() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual struct BufferRequirements BufferRequirements(BufferUsage usage) const noexcept override;

		[[nodiscard("Pure function")]]
		virtual struct TextureSupport TextureSupport() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::optional<enum TextureFormatSupport> TextureFormatSupport(TextureFormat format) const override;

		[[nodiscard("Pure function")]]
		std::size_t GetDebugName(std::span<char> name) const;
		void SetDebugName(std::string_view name);

		[[nodiscard("Pure function")]]
		Memory::ComPtr<ID3D12Resource2> CreateCommittedResource(const CommittedHeapParams& heapProperties, const BufferParams& bufferParams) const;
		[[nodiscard("Pure function")]]
		Memory::ComPtr<ID3D12Resource2> CreateCommittedResource(const CommittedHeapParams& heapProperties, const TextureParams& textureParams) const;

		Adapter& operator =(const Adapter&) = delete;
		Adapter& operator =(Adapter&&) = delete;

	private:
		template<typename T> [[nodiscard("Pure function")]]
		T GetFeature(D3D12_FEATURE feature) const;
		[[nodiscard("Pure function")]]
		D3D_FEATURE_LEVEL GetFeatureLevel() const;
		[[nodiscard("Pure function")]]
		D3D_SHADER_MODEL GetShaderModel() const;
		[[nodiscard("Pure function")]]
		D3D12_FEATURE_DATA_ARCHITECTURE1 GetArchitecture() const;
		[[nodiscard("Pure function")]]
		std::pair<D3D12_FORMAT_SUPPORT1, D3D12_FORMAT_SUPPORT2> GetFormatSupport(DXGI_FORMAT format) const;

		const DXGI::FormatMap* formatMap;

		DXGI::Adapter adapter;
		Memory::ComPtr<ID3D12Device14> device;

		std::string description;
		UINT vendorId;
		UINT deviceId;
		UINT subSysId;
		UINT revision;
		SIZE_T dedicatedVideoMemory;
		SIZE_T dedicatedSystemMemory;
		SIZE_T sharedSystemMemory;
		DXGI_ADAPTER_FLAG3 adapterFlags;

		D3D_FEATURE_LEVEL featureLevel;
		D3D_SHADER_MODEL shaderModel;

		UINT virtualAddressBitsPerResource;
		UINT virtualAddressBitsPerProcess;
		bool uniformMemoryAccess;
		bool cacheCoherentUniformMemoryAccess;
		bool tileBased;

		bool gpuUploadHeapSupported;

		bool relaxedCastingSupported;

		bool dynamicDepthBiasSupported;
		bool enhancedBarriersSupported;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Adapter::Adapter(const DXGI::FormatMap& formatMap, DXGI::Adapter adapter) :
		formatMap{&formatMap},
		adapter(std::move(adapter))
	{
		if (const HRESULT result = D3D12CreateDevice(this->adapter.GetAdapter().Get(), BaseFeatureLevel, IID_PPV_ARGS(device.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire D3D12 device: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		const DXGI_ADAPTER_DESC3 adapterDesc = this->adapter.Description();
		description = Text::ConvertToString(adapterDesc.Description);
		vendorId = adapterDesc.VendorId;
		deviceId = adapterDesc.DeviceId;
		subSysId = adapterDesc.SubSysId;
		revision = adapterDesc.Revision;
		dedicatedVideoMemory = adapterDesc.DedicatedVideoMemory;
		dedicatedSystemMemory = adapterDesc.DedicatedSystemMemory;
		sharedSystemMemory = adapterDesc.SharedSystemMemory;
		adapterFlags = adapterDesc.Flags;

		featureLevel = GetFeatureLevel();
		shaderModel = GetShaderModel();

		const D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT virtualAddressSupport = GetFeature<D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT>(D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT);
		virtualAddressBitsPerResource = virtualAddressSupport.MaxGPUVirtualAddressBitsPerResource;
		virtualAddressBitsPerProcess = virtualAddressSupport.MaxGPUVirtualAddressBitsPerProcess;

		const D3D12_FEATURE_DATA_ARCHITECTURE1 architecture = GetArchitecture();
		uniformMemoryAccess = architecture.UMA;
		cacheCoherentUniformMemoryAccess = architecture.CacheCoherentUMA;
		tileBased = architecture.TileBasedRenderer;

		const D3D12_FEATURE_DATA_D3D12_OPTIONS12 options12 = GetFeature<D3D12_FEATURE_DATA_D3D12_OPTIONS12>(D3D12_FEATURE_D3D12_OPTIONS12);
		relaxedCastingSupported = options12.RelaxedFormatCastingSupported;
		enhancedBarriersSupported = options12.EnhancedBarriersSupported;

		const D3D12_FEATURE_DATA_D3D12_OPTIONS16 options16 = GetFeature<D3D12_FEATURE_DATA_D3D12_OPTIONS16>(D3D12_FEATURE_D3D12_OPTIONS16);
		dynamicDepthBiasSupported = options16.DynamicDepthBiasSupported;
		gpuUploadHeapSupported = options16.GPUUploadHeapSupported;
	}

	bool Adapter::CheckForD3D12Support(const DXGI::Adapter& adapter) noexcept
	{
		return D3D12CreateDevice(adapter.GetAdapter().Get(), BaseFeatureLevel, __uuidof(ID3D12Device14), nullptr) == S_FALSE;
	}

	bool Adapter::IsSupported() const noexcept
	{
		return adapterFlags & DXGI_ADAPTER_FLAG3_SUPPORT_MONITORED_FENCES && featureLevel >= MinimumFeatureLevel && shaderModel >= MinimumShaderModel &&
			relaxedCastingSupported && enhancedBarriersSupported;
	}

	struct DeviceID Adapter::DeviceID() const noexcept
	{
		return RenderDevice::DeviceID
		{
			.low = static_cast<std::uint64_t>(vendorId) << 32 | static_cast<std::uint64_t>(deviceId),
			.high = static_cast<std::uint64_t>(subSysId) << 32 | static_cast<std::uint64_t>(revision)
		};
	}

	std::string_view Adapter::AdapterFriendlyName() const noexcept
	{
		return description;
	}

	bool Adapter::IsSoftware() const noexcept
	{
		return adapterFlags & DXGI_ADAPTER_FLAG3_SOFTWARE;
	}

	struct MemoryArchitecture Adapter::MemoryArchitecture() const noexcept
	{
		return RenderDevice::MemoryArchitecture
		{
			.uniformMemoryAccess = uniformMemoryAccess ? UniformMemoryAccess{.cacheCoherent = cacheCoherentUniformMemoryAccess} : std::optional<UniformMemoryAccess>(),
			.tileBased = tileBased
		};
	}

	struct RenderAPIInfo Adapter::RenderAPIInfo() const noexcept
	{
		return RenderDevice::RenderAPIInfo
		{
			.name = RenderAPIName,
			.version = D3D::ToVersion(featureLevel)
		};
	}

	struct ShaderIRInfo Adapter::ShaderIRInfo() const noexcept
	{
		return RenderDevice::ShaderIRInfo
		{
			.name = ShaderIRName,
			.version = ToVersion(shaderModel)
		};
	}

	struct MemoryStatus Adapter::MemoryStatus() const
	{
		const DXGI::MemoryInfo localInfo = adapter.MemoryStatus(true);
		const DXGI::MemoryInfo systemInfo = adapter.MemoryStatus(false);
		return RenderDevice::MemoryStatus
		{
			.local = LocalMemoryInfo
			{
				.size = dedicatedVideoMemory,
				.buffer = localInfo.buffer,
				.usage = localInfo.usage
			},
			.system = SystemMemoryInfo
			{
				.dedicatedSize = dedicatedSystemMemory,
				.sharedSize = sharedSystemMemory,
				.buffer = systemInfo.buffer,
				.usage = systemInfo.usage
			}
		};
	}

	struct HeapSupport Adapter::HeapSupport() const noexcept
	{
		constexpr HeapTypeMask bufferHeapTypes = HeapTypeMask::Default | HeapTypeMask::Upload | HeapTypeMask::Readback;
		constexpr HeapTypeMask textureHeapTypes = HeapTypeMask::Default;
		const HeapTypeMask gpuUploadHeapTypes = gpuUploadHeapSupported ? HeapTypeMask::LocalUpload : HeapTypeMask::None;
		const HostPageTypeMask localHostPageTypes = gpuUploadHeapSupported ? HostPageTypeMask::WriteCombine : HostPageTypeMask::None;
		constexpr HostPageTypeMask systemHostPageTypes = HostPageTypeMask::WriteCombine | HostPageTypeMask::WriteBack;
		return RenderDevice::HeapSupport
		{
			.bufferHeapTypes = bufferHeapTypes | gpuUploadHeapTypes,
			.textureHeapTypes = textureHeapTypes | gpuUploadHeapTypes,
			.localHostPageTypes = uniformMemoryAccess ? std::optional<HostPageTypeMask>() : localHostPageTypes,
			.systemHostPageTypes = systemHostPageTypes
		};
	}

	struct BufferRequirements Adapter::BufferRequirements(const BufferUsage usage) const noexcept
	{
		const std::size_t minSize = CalculateMinSize<std::size_t>(usage);
		const std::size_t maxSizeCommittedPlaced = CalculateMaxSize<std::size_t>(virtualAddressBitsPerProcess);
		const std::size_t maxSizeReserved = CalculateMaxSize<std::size_t>(virtualAddressBitsPerResource);
		return RenderDevice::BufferRequirements
		{
			.committed = CommittedBufferRequirements
			{
				.minSize = minSize,
				.maxSize = maxSizeCommittedPlaced
			},
			.placed = PlacedBufferRequirements
			{
				.minSize = minSize,
				.maxSize = maxSizeCommittedPlaced,
				.alignment = D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT,
			},
			.reserved = ReservedBufferRequirements
			{
				.minSize = minSize,
				.maxSize = maxSizeReserved
			}
		};
	}

	std::optional<enum TextureFormatSupport> Adapter::TextureFormatSupport(const TextureFormat format) const
	{
		const std::size_t formatIndex = formatMap->FormatIndex(format);
		if (formatIndex >= DXGI::FormatInfos.size())
		{
			return std::nullopt;
		}

		const DXGI::FormatInfo& formatInfo = DXGI::FormatInfos[formatIndex];
		const auto [support1, support2] = GetFormatSupport(formatInfo.format);
		return ToTextureFormatSupport(formatInfo, support1, support2);
	}

	struct TextureSupport Adapter::TextureSupport() const noexcept
	{
		return RenderDevice::TextureSupport
		{
			.features = TextureFeature::OptimizedClearValue | TextureFeature::QueueOptimizedLayout
		};
	}

	std::size_t Adapter::GetDebugName(const std::span<char> name) const
	{
		return D3D12::GetDebugName(*device, name);
	}

	void Adapter::SetDebugName(const std::string_view name)
	{
		D3D12::SetDebugName(*device, name);
	}

	Memory::ComPtr<ID3D12Resource2> Adapter::CreateCommittedResource(const CommittedHeapParams& heapProperties, const BufferParams& bufferParams) const
	{
		const D3D12_HEAP_PROPERTIES heapProps = MakeHeapProperties(heapProperties.heapType);
		const D3D12_HEAP_FLAGS heapFlags = ToHeapFlags(heapProperties.options);
		const D3D12_RESOURCE_DESC1 resourceDesc = MakeResourceDesc(bufferParams.properties, bufferParams.options, bufferParams.usage);
		Memory::ComPtr<ID3D12Resource2> buffer;
		if (const HRESULT result = device->CreateCommittedResource3(&heapProps, heapFlags, &resourceDesc, D3D12_BARRIER_LAYOUT_UNDEFINED,
			nullptr, nullptr, 0u, nullptr, IID_PPV_ARGS(buffer.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create buffer: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return buffer;
	}

	Memory::ComPtr<ID3D12Resource2> Adapter::CreateCommittedResource(const CommittedHeapParams& heapProperties, const TextureParams& textureParams) const
	{
		const std::size_t formatIndex = formatMap->FormatIndex(textureParams.properties.format);
		if (formatIndex >= DXGI::FormatInfos.size()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid texture format");
		}
		const DXGI::FormatInfo& formatInfo = DXGI::FormatInfos[formatIndex];
		DXGI_FORMAT format = formatInfo.format;

		std::array<DXGI_FORMAT, DXGI::FormatInfos.size() + 1> castableFormats;
		UINT32 castableFormatCount = 0u;
		if (formatInfo.depthViewFormat != DXGI_FORMAT_UNKNOWN)
		{
			if (!textureParams.castableFormats.formats.empty() || textureParams.castableFormats.srgb) [[unlikely]]
			{
				throw std::invalid_argument("Invalid castable formats");
			}

			if (Any(TextureUsage::ShaderResource, textureParams.usage))
			{
				if (formatInfo.stencilViewFormat != DXGI_FORMAT_UNKNOWN)
				{
					format = formatInfo.typelessFormat;
				}
				else
				{
					castableFormats[castableFormatCount++] = formatInfo.depthViewFormat;
				}
			}
		}
		else
		{
			if (textureParams.castableFormats.formats.size() > DXGI::FormatInfos.size()) [[unlikely]]
			{
				throw std::invalid_argument("Invalid castable formats");
			}

			for (const TextureFormat castableFormat : textureParams.castableFormats.formats)
			{
				const std::size_t castableFormatIndex = formatMap->FormatIndex(castableFormat);
				if (castableFormatIndex >= DXGI::FormatInfos.size()) [[unlikely]]
				{
					throw std::invalid_argument("Invalid castable formats");
				}

				castableFormats[castableFormatCount++] = DXGI::FormatInfos[castableFormatIndex].format;
			}

			if (textureParams.castableFormats.srgb)
			{
				if (formatInfo.srgbFormat == DXGI_FORMAT_UNKNOWN) [[unlikely]]
				{
					throw std::invalid_argument("Invalid castable formats");
				}

				castableFormats[castableFormatCount++] = formatInfo.srgbFormat;
			}
		}

		const D3D12_HEAP_PROPERTIES heapProps = MakeHeapProperties(heapProperties.heapType);
		const D3D12_HEAP_FLAGS heapFlags = ToHeapFlags(heapProperties.options);
		const D3D12_RESOURCE_DESC1 resourceDesc = MakeResourceDesc(format, textureParams.properties, textureParams.options, textureParams.usage);
		const D3D12_BARRIER_LAYOUT layout = ToLayout(textureParams.initialLayout);
		const std::optional<D3D12_CLEAR_VALUE> clearValue = ToClearValue(format, textureParams.optimizedClearValue);
		Memory::ComPtr<ID3D12Resource2> texture;
		if (const HRESULT result = device->CreateCommittedResource3(&heapProps, heapFlags, &resourceDesc, layout, clearValue ? &clearValue.value() : nullptr, nullptr, 
			castableFormatCount, castableFormats.data(), IID_PPV_ARGS(texture.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create texture: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return texture;
	}

	template<typename T>
	T Adapter::GetFeature(const D3D12_FEATURE feature) const
	{
		T option;
		if (const HRESULT result = device->CheckFeatureSupport(feature, &option, sizeof(option)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get feature '{}': Result = '0x{:X}'", std::to_underlying(feature), static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return option;
	}

	D3D_FEATURE_LEVEL Adapter::GetFeatureLevel() const
	{
		static constexpr auto makeLevelsToCheck = []() constexpr noexcept
		{
			constexpr std::size_t levelCount = 1uz + (BaseFeatureLevel != MinimumFeatureLevel) + (TargetFeatureLevel - MinimumFeatureLevel);
			std::array<D3D_FEATURE_LEVEL, levelCount> levels;
			std::size_t i = 0uz;
			levels[i++] = BaseFeatureLevel;
			if (BaseFeatureLevel != MinimumFeatureLevel)
			{
				levels[i++] = MinimumFeatureLevel;
			}
			for (std::size_t index = 0uz; index < TargetFeatureLevel - MinimumFeatureLevel; ++index)
			{
				levels[i++] = static_cast<D3D_FEATURE_LEVEL>(MinimumFeatureLevel + index);
			}

			return levels;
		};
		constexpr auto levels = makeLevelsToCheck();

		auto featureLevels = D3D12_FEATURE_DATA_FEATURE_LEVELS
		{
			.NumFeatureLevels = static_cast<UINT>(levels.size()),
			.pFeatureLevelsRequested = levels.data()
		};
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_FEATURE_LEVELS, &featureLevels, sizeof(featureLevels)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get supported feature levels: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return featureLevels.MaxSupportedFeatureLevel;
	}

	D3D_SHADER_MODEL Adapter::GetShaderModel() const
	{
		auto shaderModelSupport = D3D12_FEATURE_DATA_SHADER_MODEL{.HighestShaderModel = TargetShaderModel};
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &shaderModelSupport, sizeof(shaderModelSupport)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get supported shader model: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return shaderModelSupport.HighestShaderModel;
	}

	D3D12_FEATURE_DATA_ARCHITECTURE1 Adapter::GetArchitecture() const
	{
		auto architecture = D3D12_FEATURE_DATA_ARCHITECTURE1{.NodeIndex = 0u};
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_ARCHITECTURE1, &architecture, sizeof(architecture)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get architecture: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return architecture;
	}

	std::pair<D3D12_FORMAT_SUPPORT1, D3D12_FORMAT_SUPPORT2> Adapter::GetFormatSupport(const DXGI_FORMAT format) const
	{
		D3D12_FEATURE_DATA_FORMAT_SUPPORT formatSupport{.Format = format};
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_FORMAT_SUPPORT, &formatSupport, sizeof(formatSupport)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get format support: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return std::pair(formatSupport.Support1, formatSupport.Support2);
	}
}
