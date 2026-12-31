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

export module PonyEngine.RenderDevice:ITexture;

import :IResource;

export namespace PonyEngine::RenderDevice
{
	class ITexture : public IResource
	{
		PONY_INTERFACE_BODY(ITexture)
	};
}
