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

export module PonyEngine.RenderDevice.D3D12.Impl:ShaderModelHelper;

import std;

import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice::D3D12
{
	[[nodiscard("Pure function")]]
	constexpr Utility::Version ToVersion(D3D_SHADER_MODEL shaderModel) noexcept;
}

namespace PonyEngine::RenderDevice::D3D12
{
	constexpr Utility::Version ToVersion(const D3D_SHADER_MODEL shaderModel) noexcept
	{
		const auto underlyingShaderModel = static_cast<std::uint32_t>(shaderModel);
		return Utility::Version(underlyingShaderModel >> 4, underlyingShaderModel & 0xF);
	}
}
