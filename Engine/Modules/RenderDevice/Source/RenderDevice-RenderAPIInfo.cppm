/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:RenderAPIInfo;

import std;

import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice
{
	struct RenderAPIInfo final
	{
		std::string_view name;
		Utility::Version version;
	};
}
