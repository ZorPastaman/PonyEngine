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

export module PonyEngine.Job.Impl:Worker;

import std;

import PonyEngine.Application;
import PonyEngine.Job;
import PonyEngine.Log;

import :FutureJob;
import :Job;
import :JobID;
import :JobPool;
import :JobQueue;

export namespace PonyEngine::Job
{
	/// @brief Worker.
	class Worker final
	{
	public:
		/// @brief Creates a worker.
		/// @param workers All workers.
		/// @param myIndex This worker index in the @p workers.
		/// @param jobQueueVersion Shared job queue version.
		/// @param normalJobStreak How many jobs with normal priority can be executed in a row.
		[[nodiscard("Pure constructor")]]
		Worker(std::span<const std::unique_ptr<Worker>> workers, std::size_t myIndex, std::atomic_size_t* jobQueueVersion, std::uint32_t normalJobStreak);
		Worker(const Worker&) = delete;
		Worker(Worker&&) = delete;

		~Worker() noexcept = default;

		/// @brief Gets the thread ID.
		/// @return Thread ID.
		/// @note The worker must be started before calling this.
		[[nodiscard("Pure function")]]
		std::thread::id ThreadID() const noexcept;
		/// @brief Starts the worker.
		/// @param application Application.
		/// @param threadRoleIndex Thread role index.
		/// @note The worker mustn't be started or stopped before calling this.
		void Start(Application::IApplication& application, std::optional<std::size_t> threadRoleIndex);
		/// @brief Stops the worker.
		void Stop() noexcept;
		/// @brief Joins the worker thread.
		/// @note The thread must be started and then stopped before calling this.
		void Join() noexcept;

		/// @brief Tries to acquire a job.
		/// @return Job ID. May be invalid.
		[[nodiscard("Must be used")]]
		JobID AcquireJob() noexcept;
		/// @brief Gets a job.
		/// @param index Job index.
		/// @return Job.
		[[nodiscard("Pure function")]]
		Job& GetJob(std::size_t index) noexcept;
		/// @brief Adds a job to a queue.
		/// @param jobId Job ID. Must be a job acquired from this worker.
		/// @param priority Job priority.
		void AddToQueue(const JobID& jobId, JobPriority priority) noexcept;

		Worker& operator =(const Worker&) = delete;
		Worker& operator =(Worker&&) = delete;

	private:
		/// @brief Worker main function.
		void Work() noexcept;

		/// @brief Gets a job queue by priority.
		/// @param priority priority.
		/// @return Job queue.
		[[nodiscard("Pure function")]]
		JobQueue& GetJobQueue(JobPriority priority) noexcept;

		/// @brief Finds a next job to execute.
		/// @return Next job.
		[[nodiscard("Must be used")]]
		JobID FindJob() noexcept;
		/// @brief Finds a next job to execute.
		/// @param priority priority.
		/// @return Next job.
		[[nodiscard("Must be used")]]
		JobID FindJob(JobPriority priority) noexcept;
		/// @brief Gets a job from the local queue.
		/// @param priority priority.
		/// @return Next job.
		[[nodiscard("Must be used")]]
		JobID GetJob(JobPriority priority) noexcept;
		/// @brief Tries to steal a job from other workers.
		/// @param priority priority.
		/// @return Next job.
		[[nodiscard("Must be used")]]
		JobID StealJob(JobPriority priority) const noexcept;
		/// @brief Tries to get a job from the local queue.
		/// @param priority priority.
		/// @return Next job.
		[[nodiscard("Must be used")]]
		JobID GrabJob(JobPriority priority) noexcept;

		/// @brief Increments the global job queue version.
		void IncrementJobQueueVersion() const noexcept;

		JobPool jobPool; ///< Job pool.
		JobQueue highJobQueue; ///< Queue of jobs with high priority.
		JobQueue normalJobQueue; ///< Queue of jobs with normal priority.
		JobQueue lowJobQueue; ///< Queue of jobs with low priority.
		std::uint32_t normalJobStreak; ///< How many jobs with normal priority can be executed in a row.
		std::uint32_t executedNormalJobCount; ///< How many jobs with normal priority executed.
		std::atomic_size_t* jobQueueVersion; ///< Global job queue version.

		std::span<const std::unique_ptr<Worker>> workers; ///< All workers list.
		std::size_t myIndex; ///< This worker index in the @p workers.

		std::optional<std::thread> thread; ///< Worker thread.
		std::atomic_bool running; ///< Is the worker running?

		static_assert(std::atomic_bool::is_always_lock_free, "Bool is not lock-free");
		static_assert(std::atomic_size_t::is_always_lock_free, "Size_t is not lock-free");
	};
}

namespace PonyEngine::Job
{
	Worker::Worker(const std::span<const std::unique_ptr<Worker>> workers, const std::size_t myIndex, std::atomic_size_t* const jobQueueVersion, const std::uint32_t normalJobStreak) :
		normalJobStreak{normalJobStreak},
		executedNormalJobCount{0u},
		jobQueueVersion{jobQueueVersion},
		workers(workers),
		myIndex{myIndex},
		running{true}
	{
		assert(this->myIndex < this->workers.size() && "Wrong worker index.");
		assert(this->jobQueueVersion && "The job queue version is nullptr.");
	}

	std::thread::id Worker::ThreadID() const noexcept
	{
		assert(thread && "The thread wasn't created.");
		return thread->get_id();
	}

	void Worker::Start(Application::IApplication& application, const std::optional<std::size_t> threadRoleIndex)
	{
		assert(!thread && "The thread was already started.");
		assert(running.load(std::memory_order::relaxed) && "The worker is stopped.");
		
		const Log::ILogService* const logService = application.FindInterface<Log::ILogService>();
		thread = application.CreateThread([this] { Work(); }, Application::ThreadParams
		{
			.roleIndex = threadRoleIndex,
			.onBeginException = [ls = logService](const std::exception_ptr& exception) noexcept
			{
				PONY_LOG(ls, Log::LogType::Error, exception, "On beginning worker thread. ID: '{}'.", std::this_thread::get_id());
				return true;
			},
			.onEndException = [ls = logService](const std::exception_ptr& exception) noexcept
			{
				PONY_LOG(ls, Log::LogType::Error, exception, "On ending worker thread. ID: '{}'.", std::this_thread::get_id());
			}
		});
	}

	void Worker::Stop() noexcept
	{
		running.store(false, std::memory_order::relaxed);
	}

	void Worker::Join() noexcept
	{
		assert(thread && "The thread wasn't created.");
		assert(!running.load(std::memory_order::relaxed) && "The worker wasn't stopped.");
		thread->join();
	}

	JobID Worker::AcquireJob() noexcept
	{
		const std::optional<std::size_t> jobIndex = jobPool.AcquireJob();
		return jobIndex ? JobID{.poolIndex = myIndex, .jobIndex = *jobIndex} : JobID{};
	}

	Job& Worker::GetJob(const std::size_t index) noexcept
	{
		return jobPool.GetJob(index);
	}

	void Worker::AddToQueue(const JobID& jobId, const JobPriority priority) noexcept
	{
		assert(jobId.poolIndex == myIndex && "Wrong pool index.");

		GetJobQueue(priority).AddJob(jobId);

		IncrementJobQueueVersion();
	}

	void Worker::Work() noexcept
	{
		while (running.load(std::memory_order::relaxed))
		{
			const std::size_t initialJobQueueVersion = jobQueueVersion->load(std::memory_order::acquire);
			if (const JobID jobId = FindJob(); jobId.IsValid())
			{
				JobPool& executedJobPool = workers[jobId.poolIndex]->jobPool;
				Job& job = executedJobPool.GetJob(jobId.jobIndex);
				job.Execute();
				job.Task(nullptr);
				job.IncrementVersion();
				job.ProcessDependents([&](const FutureJob& dependentJob) noexcept
				{
					Worker& dependentWorker = *workers[dependentJob.jobId.poolIndex];
					if (Job& dependent = dependentWorker.jobPool.GetJob(dependentJob.jobId.jobIndex); dependent.Unblock())
					{
						dependentWorker.AddToQueue(dependentJob.jobId, dependentJob.priority);
					}
				});
				executedJobPool.ReleaseJob(jobId.jobIndex);
			}
			else
			{
				jobQueueVersion->wait(initialJobQueueVersion, std::memory_order::relaxed);
			}
		}
	}

	JobQueue& Worker::GetJobQueue(const JobPriority priority) noexcept
	{
		switch (priority)
		{
		case JobPriority::Low:
			return lowJobQueue;
		case JobPriority::Normal:
			return normalJobQueue;
		case JobPriority::High:
			return highJobQueue;
		default: [[unlikely]]
			assert(false && "Invalid job priority.");
			return normalJobQueue;
		}
	}

	JobID Worker::FindJob() noexcept
	{
		constexpr std::array<JobPriority, 3> defaultPriorityOrder = { JobPriority::High, JobPriority::Normal, JobPriority::Low };
		constexpr std::array<JobPriority, 3> modifiedPriorityOrder = { JobPriority::High, JobPriority::Low, JobPriority::Normal };
		const std::array<JobPriority, 3>& priorityOrder = executedNormalJobCount >= normalJobStreak ? modifiedPriorityOrder : defaultPriorityOrder;

		auto job = JobID{};
		auto priority = JobPriority::Normal;

		for (std::size_t i = 0uz; i < priorityOrder.size() && !job.IsValid(); ++i)
		{
			priority = priorityOrder[i];
			job = FindJob(priority);
		}

		if (job.IsValid())
		{
			executedNormalJobCount += priority == JobPriority::Normal;
			executedNormalJobCount = priority == JobPriority::Low ? 0u : executedNormalJobCount;
		}

		return job;
	}

	JobID Worker::FindJob(const JobPriority priority) noexcept
	{
		const JobID job = GetJob(priority);
		return job.IsValid() ? job : StealJob(priority);
	}

	JobID Worker::GetJob(const JobPriority priority) noexcept
	{
		const JobID job = GetJobQueue(priority).GetJob();

		if (job.IsValid())
		{
			IncrementJobQueueVersion();
		}

		return job;
	}

	JobID Worker::StealJob(const JobPriority priority) const noexcept
	{
		auto job = JobID{};

		for (std::size_t i = 1uz; i < workers.size() && !job.IsValid(); ++i)
		{
			const std::size_t workerIndex = (myIndex + i) % workers.size();
			job = workers[workerIndex]->GrabJob(priority);
		}

		return job;
	}

	JobID Worker::GrabJob(const JobPriority priority) noexcept
	{
		const JobID job = GetJobQueue(priority).StealJob();

		if (job.IsValid())
		{
			IncrementJobQueueVersion();
		}

		return job;
	}

	void Worker::IncrementJobQueueVersion() const noexcept
	{
		jobQueueVersion->fetch_add(1uz, std::memory_order::release);
		jobQueueVersion->notify_one();
	}
}
