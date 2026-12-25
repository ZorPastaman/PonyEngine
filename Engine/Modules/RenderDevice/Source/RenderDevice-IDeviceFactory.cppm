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

export module PonyEngine.RenderDevice:IDeviceFactory;

import std;

import :IAdapter;
import :IDevice;

export namespace PonyEngine::RenderDevice
{
	class IDeviceFactory
	{
		PONY_INTERFACE_BODY(IDeviceFactory)

		[[nodiscard("Pure function")]]
		virtual std::size_t AdapterCount() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual const IAdapter& Adapter(std::size_t index) const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::size_t UnsupportedAdapterCount() const noexcept = 0;
		[[nodiscard("Pure function")]]
		virtual const IAdapter& UnsupportedAdapter(std::size_t index) const noexcept = 0;

		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IDevice> CreateDevice(std::size_t adapterIndex) = 0;
	};
}
