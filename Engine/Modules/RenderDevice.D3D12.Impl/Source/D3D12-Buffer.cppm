/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

module;

#include <cassert>

#define NOMINMAX
#include <d3d12.h>

export module PonyEngine.RenderDevice.D3D12.Impl:Buffer;

import std;

import PonyEngine.Memory.WinAPI;
import PonyEngine.RenderDevice;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Buffer final : public IBuffer
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Buffer(Memory::ComPtr<ID3D12Resource2> resource) noexcept;
		[[nodiscard("Pure constructor")]]
		Buffer(const Buffer& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Buffer(Buffer&& other) noexcept = default;

		~Buffer() noexcept = default;

		Buffer& operator =(const Buffer& other) noexcept = default;
		Buffer& operator =(Buffer&& other) noexcept = default;

	private:
		Memory::ComPtr<ID3D12Resource2> resource;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Buffer::Buffer(Memory::ComPtr<ID3D12Resource2> resource) noexcept :
		resource(std::move(resource))
	{
		assert(this->resource && "Resource is nullptr.");
		assert(this->resource->GetDesc1().Dimension == D3D12_RESOURCE_DIMENSION_BUFFER && "Resource is not buffer.");
	}
}
