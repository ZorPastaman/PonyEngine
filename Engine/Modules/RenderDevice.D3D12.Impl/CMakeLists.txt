message(STATUS "Configuring PonyEngine.RenderDevice.D3D12.Impl feature module")

set(PONY_ENGINE_RENDER_DEVICE_D3D12_ORDER "p" CACHE STRING "PonyEngine.RenderDevice.D3D12.Impl module initialization order. Its first character must be in range [b-y].")

add_library(PonyEngine.RenderDevice.D3D12.Impl STATIC)

target_include_directories(PonyEngine.RenderDevice.D3D12.Impl PUBLIC
	"Include/Public"
)

target_sources(PonyEngine.RenderDevice.D3D12.Impl PUBLIC
	"Source/Launch.cpp"
)
target_sources(PonyEngine.RenderDevice.D3D12.Impl PRIVATE
	"Source/Launch.Impl.cpp"
)
target_sources(PonyEngine.RenderDevice.D3D12.Impl PRIVATE FILE_SET CXX_MODULES FILES 
	"Source/D3D12.cppm"
	"Source/D3D12-Adapter.cppm"
	"Source/D3D12-Backend.cppm"
	"Source/D3D12-BackendProvider.cppm"
	"Source/D3D12-BackendProviderModule.cppm"
	"Source/D3D12-Buffer.cppm"
	"Source/D3D12-Debug.cppm"
	"Source/D3D12-Device.cppm"
	"Source/D3D12-DeviceFactory.cppm"
	"Source/D3D12-FormatHelper.cppm"
	"Source/D3D12-HeapHelper.cppm"
	"Source/D3D12-ObjectHelper.cppm"
	"Source/D3D12-ResourceHelper.cppm"
	"Source/D3D12-ShaderModelHelper.cppm"
	"Source/D3D12-Texture.cppm"
)

pony_validate_module_order(PONY_ENGINE_RENDER_DEVICE_D3D12_ORDER)
target_compile_definitions(PonyEngine.RenderDevice.D3D12.Impl PUBLIC
	PONY_ENGINE_RENDER_DEVICE_D3D12_ORDER=${PONY_ENGINE_RENDER_DEVICE_D3D12_ORDER}
)

set_target_properties(PonyEngine.RenderDevice.D3D12.Impl PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice.D3D12.Impl PUBLIC
	PonyEngine.Application
)
target_link_libraries(PonyEngine.RenderDevice.D3D12.Impl PRIVATE
	PonyEngine.Core
	PonyEngine.Log
	PonyEngine.RenderDevice
	PonyEngine.RenderDevice.Ext
	PonyEngine.RenderDevice.DXGI
	PonyEngine.RenderDevice.D3D
	d3d12.lib
)
