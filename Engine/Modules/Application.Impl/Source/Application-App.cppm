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

#include "PonyEngine/Application/Module.h"
#include "PonyEngine/Log/Log.h"
#include "PonyEngine/Macro/Text.h"

export module PonyEngine.Application.Impl:App;

import std;

import PonyEngine.Application;
import PonyEngine.Chrono;
import PonyEngine.Container;
import PonyEngine.Format;
import PonyEngine.Log;
import PonyEngine.Thread;
import PonyEngine.Utility;

import :Buffer;
import :IdentityUtility;
import :IProcess;
import :PathUtility;

export namespace PonyEngine::Application
{
	/// @brief Application.
	/// @note The user must control the flow in a correct way. This class doesn't enforce it.
	class App final : public IApplication
	{
	public:
		/// @brief Creates an application.
		/// @param commandLine Command line.
		/// @param executableFile Executable file path.
		/// @param localDataDirectory Local data directory.
		/// @param userDataDirectory User data directory.
		/// @param tempDataDirectory Temporary data directory.
		/// @param process Process.
		[[nodiscard("Pure constructor")]]
		App(std::span<const std::string_view> commandLine, std::filesystem::path executableFile,
			std::filesystem::path localDataDirectory, std::filesystem::path userDataDirectory, std::filesystem::path tempDataDirectory, IProcess& process);
		App(const App&) = delete;
		App(App&&) = delete;

		~App() noexcept;

		[[nodiscard("Pure function")]] 
		virtual std::string_view EngineName() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual Utility::Version EngineVersion() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::string_view EngineTitle() const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual std::string_view CompanyName() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::string_view ProjectName() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual Utility::Version ProjectVersion() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::string_view CompanyTitle() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::string_view ProjectTitle() const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& ExecutableFile() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& ExecutableDirectory() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& RootDirectory() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& LocalDataDirectory() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& UserDataDirectory() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual const std::filesystem::path& TempDataDirectory() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual Application::ProcessID ProcessID() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::thread::id MainThreadID() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::span<const std::string_view> CommandLine() const noexcept override;

		[[nodiscard("Pure function")]]
		virtual MemoryStatus GetMemoryStatus() const override;

		[[nodiscard("Pure function")]]
		virtual std::optional<int> ExitCode() const noexcept override;
		virtual void Stop(int exitCode = 0) noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::uint64_t FrameCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::time_point<std::chrono::steady_clock> StartTimePoint() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::time_point<std::chrono::steady_clock> PrevFrameTimePoint() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::time_point<std::chrono::steady_clock> ThisFrameTimePoint() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::chrono::time_point<std::chrono::steady_clock> NextFrameTimePoint() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::time_point<std::chrono::steady_clock> NowTimePoint() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::nanoseconds PrevFrameTime() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::nanoseconds ThisFrameTime() const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::chrono::nanoseconds NextFrameTime() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::nanoseconds NowTime() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::nanoseconds DeltaTime() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::chrono::nanoseconds TargetFrameTime() const noexcept override;
		virtual void TargetFrameTime(std::chrono::nanoseconds frameTime) noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::chrono::nanoseconds NextFrameBusySpinLength() const noexcept override;
		virtual void NextFrameBusySpinLength(std::chrono::nanoseconds spinLength) noexcept override;

		[[nodiscard("Pure function")]] 
		virtual void* FindInterface(std::type_index type) const noexcept override;

		[[nodiscard("Pure function")]] 
		virtual std::shared_ptr<IBuffer> CreateBuffer(std::size_t size, std::size_t alignment) override;

		[[nodiscard("Pure function")]]
		virtual std::size_t ThreadRoleCount() const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::string_view ThreadRole(std::size_t index) const noexcept override;
		[[nodiscard("Pure function")]]
		virtual std::optional<std::size_t> FindThreadRole(std::string_view role) const noexcept override;
		[[nodiscard("Pure function")]] 
		virtual std::thread CreateThread(std::move_only_function<void()> func, ThreadParams params) override;

		[[nodiscard("Pure function")]] 
		virtual std::shared_ptr<ISleeper> CreateSleeper() override;

		/// @brief Initializes early modules.
		void InitializeEarly();
		/// @brief Finalizes early modules.
		void FinalizeEarly() noexcept;
		/// @brief Initializes normal modules.
		void InitializeNormal();
		/// @brief Finalizes normal modules.
		void FinalizeNormal() noexcept;
		/// @brief Initializes late modules.
		void InitializeLate();
		/// @brief Finalizes late modules.
		void FinalizeLate() noexcept;
		/// @brief Begins the main loop.
		void Begin();
		/// @brief Ends the main loop.
		void End() noexcept;

		/// @brief Begins a next frame.
		void BeginFrame();
		/// @brief Ends a current frame.
		void EndFrame();
		/// @brief Ticks a current frame.
		void Tick();

		/// @brief Tries to find an interface.
		/// @tparam T Interface type.
		/// @return Interface or nullptr if not found.
		/// @note Must be called on a main thread.
		template<typename T>
		T* FindInterface() const noexcept;
		/// @brief Adds the interface.
		/// @param type Interface type.
		/// @param interface Interface. Mustn't be nullptr.
		/// @note Must be called on a main thread.
		void AddInterface(std::type_index type, void* interface);
		/// @brief Adds the interface.
		/// @tparam T Interface type.
		/// @param interface Interface.
		/// @note Must be called on a main thread.
		template<typename T>
		void AddInterface(T& interface);
		/// @brief Removes the interface.
		/// @param type Interface type. Must be previously added.
		/// @param interface Interface.
		void RemoveInterface(std::type_index type, const void* interface);
		/// @brief Removes the interface.
		/// @tparam T Interface type. Must be previously added.
		/// @param interface Interface.
		template<typename T>
		void RemoveInterface(T& interface);

		/// @brief Adds the tickable.
		/// @param tickable Tickable.
		/// @param tickableOrder Tickable order.
		void AddTickable(ITickable& tickable, const TickableOrder& tickableOrder);
		/// @brief Removes the tickable.
		/// @param tickable Tickable. Must be previously added.
		/// @param tickableOrder Tickable order.
		void RemoveTickable(ITickable& tickable, const TickableOrder& tickableOrder);

		/// @brief Gets the log service.
		/// @return Log service.
		[[nodiscard("Pure function")]]
		const Log::ILogService* LogService() const noexcept;
		/// @brief Logs basic application info.
		void LogBasicInfo() const noexcept;

		App& operator =(const App&) = delete;
		App& operator =(App&) = delete;

	private:
		using ModuleGetter = std::shared_ptr<IModule>(*)(); ///< Module getter function.
		PONY_MODULE_BEGIN(PONY_MODULE_EARLY_SECTION, firstEarlyModule)
		PONY_MODULE_END(PONY_MODULE_EARLY_SECTION, lastEarlyModule)
		PONY_MODULE_BEGIN(PONY_MODULE_NORMAL_SECTION, firstNormalModule)
		PONY_MODULE_END(PONY_MODULE_NORMAL_SECTION, lastNormalModule)
		PONY_MODULE_BEGIN(PONY_MODULE_LATE_SECTION, firstLateModule)
		PONY_MODULE_END(PONY_MODULE_LATE_SECTION, lastLateModule)

		/// @brief Temp buffer cache.
		struct TempBufferCache final
		{
			std::stack<Buffer> bufferCache; ///< Buffer cache.
			std::unordered_map<const std::byte*, Buffer> usedBuffers; ///< Buffers that are in use now.
		};

		/// @brief Module context that is used during start-up.
		class StartUpModuleContext final : public IModuleContext
		{
		public:
			/// @brief Creates a module context.
			/// @param application Application.
			[[nodiscard("Pure constructor")]]
			explicit StartUpModuleContext(App& application) noexcept;
			StartUpModuleContext(const StartUpModuleContext&) = delete;
			StartUpModuleContext(StartUpModuleContext&&) = delete;

			~StartUpModuleContext() noexcept = default;

			[[nodiscard("Pure function")]]
			virtual IApplication& Application() noexcept override;
			[[nodiscard("Pure function")]]
			virtual const IApplication& Application() const noexcept override;

			virtual void AddInterface(std::type_index type, void* interface) override;
			virtual void RemoveInterface(std::type_index type, void* interface) override;

			virtual void AddTickable(ITickable& tickable, const TickableOrder& tickOrder) override;
			virtual void RemoveTickable(ITickable& tickable, const TickableOrder& tickOrder) override;

			StartUpModuleContext& operator =(const StartUpModuleContext&) = delete;
			StartUpModuleContext& operator =(StartUpModuleContext&&) = delete;

		private:
			App* application; ///< Application.
		};

		/// @brief Module context that is used during shut-down.
		class ShutDownModuleContext final : public IModuleContext
		{
		public:
			/// @brief Creates a module context.
			/// @param application Application.
			[[nodiscard("Pure constructor")]]
			explicit ShutDownModuleContext(App& application) noexcept;
			ShutDownModuleContext(const ShutDownModuleContext&) = delete;
			ShutDownModuleContext(ShutDownModuleContext&&) = delete;

			~ShutDownModuleContext() noexcept = default;

			[[nodiscard("Pure function")]]
			virtual IApplication& Application() noexcept override;
			[[nodiscard("Pure function")]]
			virtual const IApplication& Application() const noexcept override;

			virtual void AddInterface(std::type_index type, void* interface) override;
			virtual void RemoveInterface(std::type_index type, void* interface) override;

			virtual void AddTickable(ITickable& tickable, const TickableOrder& tickOrder) override;
			virtual void RemoveTickable(ITickable& tickable, const TickableOrder& tickOrder) override;

			ShutDownModuleContext& operator =(const ShutDownModuleContext&) = delete;
			ShutDownModuleContext& operator =(ShutDownModuleContext&&) = delete;

		private:
			App* application; ///< Application.
		};

		/// @brief Make a single string out of the command line arguments.
		/// @return Command line string. It starts with a space.
		[[nodiscard("Pure function")]]
		std::string MakeCommandLineString() const;

		/// @brief Initializes the modules.
		/// @param firstModule First module.
		/// @param lastModule Last module.
		/// @param modules Module list.
		void InitializeModules(const ModuleGetter* firstModule, const ModuleGetter* lastModule, std::vector<std::shared_ptr<IModule>>& modules);
		/// @brief Finalized the modules.
		/// @param modules Modules list.
		void FinalizeModules(std::vector<std::shared_ptr<IModule>>& modules) noexcept;
		/// @brief Creates modules.
		/// @param firstModule First module getter.
		/// @param lastModule Last module getter.
		/// @param modules Module list to add to.
		void CreateModules(const ModuleGetter* firstModule, const ModuleGetter* lastModule, std::vector<std::shared_ptr<IModule>>& modules) const;
		/// @brief Destroys the modules.
		/// @param modules Modules to destroy.
		void DestroyModules(std::vector<std::shared_ptr<IModule>>& modules) const noexcept;
		/// @brief Starts up the modules.
		/// @param modules Modules to start-up.
		/// @param count How many modules are started-up.
		void StartUpModules(std::span<const std::shared_ptr<IModule>> modules, std::size_t& count);
		/// @brief Shuts down the modules.
		/// @param modules Modules to shut down.
		/// @param count How many modules to shut down.
		void ShutDownModules(std::span<const std::shared_ptr<IModule>> modules, std::size_t count) noexcept;

		/// @brief Updates the list of begin tickables.
		void UpdateBeginTickables();
		/// @brief Updates the list of tick tickables.
		void UpdateTickTickables();
		/// @brief Updates the tickables.
		/// @param targetTickables Target tickable list.
		/// @param tickableOrderGetter Tickable order getter.
		void UpdateTickables(std::vector<ITickable*>& targetTickables, const std::function<std::optional<std::int32_t>(const TickableOrder&)>& tickableOrderGetter);
		/// @brief Logs the tickable list.
		/// @param tickables Tickable list to log.
		void LogTickableList(std::span<const ITickable* const> tickables) const noexcept;

		/// @brief Begins the tickables.
		/// @param count How many tickables were begun.
		void Begin(std::size_t& count) const;
		/// @brief Ends the tickables.
		/// @param count How many tickables to end.
		void End(std::size_t count) noexcept;

		/// @brief Syncs the begin frame time.
		/// @param target Begin frame target time point.
		/// @return Next frame start time.
		[[nodiscard("Must be used")]]
		std::chrono::time_point<std::chrono::steady_clock> SyncBeginFrameTime(std::chrono::time_point<std::chrono::steady_clock> target) const noexcept;

		/// @brief Gets a buffer data.
		/// @return Buffer data.
		[[nodiscard("Pure function")]]
		std::vector<std::byte, Container::AlignedAllocator<std::byte>> GetBufferData() noexcept;
		/// @brief Returns the buffer.
		/// @param buffer Buffer to return.
		void ReturnBuffer(Buffer& buffer) noexcept;

		std::thread::id mainThreadId; ///< Main thread ID. It's a thread on which this class was created.
		std::vector<std::string_view> commandLine; ///< Command line.

		std::filesystem::path executableFile; ///< Path to the executable.
		std::filesystem::path executableDirectory; ///< Executable directory.
		std::filesystem::path rootDirectory; ///< Root directory.
		std::filesystem::path localDataDirectory; ///< Local data directory.
		std::filesystem::path userDataDirectory; ///< User data directory.
		std::filesystem::path tempDataDirectory; ///< Temporal data directory.

		IProcess* process; ///< Process.

		std::optional<int> exitCode; ///< Exit code.
		std::uint64_t frameCount; ///< Frame count.
		std::chrono::time_point<std::chrono::steady_clock> startTimePoint; ///< Start time point.
		std::chrono::time_point<std::chrono::steady_clock> prevFrameTimePoint; ///< Previous frame time point.
		std::chrono::time_point<std::chrono::steady_clock> thisFrameTimePoint; ///< This frame time point.
		std::chrono::nanoseconds targetFrameTime; ///< Target frame time. It's the minimum time that must pass between frame begins.
		std::chrono::nanoseconds nextFrameBusySpinLength; ///< Amount of time that the main thread spins before it's started. The other portion of time it sleeps.
		std::shared_ptr<ISleeper> frameSleeper; ///< Frame sleeper.

		std::vector<std::shared_ptr<IModule>> earlyModules; ///< Early modules.
		std::vector<std::shared_ptr<IModule>> normalModules; ///< Normal modules.
		std::vector<std::shared_ptr<IModule>> lateModules; ///< Late modules.

		Log::ILogService* logService; ///< Log service.

		std::unordered_map<std::type_index, void*> interfaces; ///< Interfaces.
		std::vector<std::pair<ITickable*, TickableOrder>> tickables; ///< Tickables.
		std::vector<ITickable*> beginTickables; ///< Tickables with Begin() and End() functions.
		std::vector<ITickable*> tickTickables; ///< Tickables with Tick() function.

		std::stack<std::vector<std::byte, Container::AlignedAllocator<std::byte>>> bufferDataPool; ///< Buffer data pool.
		std::mutex bufferDataMutex; ///< Buffer data mutex.
		std::pmr::synchronized_pool_resource bufferPool; ///< Buffer pool.
		std::pmr::polymorphic_allocator<Buffer> bufferAllocator; ///< Buffer allocator.
		std::pmr::synchronized_pool_resource bufferControlPool; ///< Buffer control block pool.
		std::pmr::polymorphic_allocator<std::byte> bufferControlAllocator; ///< Buffer control block allocator.
#ifndef NDEBUG
		std::atomic_size_t bufferCount; ///< Count of buffers in use.
#endif

		static_assert(std::atomic_size_t::is_always_lock_free, "std::atomic_size_t is not lock free");
	};
}

namespace PonyEngine::Application
{
	App::App(const std::span<const std::string_view> commandLine, std::filesystem::path executableFile,
		std::filesystem::path localDataDirectory, std::filesystem::path userDataDirectory, std::filesystem::path tempDataDirectory, IProcess& process) :
		mainThreadId(std::this_thread::get_id()),
		commandLine(commandLine.cbegin(), commandLine.cend()),
		executableFile(std::move(executableFile)),
		executableDirectory(this->executableFile.parent_path()),
		rootDirectory((this->executableDirectory / PONY_STRINGIFY_VALUE(PONY_ENGINE_APPLICATION_ROOT_PATH)).lexically_normal()),
		localDataDirectory(std::move(localDataDirectory)),
		userDataDirectory(std::move(userDataDirectory)),
		tempDataDirectory(std::move(tempDataDirectory)),
		process{&process},
		exitCode(std::nullopt),
		frameCount{0ull},
		startTimePoint(NowTimePoint()),
		prevFrameTimePoint(startTimePoint),
		thisFrameTimePoint(startTimePoint),
		targetFrameTime(std::max(Chrono::ToDuration<std::chrono::nanoseconds>(double{PONY_ENGINE_APPLICATION_TARGET_FRAME_PERIOD}), std::chrono::nanoseconds::zero())),
		nextFrameBusySpinLength(std::max(Chrono::ToDuration<std::chrono::nanoseconds>(double{PONY_ENGINE_APPLICATION_NEXT_FRAME_BUSY_SPIN_LENGTH}), std::chrono::nanoseconds::zero())),
		logService{nullptr},
		bufferAllocator(&bufferPool),
		bufferControlAllocator(&bufferControlPool)
	{
	}

	App::~App() noexcept
	{
#ifndef NDEBUG
		assert(bufferCount.load(std::memory_order::relaxed) == 0uz && "Buffer count in use isn't zero.");
#endif
		assert(tickables.empty() && "Some tickables weren't removed.");
		assert(interfaces.empty() && "Some interfaces weren't removed.");
	}

	std::string_view App::EngineName() const noexcept
	{
		return Application::EngineName();
	}

	Utility::Version App::EngineVersion() const noexcept
	{
		return Application::EngineVersion();
	}

	std::string_view App::EngineTitle() const noexcept
	{
		return Application::EngineTitle();
	}

	std::string_view App::CompanyName() const noexcept
	{
		return Application::CompanyName();
	}

	std::string_view App::ProjectName() const noexcept
	{
		return Application::ProjectName();
	}

	Utility::Version App::ProjectVersion() const noexcept
	{
		return Application::ProjectVersion();
	}

	std::string_view App::CompanyTitle() const noexcept
	{
		return Application::CompanyTitle();
	}

	std::string_view App::ProjectTitle() const noexcept
	{
		return Application::ProjectTitle();
	}

	const std::filesystem::path& App::ExecutableFile() const noexcept
	{
		return executableFile;
	}

	const std::filesystem::path& App::ExecutableDirectory() const noexcept
	{
		return executableDirectory;
	}

	const std::filesystem::path& App::RootDirectory() const noexcept
	{
		return rootDirectory;
	}

	const std::filesystem::path& App::LocalDataDirectory() const noexcept
	{
		return localDataDirectory;
	}

	const std::filesystem::path& App::UserDataDirectory() const noexcept
	{
		return userDataDirectory;
	}

	const std::filesystem::path& App::TempDataDirectory() const noexcept
	{
		return tempDataDirectory;
	}

	Application::ProcessID App::ProcessID() const noexcept
	{
		return process->ProcessID();
	}

	std::thread::id App::MainThreadID() const noexcept
	{
		return mainThreadId;
	}

	std::span<const std::string_view> App::CommandLine() const noexcept
	{
		return commandLine;
	}

	MemoryStatus App::GetMemoryStatus() const
	{
		return process->GetMemoryStatus();
	}

	std::optional<int> App::ExitCode() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return exitCode;
	}

	void App::Stop(const int exitCode) noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		if (this->exitCode)
		{
			PONY_LOG(logService, Log::LogType::Debug, "Tried to stop already stopped application. Ignoring.");
		}
		else
		{
			this->exitCode = exitCode;
			Log::LogToLogService(logService, Log::LogType::Info, "Application stopped. Exit code: '{}'.", *this->exitCode);
		}
	}

	std::uint64_t App::FrameCount() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return frameCount;
	}

	std::chrono::time_point<std::chrono::steady_clock> App::StartTimePoint() const noexcept
	{
		return startTimePoint;
	}

	std::chrono::time_point<std::chrono::steady_clock> App::PrevFrameTimePoint() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return prevFrameTimePoint;
	}

	std::chrono::time_point<std::chrono::steady_clock> App::ThisFrameTimePoint() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return thisFrameTimePoint;
	}

	std::chrono::time_point<std::chrono::steady_clock> App::NextFrameTimePoint() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return thisFrameTimePoint + targetFrameTime;
	}

	std::chrono::time_point<std::chrono::steady_clock> App::NowTimePoint() const noexcept
	{
		return std::chrono::steady_clock::now();
	}

	std::chrono::nanoseconds App::PrevFrameTime() const noexcept
	{
		return PrevFrameTimePoint() - startTimePoint;
	}

	std::chrono::nanoseconds App::ThisFrameTime() const noexcept
	{
		return ThisFrameTimePoint() - startTimePoint;
	}

	std::chrono::nanoseconds App::NextFrameTime() const noexcept
	{
		return NextFrameTimePoint() - startTimePoint;
	}

	std::chrono::nanoseconds App::NowTime() const noexcept
	{
		return NowTimePoint() - startTimePoint;
	}

	std::chrono::nanoseconds App::DeltaTime() const noexcept
	{
		return ThisFrameTimePoint() - PrevFrameTimePoint();
	}

	std::chrono::nanoseconds App::TargetFrameTime() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return targetFrameTime;
	}

	void App::TargetFrameTime(const std::chrono::nanoseconds frameTime) noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		targetFrameTime = std::max(frameTime, std::chrono::nanoseconds::zero());
		PONY_LOG(logService, Log::LogType::Info, "Target frame time changed to: '{}'.", targetFrameTime);
	}

	std::chrono::nanoseconds App::NextFrameBusySpinLength() const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		return nextFrameBusySpinLength;
	}

	void App::NextFrameBusySpinLength(const std::chrono::nanoseconds spinLength) noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");
		nextFrameBusySpinLength = std::max(spinLength, std::chrono::nanoseconds::zero());
		PONY_LOG(logService, Log::LogType::Info, "Next frame busy spin length changed to: '{}'.", nextFrameBusySpinLength);
	}

	void* App::FindInterface(const std::type_index type) const noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		if (const auto position = interfaces.find(type); position != interfaces.cend()) [[likely]]
		{
			return position->second;
		}

		return nullptr;
	}

	std::shared_ptr<IBuffer> App::CreateBuffer(const std::size_t size, const std::size_t alignment)
	{
		if (!std::has_single_bit(alignment)) [[unlikely]]
		{
			throw std::invalid_argument("Invalid alignment");
		}
		const std::size_t actualAlignment = std::max(alignment, alignof(std::max_align_t));
		const std::size_t actualSize = std::max(size, std::size_t{PONY_ENGINE_APPLICATION_MIN_BUFFER_SIZE});

		std::vector<std::byte, Container::AlignedAllocator<std::byte>> bufferData = GetBufferData(); // It's ok to lose bufferData in case of an exception.
		if (bufferData.get_allocator().Alignment() < actualAlignment)
		{
			bufferData = std::vector<std::byte, Container::AlignedAllocator<std::byte>>(Container::AlignedAllocator<std::byte>(actualAlignment));
		}
		if (bufferData.size() < actualSize)
		{
			bufferData.resize(actualSize);
		}

		Buffer* const buffer = bufferAllocator.new_object<Buffer>(std::move(bufferData));
#ifndef NDEBUG
		bufferCount.fetch_add(1uz, std::memory_order::relaxed);
#endif

		return std::shared_ptr<Buffer>(buffer, [this](Buffer* const bufferToDelete) noexcept
		{
			ReturnBuffer(*bufferToDelete);
			bufferAllocator.delete_object(bufferToDelete);
#ifndef NDEBUG
			bufferCount.fetch_sub(1uz, std::memory_order::relaxed);
#endif
		}, bufferControlAllocator);
	}

	std::size_t App::ThreadRoleCount() const noexcept
	{
		return process->ThreadRoleCount();
	}

	std::string_view App::ThreadRole(const std::size_t index) const noexcept
	{
		return process->ThreadRole(index);
	}

	std::optional<std::size_t> App::FindThreadRole(const std::string_view role) const noexcept
	{
		return process->FindThreadRole(role);
	}

	std::thread App::CreateThread(std::move_only_function<void()> func, ThreadParams params)
	{
		if (!func) [[unlikely]]
		{
			throw std::invalid_argument("Func is nullptr");
		}

		return process->CreateThread(std::move(func), std::move(params));
	}

	std::shared_ptr<ISleeper> App::CreateSleeper()
	{
		return process->CreateSleeper();
	}

	void App::InitializeEarly()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Initializing early modules...");
		InitializeModules(&firstEarlyModule, &lastEarlyModule, earlyModules);
		PONY_LOG(logService, Log::LogType::Info, "Initializing early modules done.");

		logService = FindInterface<Log::ILogService>();
	}

	void App::FinalizeEarly() noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		logService = nullptr;

		PONY_LOG(logService, Log::LogType::Info, "Finalizing early modules...");
		FinalizeModules(earlyModules);
		PONY_LOG(logService, Log::LogType::Info, "Finalizing early modules done.");
	}

	void App::InitializeNormal()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Initializing normal modules...");
		InitializeModules(&firstNormalModule, &lastNormalModule, normalModules);
		PONY_LOG(logService, Log::LogType::Info, "Initializing normal modules done.");
	}

	void App::FinalizeNormal() noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Finalizing normal modules...");
		FinalizeModules(normalModules);
		PONY_LOG(logService, Log::LogType::Info, "Finalizing normal modules done.");
	}

	void App::InitializeLate()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Initializing late modules...");
		InitializeModules(&firstLateModule, &lastLateModule, lateModules);
		PONY_LOG(logService, Log::LogType::Info, "Initializing late modules done.");
	}

	void App::FinalizeLate() noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Finalizing late modules...");
		FinalizeModules(lateModules);
		PONY_LOG(logService, Log::LogType::Info, "Finalizing late modules done.");
	}

	void App::Begin()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Beginning application...");

		try
		{
			tickables.shrink_to_fit();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shrinking tickables.");
		}
		try
		{
			UpdateBeginTickables();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On preparing begin tickables.");
			throw;
		}
		try
		{
			UpdateTickTickables();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On preparing tick tickables.");
			throw;
		}

		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		std::size_t count = 0uz;
		const auto beginScopeGuard = Utility::ScopeGuard([&]() noexcept { End(count); }, scopeGuardFlag);
		Begin(count);

		frameSleeper = process->CreateSleeper();

		scopeGuardFlag.Release();

		PONY_LOG(logService, Log::LogType::Info, "Beginning application done.");
	}

	void App::End() noexcept
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Info, "Ending application...");

		frameSleeper.reset();
		End(beginTickables.size());

		PONY_LOG(logService, Log::LogType::Info, "Ending application done.");
	}

	void App::BeginFrame()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");
		assert(!exitCode && "The exit code is set.");

		PONY_LOG(logService, Log::LogType::Verbose, "Beginning frame... Frame: '{}'", frameCount + 1ull);

		const std::chrono::time_point<std::chrono::steady_clock> target = NextFrameTimePoint();
		const std::chrono::time_point<std::chrono::steady_clock> now = SyncBeginFrameTime(target);
		++frameCount;
		prevFrameTimePoint = thisFrameTimePoint;
		thisFrameTimePoint = now;

		PONY_LOG(logService, Log::LogType::Verbose, "Beginning frame done. Frame: '{}'; Time point: '{}'; Target time point: '{}'; Diff: '{}'.", 
			frameCount, thisFrameTimePoint - startTimePoint, target - startTimePoint, thisFrameTimePoint - target);
	}

	void App::EndFrame()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Verbose, "Ending frame... Frame: '{}'", frameCount);

		const std::chrono::time_point<std::chrono::steady_clock> now = NowTimePoint();
		PONY_LOG(logService, Log::LogType::Verbose, "Ending frame done. Frame: '{}'; Time point: '{}'; Frame duration: '{}'.",
			frameCount, now - startTimePoint, now - thisFrameTimePoint);
	}

	void App::Tick()
	{
		assert(std::this_thread::get_id() == mainThreadId && "Wrong thread.");

		PONY_LOG(logService, Log::LogType::Verbose, "Ticking tickables...");
		for (ITickable* const tickable : tickTickables)
		{
			PONY_LOG(logService, Log::LogType::Verbose, "Ticking '{}'...", typeid(*tickable).name());
			try
			{
				tickable->Tick();
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On ticking '{}'.", typeid(*tickable).name());
				throw;
			}
			PONY_LOG(logService, Log::LogType::Verbose, "Ticking '{}' done.", typeid(*tickable).name());
		}
		PONY_LOG(logService, Log::LogType::Verbose, "Ticking tickables done.");
	}

	template<typename T>
	T* App::FindInterface() const noexcept
	{
		return static_cast<T*>(FindInterface(typeid(T)));
	}

	void App::AddInterface(const std::type_index type, void* const interface)
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		PONY_LOG(logService, Log::LogType::Info, "Adding interface. Type: '{}'; Address: '0x{:X}'.", type.name(), reinterpret_cast<std::uintptr_t>(interface));
		const auto [iterator, added] = interfaces.try_emplace(type, interface);
		assert(added && "Interface is already added");
	}

	template<typename T>
	void App::AddInterface(T& interface)
	{
		AddInterface(typeid(T), &interface);
	}

	void App::RemoveInterface(const std::type_index type, const void* const interface)
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		PONY_LOG(logService, Log::LogType::Info, "Removing interface. Type: '{}'; Address: '0x{:X}'.", type.name(), reinterpret_cast<std::uintptr_t>(interface));
		const auto position = interfaces.find(type);
		assert(position != interfaces.cend() && position->second == interface && "Interface wasn't added");
		interfaces.erase(position);
	}

	template<typename T>
	void App::RemoveInterface(T& interface)
	{
		RemoveInterface(typeid(T), &interface);
	}

	void App::AddTickable(ITickable& tickable, const TickableOrder& tickableOrder)
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		PONY_LOG(logService, Log::LogType::Info, "Adding tickable. Tickable: '{}'; Begin order: '{}'; Tick order: '{}'.", typeid(tickable).name(), 
			tickableOrder.beginOrder, tickableOrder.tickOrder);
		tickables.emplace_back(&tickable, tickableOrder);
	}

	void App::RemoveTickable(ITickable& tickable, const TickableOrder& tickableOrder)
	{
		assert(std::this_thread::get_id() == mainThreadId && "Must be called on main thread");

		PONY_LOG(logService, Log::LogType::Info, "Removing tickable. Tickable: '{}'; Begin order: '{}'; Tick order: '{}'.", typeid(tickable).name(),
			tickableOrder.beginOrder, tickableOrder.tickOrder);
		const auto position = std::ranges::find(tickables, std::pair(&tickable, tickableOrder));
		assert(position != tickables.cend() && "Tickable wasn't added");
		tickables.erase(position);
	}

	const Log::ILogService* App::LogService() const noexcept
	{
		return logService;
	}

	void App::LogBasicInfo() const noexcept
	{
		try
		{
			Log::LogToLogService(logService, Log::LogType::Info, "{} v{}", EngineTitle(), EngineVersion());
			Log::LogToLogService(logService, Log::LogType::Info, "{} v{}", ProjectTitle(), ProjectVersion());

			Log::LogToLogService(logService, Log::LogType::Info, "Hardware concurrency: '{}'.", std::thread::hardware_concurrency());
			const MemoryStatus memoryStatus = GetMemoryStatus();
			Log::LogToLogService(logService, Log::LogType::Info, "Physical memory: '{}' B ('{}' GiB).",
				memoryStatus.physicalMemory.total, memoryStatus.physicalMemory.total / 1073741824ull);

			Log::LogToLogService(logService, Log::LogType::Info, "Process ID: '{}'.", ProcessID());
			Log::LogToLogService(logService, Log::LogType::Info, "Main thread ID: '{}'.", mainThreadId);
			Log::LogToLogService(logService, Log::LogType::Info, "Command line:{}", MakeCommandLineString());

			Log::LogToLogService(logService, Log::LogType::Info, "Executable path: '{}'; Executable directory: '{}'; Root directory: '{}'.",
				executableFile.string(), executableDirectory.string(), rootDirectory.string());
			Log::LogToLogService(logService, Log::LogType::Info, "Local data directory: '{}'; User data directory: '{}'; Temp data directory: '{}'.",
				localDataDirectory.string(), userDataDirectory.string(), tempDataDirectory.string());
			Log::LogToLogService(logService, Log::LogType::Info, "Working directory: '{}'.", std::filesystem::current_path().string());

			Log::LogToLogService(logService, Log::LogType::Info, "Thread roles:");
			for (std::size_t i = 0uz; i < process->ThreadRoleCount(); ++i)
			{
				Log::LogToLogService(logService, Log::LogType::Info, "Role: '{}'; {}.", process->ThreadRole(i), process->ThreadRoleDescription(i));
			}

			Log::LogToLogService(logService, Log::LogType::Info, "Engine start time point: '{}'.", startTimePoint.time_since_epoch());
		}
		catch (...)
		{
			Log::LogToLogService(logService, Log::LogType::Error, std::current_exception(), "On logging basic info.");
			// Strange but it's ok to ignore.
		}
	}

	App::StartUpModuleContext::StartUpModuleContext(App& application) noexcept :
		application{&application}
	{
	}

	IApplication& App::StartUpModuleContext::Application() noexcept
	{
		return *application;
	}

	const IApplication& App::StartUpModuleContext::Application() const noexcept
	{
		return *application;
	}

	void App::StartUpModuleContext::AddInterface(const std::type_index type, void* const interface)
	{
		application->AddInterface(type, interface);
	}

	void App::StartUpModuleContext::RemoveInterface(const std::type_index type, void* const interface)
	{
		application->RemoveInterface(type, interface);
	}

	void App::StartUpModuleContext::AddTickable(ITickable& tickable, const TickableOrder& tickOrder)
	{
		application->AddTickable(tickable, tickOrder);
	}

	void App::StartUpModuleContext::RemoveTickable(ITickable& tickable, const TickableOrder& tickOrder)
	{
		application->RemoveTickable(tickable, tickOrder);
	}

	App::ShutDownModuleContext::ShutDownModuleContext(App& application) noexcept :
		application{&application}
	{
	}

	IApplication& App::ShutDownModuleContext::Application() noexcept
	{
		return *application;
	}

	const IApplication& App::ShutDownModuleContext::Application() const noexcept
	{
		return *application;
	}

	void App::ShutDownModuleContext::AddInterface(const std::type_index type, void* const interface)
	{
		assert(false && "Can't add interface during shut-down");
	}

	void App::ShutDownModuleContext::RemoveInterface(const std::type_index type, void* const interface)
	{
		application->RemoveInterface(type, interface);
	}

	void App::ShutDownModuleContext::AddTickable(ITickable& tickable, const TickableOrder& tickOrder)
	{
		assert(false && "Can't add tickable during shut-down");
	}

	void App::ShutDownModuleContext::RemoveTickable(ITickable& tickable, const TickableOrder& tickOrder)
	{
		application->RemoveTickable(tickable, tickOrder);
	}

	std::string App::MakeCommandLineString() const
	{
		std::string commandLineString;
		for (const std::string_view command : commandLine)
		{
			const bool hasSpaces = command.find(' ') != std::string_view::npos;

			commandLineString += ' ';
			if (hasSpaces)
			{
				commandLineString += '"';
			}
			commandLineString += command;
			if (hasSpaces)
			{
				commandLineString += '"';
			}
		}

		return commandLineString;
	}

	void App::InitializeModules(const ModuleGetter* const firstModule, const ModuleGetter* const lastModule, std::vector<std::shared_ptr<IModule>>& modules)
	{
		auto scopeGuardFlag = Utility::ScopeGuardFlag();

		PONY_LOG(logService, Log::LogType::Info, "Creating modules...");
		const auto createModulesScopeGuard = Utility::ScopeGuard([&]() noexcept { DestroyModules(modules); }, scopeGuardFlag);
		CreateModules(firstModule, lastModule, modules);
		PONY_LOG(logService, Log::LogType::Info, "Creating modules done.");
		PONY_LOG(logService, Log::LogType::Info, "Starting up modules...");
		std::size_t count = 0uz;
		const auto startUpModulesScopeGuard = Utility::ScopeGuard([&]() noexcept { ShutDownModules(modules, count); }, scopeGuardFlag);
		StartUpModules(modules, count);
		PONY_LOG(logService, Log::LogType::Info, "Starting up modules done.");

		scopeGuardFlag.Release();
	}

	void App::FinalizeModules(std::vector<std::shared_ptr<IModule>>& modules) noexcept
	{
		PONY_LOG(logService, Log::LogType::Info, "Shutting down modules...");
		ShutDownModules(modules, modules.size());
		PONY_LOG(logService, Log::LogType::Info, "Shutting down modules done.");
		PONY_LOG(logService, Log::LogType::Info, "Destroying modules...");
		DestroyModules(modules);
		PONY_LOG(logService, Log::LogType::Info, "Destroying modules done.");
	}

	void App::CreateModules(const ModuleGetter* const firstModule, const ModuleGetter* const lastModule, std::vector<std::shared_ptr<IModule>>& modules) const
	{
		for (const ModuleGetter* current = firstModule + 1; current < lastModule; ++current)
		{
			if (const ModuleGetter getter = *current)
			{
				std::shared_ptr<IModule> appModule;
				try
				{
					appModule = (*getter)();
				}
				catch (...)
				{
					PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On creating a module.");
					throw;
				}
				assert(appModule && "Module is nullptr");
				PONY_LOG(logService, Log::LogType::Info, "Module created: '{}'.", typeid(*appModule).name());
				try
				{
					modules.push_back(std::move(appModule));
				}
				catch (...)
				{
					PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On adding module to list. Module: '{}'.", typeid(*appModule).name());
					throw;
				}
			}
		}

		try
		{
			modules.shrink_to_fit();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shrinking module list.");
		}
	}

	void App::DestroyModules(std::vector<std::shared_ptr<IModule>>& modules) const noexcept
	{
		for (std::size_t i = modules.size(); i-- > 0uz; )
		{
			std::shared_ptr<IModule>& appModule = modules[i];
			PONY_LOG(logService, Log::LogType::Info, "Destroying module: '{}'.", typeid(*appModule).name());
			appModule.reset();
		}

		modules.clear();
		try
		{
			modules.shrink_to_fit();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shrinking module list.");
		}
	}

	void App::StartUpModules(const std::span<const std::shared_ptr<IModule>> modules, std::size_t& count)
	{
		for (auto context = StartUpModuleContext(*this); const std::shared_ptr<IModule>& appModule : modules)
		{
			PONY_LOG(logService, Log::LogType::Info, "Starting up '{}' module...", typeid(*appModule).name());
			try
			{
				appModule->StartUp(context);
				++count;
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On starting up '{}' module.", typeid(*appModule).name());
				throw;
			}
			PONY_LOG(logService, Log::LogType::Info, "Starting up '{}' module done.", typeid(*appModule).name());
		}
	}

	void App::ShutDownModules(const std::span<const std::shared_ptr<IModule>> modules, const std::size_t count) noexcept
	{
		auto context = ShutDownModuleContext(*this);
		for (std::size_t i = count; i-- > 0uz; )
		{
			const std::shared_ptr<IModule>& appModule = modules[i];
			PONY_LOG(logService, Log::LogType::Info, "Shutting down '{}' module...", typeid(*appModule).name());
			try
			{
				appModule->ShutDown(context);
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shutting down '{}' module.", typeid(*appModule).name());
			}
			PONY_LOG(logService, Log::LogType::Info, "Shutting down '{}' module done.", typeid(*appModule).name());
		}
	}

	void App::UpdateBeginTickables()
	{
		PONY_LOG(logService, Log::LogType::Info, "Updating begin order...");
		UpdateTickables(beginTickables, [](const TickableOrder& order) { return order.beginOrder; });
		PONY_LOG(logService, Log::LogType::Info, "Updating begin order done. Order:");
		LogTickableList(beginTickables);
	}

	void App::UpdateTickTickables()
	{
		PONY_LOG(logService, Log::LogType::Info, "Updating tick order...");
		UpdateTickables(tickTickables, [](const TickableOrder& order) { return order.tickOrder; });
		PONY_LOG(logService, Log::LogType::Info, "Updating tick order done. Order:");
		LogTickableList(tickTickables);
	}

	void App::UpdateTickables(std::vector<ITickable*>& targetTickables, const std::function<std::optional<std::int32_t>(const TickableOrder&)>& tickableOrderGetter)
	{
		auto indices = std::vector<std::size_t>();
		indices.reserve(tickables.size());
		for (std::size_t i = 0uz; i < tickables.size(); ++i)
		{
			if (tickableOrderGetter(tickables[i].second))
			{
				indices.push_back(i);
			}
		}

		std::ranges::sort(indices, [&](const std::size_t lhs, const std::size_t rhs)
		{
			return *tickableOrderGetter(tickables[lhs].second) < *tickableOrderGetter(tickables[rhs].second);
		});

		for (std::size_t i = 1uz; i < indices.size(); ++i)
		{
			const auto [tickableLhs, orderLhs] = tickables[indices[i]];
			const auto [tickableRhs, orderRhs] = tickables[indices[i - 1uz]];
			const std::int32_t orderNumberLhs = *tickableOrderGetter(orderLhs);
			const std::int32_t orderNumberRhs = *tickableOrderGetter(orderRhs);

			PONY_LOG_IF(orderNumberLhs == orderNumberRhs, logService, Log::LogType::Warning,
				"Tickables '{}' and '{}' have the same order: '{}'.", typeid(*tickableLhs).name(), typeid(*tickableRhs).name(), orderNumberLhs);
		}

		targetTickables.clear();
		targetTickables.reserve(indices.size());
		for (const std::size_t i : indices)
		{
			targetTickables.push_back(tickables[i].first);
		}
	}

	void App::LogTickableList(const std::span<const ITickable* const> tickables) const noexcept
	{
		for (const ITickable* const tickable : tickables)
		{
			PONY_LOG(logService, Log::LogType::Info, typeid(*tickable).name());
		}
	}

	void App::Begin(std::size_t& count) const
	{
		PONY_LOG(logService, Log::LogType::Info, "Beginning tickables...")

		for (ITickable* const tickable : beginTickables)
		{
			try
			{
				PONY_LOG(logService, Log::LogType::Info, "Beginning '{}'...", typeid(*tickable).name());
				tickable->Begin();
				PONY_LOG(logService, Log::LogType::Info, "Beginning '{}' done.", typeid(*tickable).name());
				++count;
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On beginning tickable '{}'.", typeid(*tickable).name());
				throw;
			}
		}

		PONY_LOG(logService, Log::LogType::Info, "Beginning tickables done.")
	}

	void App::End(const std::size_t count) noexcept
	{
		PONY_LOG(logService, Log::LogType::Info, "Ending tickables...")

		for (std::size_t i = count; i-- > 0uz; )
		{
			ITickable* const tickable = beginTickables[i];

			try
			{
				tickable->End();
			}
			catch (...)
			{
				PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On ending tickable '{}'.", typeid(*tickable).name());
			}
		}

		PONY_LOG(logService, Log::LogType::Info, "Ending tickables done.")

		beginTickables.clear();
		tickTickables.clear();

		try
		{
			beginTickables.shrink_to_fit();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shrinking begin tickables.");
		}
		try
		{
			tickTickables.shrink_to_fit();
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On shrinking tick tickables.");
		}
	}

	std::chrono::time_point<std::chrono::steady_clock> App::SyncBeginFrameTime(const std::chrono::time_point<std::chrono::steady_clock> target) const noexcept
	{
		const std::chrono::time_point<std::chrono::steady_clock> now = NowTimePoint();
		if (now >= target)
		{
			return now;
		}

		try
		{
			frameSleeper->SleepFor(target - now - nextFrameBusySpinLength);
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "On sleeping on beginning next frame.");
		}
		
		return Thread::SpinUntil(target);
	}

	std::vector<std::byte, Container::AlignedAllocator<std::byte>> App::GetBufferData() noexcept
	{
		const auto lock = std::lock_guard(bufferDataMutex);

		if (bufferDataPool.empty())
		{
			return std::vector<std::byte, Container::AlignedAllocator<std::byte>>(Container::AlignedAllocator<std::byte>(alignof(std::max_align_t)));
		}

		auto buffer = std::move(bufferDataPool.top());
		bufferDataPool.pop();

		return buffer;
	}

	void App::ReturnBuffer(Buffer& buffer) noexcept
	{
		try
		{
			const auto lock = std::lock_guard(bufferDataMutex);
			bufferDataPool.push(std::move(buffer.Data()));
		}
		catch (...)
		{
			PONY_LOG(logService, Log::LogType::Error, std::current_exception(), "Failed to return buffer data to buffer data pool.");
			// It's ok to lose the buffer data.
		}
	}
}
