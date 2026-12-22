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

export module PonyEngine.RenderDevice.Ext:IBackendProvider;

import std;

import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice
{
	class IBackendProvider
	{
		PONY_INTERFACE_BODY(IBackendProvider)

		[[nodiscard("Pure function")]]
		virtual BackendInfo Info() const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBackend> CreateBackend() = 0;
	};
}
