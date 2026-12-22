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

export module PonyEngine.RenderDevice:IDevice;

import :IAdapter;

export namespace PonyEngine::RenderDevice
{
	class IDevice
	{
		PONY_INTERFACE_BODY(IDevice)

		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter() const noexcept = 0;
	};
}
