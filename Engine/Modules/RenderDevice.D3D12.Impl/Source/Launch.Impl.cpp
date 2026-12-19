/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

#include "PonyEngine/RenderDevice/D3D12/D3D12ProviderModule.h"

import PonyEngine.RenderDevice.D3D12.Impl;

namespace PonyEngine::RenderDevice::D3D12
{
	std::shared_ptr<Application::IModule> CreateD3D12ProviderModule()
	{
		return std::make_shared<BackendProviderModule>();
	}
}
