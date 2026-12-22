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

export module PonyEngine.RenderDevice:IRenderDeviceService;

import std;

import :BackendInfo;
import :IBackend;

export namespace PonyEngine::RenderDevice
{
	class IRenderDeviceService
	{
		PONY_INTERFACE_BODY(IRenderDeviceService)

		[[nodiscard("Pure function")]]
		virtual std::size_t BackendCount() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual BackendInfo BackendInfo(std::size_t backendIndex) const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBackend> CreateBackend(std::size_t backendIndex) = 0;
	};
}
