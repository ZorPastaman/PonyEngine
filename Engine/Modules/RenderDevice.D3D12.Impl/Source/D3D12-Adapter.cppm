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

import PonyEngine.RenderDevice;
import PonyEngine.RenderDevice.DXGI;
import PonyEngine.RenderDevice.D3D;
import PonyEngine.Text.WinAPI;

import :ShaderModel;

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
		explicit Adapter(DXGI::Adapter adapter);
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
		virtual struct MemoryStatus MemoryStatus() const override;

		Adapter& operator =(const Adapter&) = delete;
		Adapter& operator =(Adapter&&) = delete;

	private:
		[[nodiscard("Pure function")]]
		D3D_FEATURE_LEVEL GetFeatureLevel() const;
		[[nodiscard("Pure function")]]
		D3D_SHADER_MODEL GetShaderModel() const;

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
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Adapter::Adapter(DXGI::Adapter adapter) :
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
				.size = static_cast<std::uint64_t>(dedicatedVideoMemory),
				.buffer = static_cast<std::uint64_t>(localInfo.buffer),
				.usage = static_cast<std::uint64_t>(localInfo.usage)
			},
			.system = SystemMemoryInfo
			{
				.dedicatedSize = static_cast<std::uint64_t>(dedicatedSystemMemory),
				.sharedSize = static_cast<std::uint64_t>(sharedSystemMemory),
				.buffer = static_cast<std::uint64_t>(systemInfo.buffer),
				.usage = static_cast<std::uint64_t>(systemInfo.usage)
			}
		};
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
}
