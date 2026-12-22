message(STATUS "Configuring PonyEngine.RenderDevice.Ext feature module")

add_library(PonyEngine.RenderDevice.Ext STATIC)

target_sources(PonyEngine.RenderDevice.Ext PUBLIC FILE_SET CXX_MODULES FILES
	"Source/RenderDevice.cppm"
	"Source/RenderDevice-IBackendProvider.cppm"
	"Source/RenderDevice-IRenderDeviceHub.cppm"
)

set_target_properties(PonyEngine.RenderDevice.Ext PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice.Ext PUBLIC
	PonyEngine.Core
	PonyEngine.RenderDevice
)
