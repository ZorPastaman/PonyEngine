/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.RenderDevice:DeviceID;

import std;

export namespace PonyEngine::RenderDevice
{
	struct DeviceID final
	{
		std::uint64_t low;
		std::uint64_t high;

		constexpr auto operator <=>(const DeviceID& other) const noexcept = default;
	};
}
