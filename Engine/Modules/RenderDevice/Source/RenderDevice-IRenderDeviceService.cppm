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

import :IBackendProvider;

export namespace PonyEngine::RenderDevice
{
	class IRenderDeviceService
	{
		PONY_INTERFACE_BODY(IRenderDeviceService)

		[[nodiscard("Pure function")]]
		virtual std::size_t BackendProviderCount() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual IBackendProvider& BackendProvider(std::size_t index) noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual const IBackendProvider& BackendProvider(std::size_t index) const noexcept = 0;
	};
}
