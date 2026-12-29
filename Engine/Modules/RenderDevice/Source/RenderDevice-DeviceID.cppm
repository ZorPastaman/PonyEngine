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

template<>
struct std::hash<PonyEngine::RenderDevice::DeviceID> final
{
	[[nodiscard("Pure operator")]]
	std::size_t operator ()(const PonyEngine::RenderDevice::DeviceID& deviceId) const noexcept
	{
		const std::size_t lowHash = std::hash<std::uint64_t>()(deviceId.low);
		const std::size_t highHash = std::hash<std::uint64_t>()(deviceId.high);
		return lowHash ^ (highHash + 0x9E3779B9 + (lowHash << 6) + (lowHash >> 2));
	}
};
