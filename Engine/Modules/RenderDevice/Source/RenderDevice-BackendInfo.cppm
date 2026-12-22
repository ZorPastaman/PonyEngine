/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:BackendInfo;

import std;

import PonyEngine.Utility;

export namespace PonyEngine::RenderDevice
{
	struct BackendInfo final
	{
		std::string_view renderAPIName;
		Utility::Version minimumRenderAPIVersion;
		Utility::Version targetRenderAPIVersion;
	};
}
