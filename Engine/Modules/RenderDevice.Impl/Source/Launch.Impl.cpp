/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

#include "PonyEngine/RenderDevice/RenderDeviceServiceModule.h"

import PonyEngine.Application;
import PonyEngine.RenderDevice.Impl;

namespace PonyEngine::RenderDevice
{
	std::shared_ptr<Application::IModule> CreateRenderDeviceServiceModule()
	{
		return std::make_shared<RenderDeviceServiceModule>();
	}
}
