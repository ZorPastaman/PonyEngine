message(STATUS "Configuring PonyEngine.RenderDevice.D3D feature module")

add_library(PonyEngine.RenderDevice.D3D STATIC)

target_sources(PonyEngine.RenderDevice.D3D PUBLIC FILE_SET CXX_MODULES FILES
	"Source/D3D.cppm"
	"Source/D3D-FeatureLevelHelper.cppm"
	
)

set_target_properties(PonyEngine.RenderDevice.D3D PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice.D3D PUBLIC
	PonyEngine.Core
)
