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

export module PonyEngine.RenderDevice.D3D12.Impl:Adapter;

import std;

import PonyEngine.Memory.WinAPI;
import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;
import PonyEngine.RenderDevice.D3D;
import PonyEngine.Text.WinAPI;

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
		virtual struct BufferSupport BufferSupport() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct CommittedBufferRequirement CommittedBufferRequirement(BufferUsage usage) const noexcept override;

		[[nodiscard("Pure function")]]
		std::size_t GetDebugName(std::span<char> name) const;
		void SetDebugName(std::string_view name);

		[[nodiscard("Pure function")]]
		Memory::ComPtr<ID3D12Resource2> CreateCommittedResource(const HeapProperties& heapProperties, const BufferParams& params, BufferUsage usage) const;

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

		template<std::unsigned_integral T> [[nodiscard("Pure function")]]
		static constexpr T CalculateMaxSize(UINT bitCount) noexcept;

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
		DXGI::AdapterFlag adapterFlags;

		D3D_FEATURE_LEVEL featureLevel;
		D3D_SHADER_MODEL shaderModel;

		UINT virtualAddressBitsPerResource;
		UINT virtualAddressBitsPerProcess;
		bool uniformMemoryAccess;
		bool cacheCoherentUniformMemoryAccess;
		bool tileBased;

		bool gpuUploadHeapSupported;

		bool dynamicDepthBiasSupported;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Adapter::Adapter(const DXGI::FormatMap& formatMap, DXGI::Adapter adapter) :
		formatMap{&formatMap},
		adapter(std::move(adapter))
	{
		if (const HRESULT result = D3D12CreateDevice(this->adapter.GetUnknownPointer(), BaseFeatureLevel, IID_PPV_ARGS(device.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire D3D12 device: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		const DXGI::AdapterDesc adapterDesc = this->adapter.Description();
		description = Text::ConvertToString(adapterDesc.description);
		vendorId = adapterDesc.vendorId;
		deviceId = adapterDesc.deviceId;
		subSysId = adapterDesc.subSysId;
		revision = adapterDesc.revision;
		dedicatedVideoMemory = adapterDesc.dedicatedVideoMemory;
		dedicatedSystemMemory = adapterDesc.dedicatedSystemMemory;
		sharedSystemMemory = adapterDesc.sharedSystemMemory;
		adapterFlags = adapterDesc.flags;

		featureLevel = GetFeatureLevel();
		shaderModel = GetShaderModel();

		const D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT virtualAddressSupport = GetFeature<D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT>(D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT);
		virtualAddressBitsPerResource = virtualAddressSupport.MaxGPUVirtualAddressBitsPerResource;
		virtualAddressBitsPerProcess = virtualAddressSupport.MaxGPUVirtualAddressBitsPerProcess;

		const D3D12_FEATURE_DATA_ARCHITECTURE1 architecture = GetArchitecture();
		uniformMemoryAccess = architecture.UMA;
		cacheCoherentUniformMemoryAccess = architecture.CacheCoherentUMA;
		tileBased = architecture.TileBasedRenderer;

		const D3D12_FEATURE_DATA_D3D12_OPTIONS16 options16 = GetFeature<D3D12_FEATURE_DATA_D3D12_OPTIONS16>(D3D12_FEATURE_D3D12_OPTIONS16);
		dynamicDepthBiasSupported = options16.DynamicDepthBiasSupported;
		gpuUploadHeapSupported = options16.GPUUploadHeapSupported;
	}

	bool Adapter::CheckForD3D12Support(const DXGI::Adapter& adapter) noexcept
	{
		return D3D12CreateDevice(adapter.GetUnknownPointer(), BaseFeatureLevel, __uuidof(ID3D12Device14), nullptr) == S_FALSE;
	}

	bool Adapter::IsSupported() const noexcept
	{
		return All(DXGI::AdapterFlag::SupportMonitoredFences, adapterFlags) && featureLevel >= MinimumFeatureLevel && shaderModel >= MinimumShaderModel;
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
		return Any(DXGI::AdapterFlag::Software, adapterFlags);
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

	struct BufferSupport Adapter::BufferSupport() const noexcept
	{
		const auto committedPlaced = BufferSizeRange{.min = 1uz, .max = CalculateMaxSize<std::size_t>(virtualAddressBitsPerProcess)};
		const auto reserved = BufferSizeRange{.min = 1uz, .max = CalculateMaxSize<std::size_t>(virtualAddressBitsPerResource)};
		return RenderDevice::BufferSupport
		{
			.committed = committedPlaced,
			.placed = committedPlaced,
			.reserved = reserved
		};
	}

	struct CommittedBufferRequirement Adapter::CommittedBufferRequirement(const BufferUsage usage) const noexcept
	{
		return RenderDevice::CommittedBufferRequirement
		{
			.min = CalculateMinSize(usage),
			.max = CalculateMaxSize<std::size_t>(virtualAddressBitsPerProcess)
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

	Memory::ComPtr<ID3D12Resource2> Adapter::CreateCommittedResource(const HeapProperties& heapProperties, const BufferParams& params, const BufferUsage usage) const
	{
		const D3D12_HEAP_PROPERTIES heapProps = MakeHeapProperties(heapProperties.heapType);
		const D3D12_HEAP_FLAGS heapFlags = ToHeapFlags(heapProperties.options);
		const D3D12_RESOURCE_DESC1 resourceDesc = MakeResourceDesc(params, usage);
		Memory::ComPtr<ID3D12Resource2> buffer;
		if (const HRESULT result = device->CreateCommittedResource3(&heapProps, heapFlags, &resourceDesc, D3D12_BARRIER_LAYOUT_UNDEFINED,
			nullptr, nullptr, 0u, nullptr, IID_PPV_ARGS(buffer.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to create buffer: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return buffer;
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

	template<std::unsigned_integral T>
	constexpr T Adapter::CalculateMaxSize(const UINT bitCount) noexcept
	{
		return bitCount >= std::numeric_limits<T>::digits 
			? std::numeric_limits<T>::max() 
			: T{1} << std::min(bitCount, UINT{std::numeric_limits<T>::digits - 1});
	}
}
