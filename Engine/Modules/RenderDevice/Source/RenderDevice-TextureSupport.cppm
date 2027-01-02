/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:TextureSupport;

import :TextureFeature;

export namespace PonyEngine::RenderDevice
{
	struct TextureSupport final
	{
		TextureFeature features = TextureFeature::None;
	};
}
