message(STATUS "Configuring PonyEngine.RenderDevice feature module")

add_library(PonyEngine.RenderDevice STATIC)

target_sources(PonyEngine.RenderDevice PUBLIC FILE_SET CXX_MODULES FILES
	"Source/RenderDevice.cppm"
	"Source/RenderDevice-IBackend.cppm"
	"Source/RenderDevice-IBackendProvider.cppm"
	"Source/RenderDevice-IRenderDeviceService.cppm"
	"Source/RenderDevice-RenderAPI.cppm"
)

set_target_properties(PonyEngine.RenderDevice PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice PUBLIC
	PonyEngine.Core
)
