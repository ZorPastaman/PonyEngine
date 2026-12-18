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
#include "PonyEngine/Macro/Text.h"

export module PonyEngine.Job.Impl:JobService;

import std;

import PonyEngine.Application;
import PonyEngine.Job;
import PonyEngine.Log;
import PonyEngine.Math;

import :FutureJob;
import :Job;
import :JobID;
import :Worker;

export namespace PonyEngine::Job
{
	/// @brief Job service.
	class JobService final : public IJobService
	{
	public:
		/// @brief Creates a job service.
		/// @param application Application.
		[[nodiscard("Pure constructor")]]
		explicit JobService(Application::IApplication& application);
		JobService(const JobService&) = delete;
		JobService(JobService&&) = delete;

		~JobService() noexcept;

	private:
		[[nodiscard("Pure function")]]
		virtual std::size_t WorkerCount() const noexcept override;

		virtual JobHandle Schedule(std::move_only_function<void() noexcept> task, const JobParams& params) override;

		virtual void Wait(std::span<const JobHandle> handles) const override;
		[[nodiscard("Pure function")]]
		virtual bool IsCompleted(const JobHandle& handle) const override;

		/// @brief Gets a target thread count.
		/// @param commandLine Command line.
		/// @param concurrency Hardware concurrency.
		/// @return Target thread count.
		[[nodiscard("Pure function")]]
		std::size_t TargetThreadCount(std::span<const std::string_view> commandLine, std::size_t concurrency) const noexcept;
		/// @brief Calculates a max normal job streak.
		/// @param commandLine Command line.
		/// @return Normal job streak.
		[[nodiscard("Pure function")]]
		std::uint32_t NormalJobStreak(std::span<const std::string_view> commandLine) const noexcept;

		/// @brief Finishes workers.
		/// @param count How many workers to finish.
		void Finish(std::size_t count) noexcept;

		/// @brief Gets a free job.
		/// @param initialPoolIndex Initial pool index.
		/// @return Job ID.
		[[nodiscard("Must be used")]]
		JobID GetFreeJob(std::size_t initialPoolIndex) const noexcept;
		/// @brief Gets a job.
		/// @param id Job ID.
		/// @return Job.
		[[nodiscard("Must be used")]]
		Job& GetJob(const JobID& id) const noexcept;

		Application::IApplication* application; ///< Application.
		const Log::ILogService* logService; ///< Log service.

		std::vector<std::unique_ptr<Worker>> workers; ///< Workers.
		std::atomic_size_t targetWorkerIndex; ///< Target worker index. Used and incremented on scheduling a new job.

		std::atomic_size_t jobQueueVersion; ///< Job queue version. Must be incremented each time when a queue of a worker is modified.

		static_assert(std::atomic_size_t::is_always_lock_free, "Size_t is not lock-free");
	};
}

namespace PonyEngine::Job
{
	JobService::JobService(Application::IApplication& application) :
		application{&application},
		logService{this->application->FindInterface<Log::ILogService>()},
		targetWorkerIndex{0uz},
		jobQueueVersion{0uz}
	{
		const std::span<const std::string_view> commandLine = this->application->CommandLine();
		const std::size_t concurrency = std::thread::hardware_concurrency();
		const std::size_t threadCount = std::max(TargetThreadCount(commandLine, concurrency), std::size_t{PONY_ENGINE_JOB_MIN_THREAD_COUNT});
		const std::uint32_t normalJobStreak = NormalJobStreak(commandLine);

		constexpr std::string_view threadRole = PONY_STRINGIFY_VALUE(PONY_ENGINE_JOB_THREAD_ROLE);
		PONY_LOG(logService, Log::LogType::Info, "Creating workers... Thread count: '{}'; Hardware concurrency: '{}'; Thread role: '{}'; Normal job streak: '{}'.",
			threadCount, concurrency, threadRole, normalJobStreak);
		workers.resize(threadCount);

		for (std::size_t i = 0uz; i < threadCount; ++i)
		{
			workers[i] = std::make_unique<Worker>(workers, i, &jobQueueVersion, normalJobStreak);
		}

		const std::optional<std::size_t> threadRoleIndex = threadRole.empty() ? std::optional<std::size_t>() : this->application->FindThreadRole(threadRole);
		PONY_LOG_IF(!threadRole.empty() && !threadRoleIndex, logService, Log::LogType::Warning, "Failed to find thread role index.");
		for (std::size_t i = 0uz; i < threadCount; ++i)
		{
			try
			{
				const std::unique_ptr<Worker>& worker = workers[i];
				worker->Start(*this->application, threadRoleIndex);
				PONY_LOG(logService, Log::LogType::Info, "Worker thread started. ID: '{}'.", worker->ThreadID());
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On starting worker thread.");
				Finish(i);
				throw;
			}
		}
		PONY_LOG(logService, Log::LogType::Info, "Creating workers done.");
	}

	JobService::~JobService() noexcept
	{
		Finish(workers.size());
	}

	std::size_t JobService::WorkerCount() const noexcept
	{
		return workers.size();
	}

	JobHandle JobService::Schedule(std::move_only_function<void() noexcept> task, const JobParams& params)
	{
		if (!task) [[unlikely]]
		{
			throw std::invalid_argument("Task is nullptr");
		}

		const std::size_t workerIndex = targetWorkerIndex.fetch_add(1uz, std::memory_order::relaxed) % workers.size();
		const JobID jobId = GetFreeJob(workerIndex);
		Worker& worker = *workers[jobId.poolIndex];
		Job& job = worker.GetJob(jobId.jobIndex);
		const std::size_t version = job.Version();
		job.Task(std::move(task));
		job.Block(params.dependencies.size());

		const auto handle = ToJobHandle(jobId, version);

		if (params.dependencies.empty())
		{
			worker.AddToQueue(jobId, params.priority);
		}
		else
		{
			auto futureJob = FutureJob{.jobId = jobId, .priority = params.priority};
			for (std::size_t i = 0uz; i < params.dependencies.size(); ++i)
			{
				try
				{
					const JobHandle& dependency = params.dependencies[i];
					const JobID dependencyId = ToJobID(dependency);
					assert(dependencyId.poolIndex < workers.size() && dependencyId.jobIndex < PONY_ENGINE_JOB_POOL_SIZE && "Invalid dependency handle");
					const bool isAdded = GetJob(dependencyId).AddDependent(futureJob, dependency.version);

					if (!isAdded && job.Unblock()) [[unlikely]]
					{
						worker.AddToQueue(jobId, params.priority);
					}
				}
				catch (...)
				{
					job.Task(nullptr);

					for (; i < params.dependencies.size(); ++i)
					{
						if (job.Unblock()) [[unlikely]]
						{
							worker.AddToQueue(jobId, params.priority);
						}
					}

					throw;
				}
			}
		}

		return handle;
	}

	void JobService::Wait(const std::span<const JobHandle> handles) const
	{
		for (const JobHandle& handle : handles)
		{
			const JobID id = ToJobID(handle);
			assert(id.poolIndex < workers.size() && id.jobIndex < PONY_ENGINE_JOB_POOL_SIZE && "Invalid job handle");
			GetJob(id).Wait(handle.version);
		}
	}

	bool JobService::IsCompleted(const JobHandle& handle) const
	{
		const JobID id = ToJobID(handle);
		assert(id.poolIndex < workers.size() && id.jobIndex < PONY_ENGINE_JOB_POOL_SIZE && "Invalid job handle");
		Job& job = GetJob(id);

		if (job.Version() == handle.version)
		{
			return false;
		}

		std::atomic_thread_fence(std::memory_order::acquire);
		return true;
	}

	std::size_t JobService::TargetThreadCount(const std::span<const std::string_view> commandLine, const std::size_t concurrency) const noexcept
	{
		constexpr std::string_view arg = "--worker-count";
		if (const auto position = std::ranges::find(commandLine, arg); position != commandLine.end()) [[unlikely]]
		{
			const std::size_t positionIndex = position - commandLine.cbegin();
			const std::size_t threadCountIndex = positionIndex + 1uz;
			if (threadCountIndex < commandLine.size()) [[likely]]
			{
				const std::string_view threadCountText = commandLine[threadCountIndex];
				std::size_t threadCount;
				const auto [ptr, ec] = std::from_chars(threadCountText.data(), threadCountText.data() + threadCountText.size(), threadCount);
				if (ec == std::errc{}) [[likely]]
				{
					return threadCount;
				}
				else [[unlikely]]
				{
					PONY_LOG(logService, Log::LogType::Warning, "Invalid thread count specified after '{}'. Error: '{}'.", arg, std::to_underlying(ec));
				}
			}
			else [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "No thread count specified after '{}'.", arg);
			}
		}

		return Math::DifferenceClamp(concurrency, std::size_t{PONY_ENGINE_JOB_RESERVED_THREAD_COUNT});
	}

	std::uint32_t JobService::NormalJobStreak(const std::span<const std::string_view> commandLine) const noexcept
	{
		constexpr std::string_view arg = "--normal-job-streak";
		if (const auto position = std::ranges::find(commandLine, arg); position != commandLine.end()) [[unlikely]]
		{
			const std::size_t positionIndex = position - commandLine.cbegin();
			const std::size_t streakIndex = positionIndex + 1uz;
			if (streakIndex < commandLine.size()) [[likely]]
			{
				const std::string_view streakText = commandLine[streakIndex];
				std::uint32_t streak;
				const auto [ptr, ec] = std::from_chars(streakText.data(), streakText.data() + streakText.size(), streak);
				if (ec == std::errc{}) [[likely]]
				{
					return streak;
				}
				else [[unlikely]]
				{
					PONY_LOG(logService, Log::LogType::Warning, "Invalid normal job streak specified after '{}'. Error: '{}'.", arg, std::to_underlying(ec));
				}
			}
			else [[unlikely]]
			{
				PONY_LOG(logService, Log::LogType::Warning, "No normal job streak specified after '{}'.", arg);
			}
		}

		return PONY_ENGINE_JOB_MAX_NORMAL_JOB_STREAK;
	}

	void JobService::Finish(const std::size_t count) noexcept
	{
		PONY_LOG(logService, Log::LogType::Info, "Destroying workers...");
		for (std::size_t i = count; i-- > 0uz; )
		{
			PONY_LOG(logService, Log::LogType::Info, "Stopping worker thread ID: '{}'.", workers[i]->ThreadID());
			workers[i]->Stop();
		}

		jobQueueVersion.fetch_add(1uz, std::memory_order::release);
		jobQueueVersion.notify_all();

		for (std::size_t i = count; i-- > 0uz; )
		{
			workers[i]->Join();
		}
		PONY_LOG(logService, Log::LogType::Info, "Destroying workers done.");
	}

	JobID JobService::GetFreeJob(const std::size_t initialPoolIndex) const noexcept
	{
		auto job = JobID{};
		for (std::size_t i = initialPoolIndex; !job.IsValid(); i = (i + 1uz) % workers.size())
		{
			job = workers[i]->AcquireJob();
		}

		return job;
	}

	Job& JobService::GetJob(const JobID& id) const noexcept
	{
		return workers[id.poolIndex]->GetJob(id.jobIndex);
	}
}
