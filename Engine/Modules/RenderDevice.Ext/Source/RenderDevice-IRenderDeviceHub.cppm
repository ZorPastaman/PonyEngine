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

import :IBackendProvider;

export namespace PonyEngine::RenderDevice
{
	class IRenderDeviceHub
	{
		PONY_INTERFACE_BODY(IRenderDeviceHub)

		virtual void AddBackendProvider(IBackendProvider& backendProvider) = 0;
		virtual void RemoveBackendProvider(IBackendProvider& backendProvider) = 0;

		[[nodiscard("Pure function")]]
		virtual TextureFormat MakeTextureFormat(std::string_view format) = 0;
		[[nodiscard("Pure function")]]
		virtual bool IsTextureFormatValid(TextureFormat textureFormat) const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual std::string_view GetTextureFormatString(TextureFormat textureFormat) const noexcept = 0;
	};
}
