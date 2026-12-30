message(STATUS "Configuring PonyEngine.RenderDevice.DXGI feature module")

add_library(PonyEngine.RenderDevice.DXGI STATIC)

target_include_directories(PonyEngine.RenderDevice.DXGI PRIVATE
	"Include/Private"
)

target_sources(PonyEngine.RenderDevice.DXGI PUBLIC FILE_SET CXX_MODULES FILES
	"Source/DXGI.cppm"
	"Source/DXGI-Adapter.cppm"
	"Source/DXGI-AdapterDesc.cppm"
	"Source/DXGI-AdapterFlag.cppm"
	"Source/DXGI-Factory.cppm"
	"Source/DXGI-Format.cppm"
	"Source/DXGI-FormatMap.cppm"
	"Source/DXGI-MemoryInfo.cppm"
)

set_target_properties(PonyEngine.RenderDevice.DXGI PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice.DXGI PUBLIC
	PonyEngine.Core
	PonyEngine.RenderDevice
	PonyEngine.RenderDevice.Ext
	dxgi.lib
	dxguid.lib
)
