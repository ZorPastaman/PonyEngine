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

#include "PonyEngine/Log/Log.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <avrt.h>

export module PonyEngine.Application.Impl.WinAPI:ThreadHelper;

import std;

import PonyEngine.Hash;
import PonyEngine.Log;
import PonyEngine.Utility;

import :ThreadRole;
import :ThreadRoleList;

namespace PonyEngine::Application
{
	/// @brief Gets thread role hashes.
	/// @return Thread role hashes. Synced with thread roles by index.
	[[nodiscard("Pure function")]]
	static constexpr std::array<std::uint32_t, ThreadRoles.size()> GetThreadRoleNameHashes() noexcept
	{
		std::array<std::uint32_t, ThreadRoles.size()> hashes;
		for (std::size_t i = 0uz; i < ThreadRoles.size(); ++i)
		{
			hashes[i] = Hash::FNV1a32(ThreadRoles[i].first);
		}

		return hashes;
	}

	/// @brief Checks if the hashes are unique.
	/// @param elements Hash elements.
	/// @return @a True if they're unique; @a false otherwise.
	[[nodiscard("Pure function")]]
	static constexpr bool AreHashesUnique(const std::span<const std::uint32_t> elements) noexcept
	{
		for (std::size_t i = 1uz; i < elements.size(); ++i)
		{
			for (std::size_t j = 0uz; j < i; ++j)
			{
				if (elements[i] == elements[j])
				{
					return false;
				}
			}
		}

		return true;
	}

	/// @brief Calculates how many unique mmcss task names are in thread roles.
	/// @return Unique mmcss task name count.
	[[nodiscard("Pure function")]]
	static constexpr std::size_t CalculateUniqueMMCSSTaskNameCount() noexcept
	{
		std::size_t nameCount = 0uz;
		for (std::size_t i = 0uz; i < ThreadRoles.size(); ++i)
		{
			if (!ThreadRoles[i].second.mmcssTask.empty())
			{
				bool found = false;
				for (std::size_t j = 0uz; j < i && !found; ++j)
				{
					found = ThreadRoles[i].second.mmcssTask == ThreadRoles[j].second.mmcssTask;
				}

				nameCount += !found;
			}
		}

		return nameCount;
	}

	/// @brief Gets task index to unique task index map.
	/// @return Task index map.
	[[nodiscard("Pure function")]]
	static constexpr std::array<std::size_t, ThreadRoles.size()> GetTaskIndexMap() noexcept
	{
		std::array<std::size_t, ThreadRoles.size()> indexMap;

		for (std::size_t i = 0uz, uniqueIndex = 0uz; i < ThreadRoles.size(); ++i)
		{
			if (ThreadRoles[i].second.mmcssTask.empty())
			{
				indexMap[i] = std::numeric_limits<std::size_t>::max();
			}
			else
			{
				std::optional<std::size_t> foundIndex = std::nullopt;
				for (std::size_t j = 0uz; j < i; ++j)
				{
					if (ThreadRoles[i].second.mmcssTask == ThreadRoles[j].second.mmcssTask)
					{
						foundIndex = j;
						break;
					}
				}

				if (foundIndex)
				{
					indexMap[i] = *foundIndex;
				}
				else
				{
					indexMap[i] = uniqueIndex++;
				}
			}
		}

		return indexMap;
	}

	/// @brief Makes a zero array.
	/// @tparam T Element type.
	/// @tparam Size Array size.
	/// @return Zero array.
	template<Utility::Arithmetic T, std::size_t Size> [[nodiscard("Pure function")]]
	static constexpr std::array<T, Size> MakeZeroArray()
	{
		std::array<T, Size> array;
		std::ranges::fill(array, T{0});
		return array;
	}

	static constexpr std::size_t UniqueMMCSSTaskNameCount = CalculateUniqueMMCSSTaskNameCount(); ///< Unique mmcss task name count.

	static constexpr std::array<std::uint32_t, ThreadRoles.size()> ThreadRoleNameHashes = GetThreadRoleNameHashes(); ///< Thread role name hashes.
	static_assert(AreHashesUnique(ThreadRoleNameHashes), "Same thread role is added twice or hash collision occured");

	static constexpr std::array<std::size_t, ThreadRoles.size()> MMCSSTaskIndexMap = GetTaskIndexMap(); ///< MMCSS task index map.
	static std::array<DWORD, UniqueMMCSSTaskNameCount> MMCSSTaskIndices = MakeZeroArray<DWORD, UniqueMMCSSTaskNameCount>(); ///< MMCSS task indices.
	static std::array<std::mutex, UniqueMMCSSTaskNameCount> MMCSSTaskMutexes; ///< MMCSS task mutexes.
}

export namespace PonyEngine::Application
{
	constexpr std::size_t ThreadRoleCount = ThreadRoles.size(); ///< Thread role count.

	/// @brief Gets a thread role ID.
	/// @param index Thread role index.
	/// @return Thread role ID.
	[[nodiscard("Pure function")]]
	std::string_view GetThreadRoleID(std::size_t index) noexcept;
	/// @brief Gets thread role index.
	/// @param role Thread role.
	/// @return Thread role index.
	[[nodiscard("Pure function")]]
	std::optional<std::size_t> GetThreadRoleIndex(std::string_view role) noexcept;
	/// @brief Logs thread roles.
	/// @param logService Log service.
	void LogThreadRoles(const Log::ILogService* logService) noexcept;

	/// @brief Sets thread priority.
	/// @param thread Thread.
	/// @param roleIndex Thread role index.
	void SetThreadPriority(HANDLE thread, std::size_t roleIndex);

	/// @brief Sets thread mmcss task.
	/// @param roleIndex Thread role index.
	/// @return MMCSS task handle.
	[[nodiscard("Must be used")]]
	HANDLE SetThreadMMCSS(std::size_t roleIndex);
	/// @brief Sets mmcss task priority.
	/// @param mmcssHandle MMCSS task handle.
	/// @param roleIndex Thread role index.
	void SetThreadMMCSSPriority(HANDLE mmcssHandle, std::size_t roleIndex);
	/// @brief Reverts the mmcss task.
	/// @param mmcssHandle MMCSS task handle.
	void RevertThreadMMCSS(HANDLE mmcssHandle);
}

namespace PonyEngine::Application
{
	std::string_view GetThreadRoleID(const std::size_t index) noexcept
	{
		return ThreadRoles[index].first;
	}

	std::optional<std::size_t> GetThreadRoleIndex(const std::string_view role) noexcept
	{
		const std::uint32_t roleHash = Hash::FNV1a32(role);
		const std::size_t index = std::ranges::find(ThreadRoleNameHashes, roleHash) - ThreadRoleNameHashes.cbegin();
		return index < ThreadRoleNameHashes.size() && ThreadRoles[index].first == role ? index : std::optional<std::size_t>();
	}

	void LogThreadRoles(const Log::ILogService* const logService) noexcept
	{
		PONY_LOG(logService, Log::LogType::Info, "Thread roles:");
		for (std::size_t i = 0uz; i < ThreadRoles.size(); ++i)
		{
			const auto& [roleId, role] = ThreadRoles[i];
			PONY_LOG(logService, Log::LogType::Info, "Role: '{}'; Priority: '{}'; MMCSS: '{}'; MMCSS Priority: '{}'.",
				roleId, role.threadPriority, role.mmcssTask, std::to_underlying(role.mmcssPriority));
		}
	}

	void SetThreadPriority(const HANDLE thread, const std::size_t roleIndex)
	{
		const int threadPriority = ThreadRoles[roleIndex].second.threadPriority;
		if (!::SetThreadPriority(thread, threadPriority)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set thread priority: Priority = '0x{:X}'; Error code = '0x{:X}'", threadPriority, GetLastError()));
		}
	}

	HANDLE SetThreadMMCSS(const std::size_t roleIndex)
	{
		const std::string_view mmcssTask = ThreadRoles[roleIndex].second.mmcssTask;
		if (mmcssTask.empty())
		{
			return nullptr;
		}

		const std::size_t mmcssTaskIndex = MMCSSTaskIndexMap[roleIndex];
		DWORD& taskIndex = MMCSSTaskIndices[mmcssTaskIndex];
		const auto lock = std::lock_guard(MMCSSTaskMutexes[mmcssTaskIndex]);
		const HANDLE mmcssHandle = AvSetMmThreadCharacteristicsA(mmcssTask.data(), &taskIndex);
		if (!mmcssHandle) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set mmcss thread task: Task = '{}'; Error code = '0x{:X}'", mmcssTask, GetLastError()));
		}

		return mmcssHandle;
	}

	void SetThreadMMCSSPriority(const HANDLE mmcssHandle, const std::size_t roleIndex)
	{
		assert(mmcssHandle && "MMCSS handle is nullptr.");

		const AVRT_PRIORITY mmcssPriority = ThreadRoles[roleIndex].second.mmcssPriority;
		if (!AvSetMmThreadPriority(mmcssHandle, mmcssPriority)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to set mmcss thread priority: TaskHandle = '0x{:X}'; Priority = '{}'; Error code = '0x{:X}'",
				reinterpret_cast<std::uintptr_t>(mmcssHandle), std::to_underlying(mmcssPriority), GetLastError()));
		}
	}

	void RevertThreadMMCSS(const HANDLE mmcssHandle)
	{
		assert(mmcssHandle && "MMCSS handle is nullptr.");

		if (!AvRevertMmThreadCharacteristics(mmcssHandle)) [[unlikely]]
		{
			throw std::runtime_error(std::format("Failed to revert mmcss task: Error code = '0x{:X}'", GetLastError()));
		}
	}
}
