/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#define NOMINMAX
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:ObjectHelper;

import std;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	std::size_t GetDebugName(ID3D12Object& object, std::span<char> name);
	void SetDebugName(ID3D12Object& object, std::string_view name);
}

namespace PonyEngine::RenderDevice::D3D12
{
	std::size_t GetDebugName(ID3D12Object& object, const std::span<char> name)
	{
		UINT size = static_cast<UINT>(std::min(name.size(), std::size_t{std::numeric_limits<UINT>::max()}));
		if (const HRESULT result = object.GetPrivateData(WKPDID_D3DDebugObjectName, &size, name.data()); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to get name: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}

		return static_cast<std::size_t>(size);
	}

	void SetDebugName(ID3D12Object& object, const std::string_view name)
	{
		if (const HRESULT result = object.SetPrivateData(WKPDID_D3DDebugObjectName, static_cast<UINT>(name.size()), name.data()); FAILED(result)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set name: Result = '0x{:X}'", static_cast<std::make_unsigned_t<HRESULT>>(result)));
		}
	}
}
