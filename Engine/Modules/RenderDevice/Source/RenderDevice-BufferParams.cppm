/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BufferParams;

import :BufferCreateOption;
import :BufferProperties;
import :BufferUsage;

export namespace PonyEngine::RenderDevice
{
	struct BufferParams final
	{
		BufferProperties properties;
		BufferCreateOption options = BufferCreateOption::None;
		BufferUsage usage = BufferUsage::None;
	};
}
