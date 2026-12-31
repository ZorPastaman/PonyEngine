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

export module PonyEngine.RenderDevice.D3D12.Impl:Texture;

import std;

import PonyEngine.Memory.WinAPI;
import PonyEngine.RenderDevice;

import :ObjectHelper;
import :ResourceHelper;

export namespace PonyEngine::RenderDevice::D3D12
{
	class Texture final : public ITexture
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit Texture(Memory::ComPtr<ID3D12Resource2> resource) noexcept;
		[[nodiscard("Pure constructor")]]
		Texture(const Texture& other) noexcept = default;
		[[nodiscard("Pure constructor")]]
		Texture(Texture&& other) noexcept = default;

		~Texture() noexcept = default;

		[[nodiscard("Pure function")]]
		virtual std::size_t GetDebugName(std::span<char> name) const override;
		virtual void SetDebugName(std::string_view name) override;

		[[nodiscard("Pure function")]]
		virtual std::optional<HeapTypeVariant> HeapType() const noexcept override;

		Texture& operator =(const Texture& other) noexcept = default;
		Texture& operator =(Texture&& other) noexcept = default;

	private:
		Memory::ComPtr<ID3D12Resource2> resource;
	};
}

namespace PonyEngine::RenderDevice::D3D12
{
	Texture::Texture(Memory::ComPtr<ID3D12Resource2> resource) noexcept :
		resource(std::move(resource))
	{
		assert(this->resource && "Resource is nullptr.");
		const D3D12_RESOURCE_DIMENSION dimension = this->resource->GetDesc1().Dimension;
		assert((dimension == D3D12_RESOURCE_DIMENSION_TEXTURE1D || dimension == D3D12_RESOURCE_DIMENSION_TEXTURE2D || dimension == D3D12_RESOURCE_DIMENSION_TEXTURE3D) && 
			"The resource is not a texture.");
	}

	std::size_t Texture::GetDebugName(const std::span<char> name) const
	{
		return D3D12::GetDebugName(*resource, name);
	}

	void Texture::SetDebugName(const std::string_view name)
	{
		D3D12::SetDebugName(*resource, name);
	}

	std::optional<HeapTypeVariant> Texture::HeapType() const noexcept
	{
		return GetHeapType(*resource);
	}
}
