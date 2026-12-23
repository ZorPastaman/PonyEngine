message(STATUS "Configuring PonyEngine.RenderDevice feature module")

add_library(PonyEngine.RenderDevice STATIC)

target_sources(PonyEngine.RenderDevice PUBLIC FILE_SET CXX_MODULES FILES
	"Source/RenderDevice.cppm"
	"Source/RenderDevice-BackendInfo.cppm"
	"Source/RenderDevice-DeviceID.cppm"
	"Source/RenderDevice-IAdapter.cppm"
	"Source/RenderDevice-IBackend.cppm"
	"Source/RenderDevice-IDevice.cppm"
	"Source/RenderDevice-IDeviceFactory.cppm"
	"Source/RenderDevice-IRenderDeviceService.cppm"
	"Source/RenderDevice-MemoryStatus.cppm"
	"Source/RenderDevice-RenderAPI.cppm"
	"Source/RenderDevice-RenderAPIInfo.cppm"
	"Source/RenderDevice-ShaderIR.cppm"
	"Source/RenderDevice-ShaderIRInfo.cppm"
)

set_target_properties(PonyEngine.RenderDevice PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice PUBLIC
	PonyEngine.Core
)
