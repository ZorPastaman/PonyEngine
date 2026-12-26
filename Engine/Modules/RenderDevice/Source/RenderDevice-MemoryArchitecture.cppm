/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:MemoryArchitecture;

import std;

export namespace PonyEngine::RenderDevice
{
	struct UniformMemoryAccess final
	{
		bool cacheCoherent = false;
	};

	struct MemoryArchitecture final
	{
		std::optional<UniformMemoryAccess> uniformMemoryAccess;
		bool tileBased = false;
	};
}
