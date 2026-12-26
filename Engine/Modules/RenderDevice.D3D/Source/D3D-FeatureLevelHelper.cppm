/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <d3dcommon.h>

export module PonyEngine.RenderDevice.D3D:FeatureLevelHelper;

import std;

import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice::D3D
{
	[[nodiscard("Pure function")]]
	constexpr Utility::Version ToVersion(D3D_FEATURE_LEVEL featureLevel) noexcept;
}

namespace PonyEngine::RenderDevice::D3D
{
	constexpr Utility::Version ToVersion(const D3D_FEATURE_LEVEL featureLevel) noexcept
	{
		const auto underlyingFeatureLevel = static_cast<std::uint32_t>(featureLevel);
		return Utility::Version(underlyingFeatureLevel >> 12, (underlyingFeatureLevel >> 8) & 0xF,
			(underlyingFeatureLevel >> 4) & 0xF, underlyingFeatureLevel & 0xF);
	}
}
