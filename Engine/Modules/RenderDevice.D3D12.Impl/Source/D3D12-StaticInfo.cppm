/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/Utility/Body.h"

#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:StaticInfo;

import std;

import PonyEngine.RenderDevice;
import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice::D3D12
{
	struct StaticInfo final
	{
		PONY_NON_CONSTRUCTIBLE_BODY(StaticInfo)

		static constexpr std::string_view RenderAPIName = RenderAPI::Direct3D;
		static constexpr auto RenderAPIVersion = Utility::Version(12, 2);

		static constexpr D3D_FEATURE_LEVEL FeatureLevel = D3D_FEATURE_LEVEL_12_2;
	};
}
