message(STATUS "Configuring PonyEngine.RenderDevice.DXGI feature module")

add_library(PonyEngine.RenderDevice.DXGI STATIC)

target_sources(PonyEngine.RenderDevice.DXGI PUBLIC FILE_SET CXX_MODULES FILES
	"Source/DXGI.cppm"
 "Source/DXGI-Factory.cppm")

set_target_properties(PonyEngine.RenderDevice.DXGI PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice.DXGI PUBLIC
	PonyEngine.Application
	PonyEngine.Core
	PonyEngine.Log
	dxgi.lib
	dxguid.lib
)
