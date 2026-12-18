# PonyEngine.Job.Impl feature module

Job implementation module.

Adds `PonyEngine.Job.Impl` target as a static library.

## Dependencies

- [PonyEngine.Application](../Application)
- [PonyEngine.Core](../Core)
- [PonyEngine.Job](../Job)
- [PonyEngine.Log](../Log)

## CMake variables

These variables are used to configure the build of the module:

| Variable name                           | Default value | Description                                                                                       |
|:----------------------------------------|:-------------:|:--------------------------------------------------------------------------------------------------|
| `PONY_ENGINE_JOB_ORDER`                 | p             | PonyEngine.Job.Impl module initialization order.                                                  |
| `PONY_ENGINE_JOB_RESERVED_THREAD_COUNT` | 3             | PonyEngine.Job.Impl service reserved thread count. Those are threads reserved for other purposes. |
| `PONY_ENGINE_JOB_MIN_THREAD_COUNT`      | 2             | PonyEngine.Job.Impl service minimal thread count.                                                 |
| `PONY_ENGINE_JOB_POOL_SIZE`             | 64            | PonyEngine.Job.Impl pool size of jobs per thread.                                                 |
| `PONY_ENGINE_JOB_MAX_NORMAL_JOB_STREAK` | 8             | PonyEngine.Job.Impl maximum number of normal jobs in a row.                                       |
| `PONY_ENGINE_JOB_THREAD_ROLE`           | Worker        | PonyEngine.Job.Impl worker thread role.                                                           |

## Command line

| Param name          | Values        | Description                                                                                  |
|:--------------------|:--------------|:---------------------------------------------------------------------------------------------|
| --worker-count      | std::size_t   | If set, determines the number of worker threads. It doesn't bypass the minimum worker count. |
| --normal-job-streak | std::uint32_t | If set, determines how many jobs with normal priority can be executed in a row.              |

## For Pony Engine developers

- [Job](Source/Job-Job.cppm) - job implementation;
- [JobPool](Source/Job-JobPool.cppm) - job pool;
- [Worker](Source/Job-Worker.cppm) - worker thread implementation;
- [JobService](Source/Job-JobService.cppm) - job service implementation;
- [JobServiceModule](Source/Job-JobServiceModule.cppm) - job service implementation module.
