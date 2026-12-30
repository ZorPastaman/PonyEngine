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

export module PonyEngine.RenderDevice.Impl:RenderDeviceService;

import std;

import PonyEngine.Application;
import PonyEngine.Hash;
import PonyEngine.RenderDevice.Ext;

export namespace PonyEngine::RenderDevice
{
	class RenderDeviceService final : public IRenderDeviceService, public IRenderDeviceHub
	{
	public:
		[[nodiscard("Pure constructor")]]
		explicit RenderDeviceService(Application::IApplication& application);
		RenderDeviceService(const RenderDeviceService&) = delete;
		RenderDeviceService(RenderDeviceService&&) = delete;

		~RenderDeviceService() noexcept;

		[[nodiscard("Pure function")]]
		virtual std::size_t BackendCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual struct BackendInfo BackendInfo(std::size_t backendIndex) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::shared_ptr<IBackend> CreateBackend(std::size_t backendIndex) override;

		[[nodiscard("Pure function")]]
		virtual TextureFormat MakeTextureFormat(std::string_view format) override;
		[[nodiscard("Pure function")]]
		virtual bool IsTextureFormatValid(TextureFormat textureFormat) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view GetTextureFormatString(TextureFormat textureFormat) const override;

		virtual void AddBackendProvider(IBackendProvider& backendProvider) override;
		virtual void RemoveBackendProvider(IBackendProvider& backendProvider) override;

		RenderDeviceService& operator =(const RenderDeviceService&) = delete;
		RenderDeviceService& operator =(RenderDeviceService&&) = delete;

	private:
		Application::IApplication* application;

		std::vector<IBackendProvider*> backendProviders;

		std::unordered_map<TextureFormat, std::string> textureFormatMap;
		mutable std::shared_mutex textureFormatMapMutex;
	};
}

namespace PonyEngine::RenderDevice
{
	RenderDeviceService::RenderDeviceService(Application::IApplication& application) :
		application{&application}
	{
	}

	RenderDeviceService::~RenderDeviceService() noexcept
	{
		assert(backendProviders.empty() && "Some backend providers weren't removed.");
	}

	std::size_t RenderDeviceService::BackendCount() const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return backendProviders.size();
	}

	struct BackendInfo RenderDeviceService::BackendInfo(const std::size_t backendIndex) const noexcept
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return backendProviders[backendIndex]->Info();
	}

	std::shared_ptr<IBackend> RenderDeviceService::CreateBackend(const std::size_t backendIndex)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		return backendProviders[backendIndex]->CreateBackend();
	}

	TextureFormat RenderDeviceService::MakeTextureFormat(const std::string_view format)
	{
		const auto textureFormat = TextureFormat{.id = Hash::FNV1a64(format)};

		const auto lock = std::unique_lock(textureFormatMapMutex);
		if (const auto position = textureFormatMap.find(textureFormat); position != textureFormatMap.cend())
		{
			if (position->second != format) [[unlikely]]
			{
				throw std::overflow_error("Hash collision");
			}
		}
		else
		{
			textureFormatMap.emplace(textureFormat, format);
		}

		return textureFormat;
	}

	bool RenderDeviceService::IsTextureFormatValid(const TextureFormat textureFormat) const noexcept
	{
		const auto lock = std::shared_lock(textureFormatMapMutex);
		return textureFormatMap.contains(textureFormat);
	}

	std::string_view RenderDeviceService::GetTextureFormatString(const TextureFormat textureFormat) const
	{
		const auto lock = std::shared_lock(textureFormatMapMutex);
		
		const auto position = textureFormatMap.find(textureFormat);
		if (position == textureFormatMap.cend()) [[unlikely]]
		{
			throw std::invalid_argument("Invalid texture format");
		}

		return position->second;
	}

	void RenderDeviceService::AddBackendProvider(IBackendProvider& backendProvider)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		assert(!std::ranges::contains(backendProviders, &backendProvider) && "Backend provider already added");
		backendProviders.push_back(&backendProvider);
	}

	void RenderDeviceService::RemoveBackendProvider(IBackendProvider& backendProvider)
	{
		assert(std::this_thread::get_id() == application->MainThreadID() && "Must be called on main thread");
		const auto position = std::ranges::find(backendProviders, &backendProvider);
		assert(position != backendProviders.end() && "Backend provider not found");
		backendProviders.erase(position);
	}
}
