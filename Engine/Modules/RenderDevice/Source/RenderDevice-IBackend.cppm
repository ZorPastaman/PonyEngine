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

export module PonyEngine.RenderDevice:IBackend;

import std;

import PonyEngine.Utility;

import :BackendInfo;
import :IDeviceFactory;

export namespace PonyEngine::RenderDevice
{
	class IBackend
	{
		PONY_INTERFACE_BODY(IBackend)

		[[nodiscard("Pure function")]]
		virtual BackendInfo BackendInfo() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IDeviceFactory> CreateDeviceFactory() = 0;
	};
}
