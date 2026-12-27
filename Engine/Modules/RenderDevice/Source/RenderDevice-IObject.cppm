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

export module PonyEngine.RenderDevice:IObject;

import std;

export namespace PonyEngine::RenderDevice
{
	class IObject
	{
		PONY_INTERFACE_BODY(IObject)

		[[nodiscard("Pure function")]]
		virtual std::size_t GetDebugName(std::span<char> name = std::span<char>()) const = 0;
		virtual void SetDebugName(std::string_view name) = 0;
	};
}
