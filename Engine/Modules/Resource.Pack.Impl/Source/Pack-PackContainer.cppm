/***************************************************
 * MIT License                                     *
 *                                                 *
 * Copyright (c) 2023-present Vladimir Popov       *
 *                                                 *
 * Email: zor1994@gmail.com                        *
 * Repo: https://github.com/ZorPastaman/PonyEngine *
 ***************************************************/

export module PonyEngine.Resource.Pack.Impl:PackContainer;

import std;

import PonyEngine.Resource.Pack;
import PonyEngine.Utility;

import :Pack;

export namespace PonyEngine::Resource::Pack
{
	/// @brief Pack container.
	class PackContainer final
	{
	public:
		[[nodiscard("Pure constructor")]]
		PackContainer() noexcept = default;
		PackContainer(const PackContainer&) = delete;
		PackContainer(PackContainer&&) = delete;

		~PackContainer() noexcept = default;

		/// @brief Gets the size.
		/// @return Size.
		[[nodiscard("Pure function")]]
		std::size_t Size() const noexcept;

		/// @brief Tries to find an index of the @p handle.
		/// @param handle Pack handle.
		/// @return Pack handle index or @p Size() if not found.
		[[nodiscard("Pure function")]]
		std::size_t IndexOf(PackID handle) const noexcept;

		/// @brief Gets a pack handle.
		/// @param index Pack index.
		/// @return Pack handle.
		[[nodiscard("Pure function")]]
		PackID Handle(std::size_t index) const noexcept;
		/// @brief Gets a pack resource collection.
		/// @param index Pack index.
		/// @return Pack resource collection.
		[[nodiscard("Pure function")]]
		ResourceCollection Collection(std::size_t index) const noexcept;
		/// @brief Gets a pack.
		/// @param index Pack index.
		/// @return Pack.
		[[nodiscard("Pure function")]]
		class Pack& Pack(std::size_t index) const noexcept;

		/// @brief Adds the pack.
		/// @param handle Pack handle.
		/// @param collection Pack resource collection.
		/// @param pack Pack.
		void Add(PackID handle, ResourceCollection collection, std::shared_ptr<class Pack> pack);
		/// @brief Removes a pack.
		/// @param index Pack index.
		void Remove(std::size_t index) noexcept;
		/// @brief Clears the container.
		void Clear() noexcept;

		PackContainer& operator =(const PackContainer&) = delete;
		PackContainer& operator =(PackContainer&&) = delete;

	private:
		std::vector<PackID> handles; ///< Pack IDs.
		std::vector<ResourceCollection> collections; ///< Resource collections. Synced with the packs by index.
		std::vector<std::shared_ptr<class Pack>> packs; ///< Packs. Synced with IDs by index.
	};
}

namespace PonyEngine::Resource::Pack
{
	std::size_t PackContainer::Size() const noexcept
	{
		return handles.size();
	}

	std::size_t PackContainer::IndexOf(const PackID handle) const noexcept
	{
		return std::ranges::find(handles, handle) - handles.cbegin();
	}

	PackID PackContainer::Handle(const std::size_t index) const noexcept
	{
		return handles[index];
	}

	ResourceCollection PackContainer::Collection(const std::size_t index) const noexcept
	{
		return collections[index];
	}

	class Pack& PackContainer::Pack(const std::size_t index) const noexcept
	{
		return *packs[index];
	}

	void PackContainer::Add(const PackID handle, const ResourceCollection collection, std::shared_ptr<class Pack> pack)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		handles.push_back(handle);
		const auto handlesScopeGuard = Utility::ScopeGuard([&]() noexcept { handles.pop_back(); }, scopeGuardFlag);
		collections.push_back(collection);
		const auto collectionsScopeGuard = Utility::ScopeGuard([&]() noexcept { collections.pop_back(); }, scopeGuardFlag);
		packs.push_back(std::move(pack));

		scopeGuardFlag.Release();
	}

	void PackContainer::Remove(const std::size_t index) noexcept
	{
		packs.erase(packs.cbegin() + index);
		collections.erase(collections.cbegin() + index);
		handles.erase(handles.cbegin() + index);
	}

	void PackContainer::Clear() noexcept
	{
		handles.clear();
		collections.clear();
		packs.clear();
	}
}
