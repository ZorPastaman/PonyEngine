message(STATUS "Configuring PonyEngine.Display.Impl.WinAPI modification module")

set(PONY_ENGINE_DISPLAY_ORDER "p" CACHE STRING "PonyEngine.Display.Impl module initialization order. Its first character must be in range [b-y].")
set(PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_ICON "\"MAIN_ICON\"" CACHE STRING "PonyEngine.Display.Impl default window icon.")
set(PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_SMALL_ICON "\"MAIN_ICON\"" CACHE STRING "PonyEngine.Display.Impl default window small icon.")

include("CMake/Icon.cmake")

target_include_directories(PonyEngine.Display.Impl PUBLIC
	"Include/Public"
)

target_sources(PonyEngine.Display.Impl PUBLIC
	"Source/Launch.cpp"
)
target_sources(PonyEngine.Display.Impl PRIVATE
	"Source/Launch.Impl.cpp"
)
target_sources(PonyEngine.Display.Impl PRIVATE FILE_SET CXX_MODULES FILES BASE_DIRS "${CMAKE_CURRENT_LIST_DIR}" FILES
	"Source/Display.cppm"
	"Source/Display-DisplayContainer.cppm"
	"Source/Display-DisplayID.cppm"
	"Source/Display-DisplayService.cppm"
	"Source/Display-DisplayServiceModule.cppm"
	"Source/Display-DisplayState.cppm"
	"Source/Display-WindowContainer.cppm"
	"Source/Display-WindowIcon.cppm"
	"Source/Display-WindowIconContainer.cppm"
	"Source/Display-WindowState.cppm"
)
pony_add_winapi_manifest("Manifests/DPIAwareness.manifest")

pony_validate_module_order(PONY_ENGINE_DISPLAY_ORDER)
target_compile_definitions(PonyEngine.Display.Impl PUBLIC
	PONY_ENGINE_DISPLAY_ORDER=${PONY_ENGINE_DISPLAY_ORDER}
	PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_ICON=${PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_ICON}
	PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_SMALL_ICON=${PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_SMALL_ICON}
)

target_link_libraries(PonyEngine.Display.Impl PUBLIC
	PonyEngine.Application
)
target_link_libraries(PonyEngine.Display.Impl PRIVATE
	PonyEngine.Log
)
