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

export module PonyEngine.RenderDevice.Ext:IRenderDeviceHub;

import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice
{
	class IRenderDeviceHub
	{
		PONY_INTERFACE_BODY(IRenderDeviceHub)

		virtual void AddBackendProvider(IBackendProvider& backendProvider) = 0;
		virtual void RemoveBackendProvider(IBackendProvider& backendProvider) = 0;
	};
}
