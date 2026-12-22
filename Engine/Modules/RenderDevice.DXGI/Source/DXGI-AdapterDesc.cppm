/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include "PonyEngine/RenderDevice/DXGI/DXGI.h"

export module PonyEngine.RenderDevice.DXGI:AdapterDesc;

import std;

import :AdapterFlag;

export namespace PonyEngine::RenderDevice::DXGI
{
	struct AdapterDesc final
	{
		std::remove_extent_t<decltype(DXGI_ADAPTER_DESC3::Description)> description[std::extent_v<decltype(DXGI_ADAPTER_DESC3::Description)>];
		UINT vendorId;
		UINT deviceId;
		UINT subSysId;
		UINT revision;
		SIZE_T dedicatedVideoMemory;
		SIZE_T dedicatedSystemMemory;
		SIZE_T sharedSystemMemory;
		LUID adapterLuid;
		AdapterFlag flags;
	};
}
