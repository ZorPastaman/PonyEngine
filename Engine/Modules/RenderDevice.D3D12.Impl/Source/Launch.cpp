/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

#include "PonyEngine/Application/Module.h"
#include "PonyEngine/RenderDevice/D3D12/D3D12ProviderModule.h"

PONY_ENGINE_MODULE(PonyEngine::RenderDevice::D3D12::CreateD3D12ProviderModule, PonyEngineRenderDeviceD3D12Provider, PONY_ENGINE_RENDER_DEVICE_D3D12_ORDER);
