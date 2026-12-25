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

export module PonyEngine.RenderDevice:RenderAPI;

import std;

export namespace PonyEngine::RenderDevice
{
	/// @brief Default names for render APIs.
	struct RenderAPI final
	{
		PONY_NON_CONSTRUCTIBLE_BODY(RenderAPI)

		static constexpr std::string_view Direct3D12 = "Direct3D 12";
		static constexpr std::string_view Vulkan = "Vulkan";
		static constexpr std::string_view Metal = "Metal";
	};
}
