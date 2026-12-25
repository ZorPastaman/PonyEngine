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
		static constexpr std::array<D3D_FEATURE_LEVEL, 1> FeatureLevels
		{
			D3D_FEATURE_LEVEL_12_2
		};
		static constexpr D3D_FEATURE_LEVEL MinimumFeatureLevel = FeatureLevels.front();
		static constexpr D3D_FEATURE_LEVEL TargetFeatureLevel = FeatureLevels.back();
		static constexpr D3D_SHADER_MODEL MinimumShaderModel = D3D_SHADER_MODEL_6_8;
		static constexpr D3D_SHADER_MODEL TargetShaderModel = D3D_SHADER_MODEL_6_9;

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
		static bool CheckForMinimumFeatureLevelSupport(const DXGI::Adapter& adapter) noexcept;

		[[nodiscard("Must be used")]]
		bool Initialize();

		[[nodiscard("Pure function")]]
		virtual struct DeviceID DeviceID() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view AdapterFriendlyName() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual struct RenderAPIInfo RenderAPIInfo() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::size_t ShaderIRCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct ShaderIRInfo ShaderIRInfo(std::size_t index) const noexcept override;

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

		D3D_FEATURE_LEVEL featureLevel;
		D3D_SHADER_MODEL shaderModel;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Adapter::Adapter(DXGI::Adapter adapter) :
		adapter(std::move(adapter))
	{
		if (const HRESULT result = D3D12CreateDevice(this->adapter.GetUnknownPointer(), MinimumFeatureLevel,
			IID_PPV_ARGS(device.GetAddress())); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to acquire D3D12 device: Result = '0x{:X}'",
				static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
	}

	bool Adapter::CheckForMinimumFeatureLevelSupport(const DXGI::Adapter& adapter) noexcept
	{
		return D3D12CreateDevice(adapter.GetUnknownPointer(), MinimumFeatureLevel, __uuidof(ID3D12Device14), nullptr) == S_FALSE;
	}

	bool Adapter::Initialize()
	{
		featureLevel = GetFeatureLevel();
		shaderModel = GetShaderModel();
		if (shaderModel < MinimumShaderModel)
		{
			return false;
		}

		const DXGI::AdapterDesc adapterDesc = this->adapter.Description();
		if (Miss(DXGI::AdapterFlag::SupportMonitoredFences, adapterDesc.flags))
		{
			return false;
		}
		description = Text::ConvertToString(adapterDesc.description);
		vendorId = adapterDesc.vendorId;
		deviceId = adapterDesc.deviceId;
		subSysId = adapterDesc.subSysId;
		revision = adapterDesc.revision;
		dedicatedVideoMemory = adapterDesc.dedicatedVideoMemory;
		dedicatedSystemMemory = adapterDesc.dedicatedSystemMemory;
		sharedSystemMemory = adapterDesc.sharedSystemMemory;

		return true;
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

	struct RenderAPIInfo Adapter::RenderAPIInfo() const noexcept
	{
		return RenderDevice::RenderAPIInfo
		{
			.name = RenderAPIName,
			.version = D3D::ToVersion(featureLevel)
		};
	}

	std::size_t Adapter::ShaderIRCount() const noexcept
	{
		return 1uz;
	}

	struct ShaderIRInfo Adapter::ShaderIRInfo(const std::size_t index) const noexcept
	{
		assert(index == 0uz && "Out of range.");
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
		auto featureLevels = D3D12_FEATURE_DATA_FEATURE_LEVELS
		{
			.NumFeatureLevels = static_cast<UINT>(FeatureLevels.size()),
			.pFeatureLevelsRequested = FeatureLevels.data()
		};
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_FEATURE_LEVELS, &featureLevels, sizeof(featureLevels)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get supported feature levels: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return featureLevels.MaxSupportedFeatureLevel;
	}

	D3D_SHADER_MODEL Adapter::GetShaderModel() const
	{
		auto shaderModelSupport = D3D12_FEATURE_DATA_SHADER_MODEL{ .HighestShaderModel = TargetShaderModel };
		if (const HRESULT result = device->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &shaderModelSupport, sizeof(shaderModelSupport)); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get supported shader model: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return shaderModelSupport.HighestShaderModel;
	}
}
