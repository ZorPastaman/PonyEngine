message(STATUS "Configuring PonyEngine.RenderDevice feature module")

add_library(PonyEngine.RenderDevice STATIC)

target_sources(PonyEngine.RenderDevice PUBLIC FILE_SET CXX_MODULES FILES
	"Source/RenderDevice.cppm"
	"Source/RenderDevice-Aspect.cppm"
	"Source/RenderDevice-BackendInfo.cppm"
	"Source/RenderDevice-BufferCreateOption.cppm"
	"Source/RenderDevice-BufferParams.cppm"
	"Source/RenderDevice-BufferProperties.cppm"
	"Source/RenderDevice-BufferRequirements.cppm"
	"Source/RenderDevice-BufferUsage.cppm"
	"Source/RenderDevice-CustomHeapType.cppm"
	"Source/RenderDevice-DepthStencil.cppm"
	"Source/RenderDevice-DeviceID.cppm"
	"Source/RenderDevice-Format.cppm"
	"Source/RenderDevice-HeapCreateOption.cppm"
	"Source/RenderDevice-HeapParams.cppm"
	"Source/RenderDevice-HeapSupport.cppm"
	"Source/RenderDevice-HeapType.cppm"
	"Source/RenderDevice-HostPageType.cppm"
	"Source/RenderDevice-IAdapter.cppm"
	"Source/RenderDevice-IBackend.cppm"
	"Source/RenderDevice-IBuffer.cppm"
	"Source/RenderDevice-IDevice.cppm"
	"Source/RenderDevice-IDeviceFactory.cppm"
	"Source/RenderDevice-IObject.cppm"
	"Source/RenderDevice-IRenderDeviceService.cppm"
	"Source/RenderDevice-IResource.cppm"
	"Source/RenderDevice-ITexture.cppm"
	"Source/RenderDevice-MemoryArchitecture.cppm"
	"Source/RenderDevice-MemoryPool.cppm"
	"Source/RenderDevice-MemoryStatus.cppm"
	"Source/RenderDevice-RenderAPI.cppm"
	"Source/RenderDevice-RenderAPIInfo.cppm"
	"Source/RenderDevice-ShaderIR.cppm"
	"Source/RenderDevice-ShaderIRInfo.cppm"
	"Source/RenderDevice-TextureCreateOption.cppm"
	"Source/RenderDevice-TextureFeature.cppm"
	"Source/RenderDevice-TextureFormat.cppm"
	"Source/RenderDevice-TextureFormatSupport.cppm"
	"Source/RenderDevice-TextureLayout.cppm"
	"Source/RenderDevice-TextureParams.cppm"
	"Source/RenderDevice-TextureProperties.cppm"
	"Source/RenderDevice-TextureSupport.cppm"
	"Source/RenderDevice-TextureUsage.cppm"
)

set_target_properties(PonyEngine.RenderDevice PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.RenderDevice PUBLIC
	PonyEngine.Core
)
