message(STATUS "Configuring PonyEngine.Display feature module")

add_library(PonyEngine.Display STATIC)

target_sources(PonyEngine.Display PUBLIC FILE_SET CXX_MODULES FILES 
	"Source/Display.cppm"
	"Source/Display-ColorMode.cppm"
	"Source/Display-CursorSupport.cppm"
	"Source/Display-DisplayHandle.cppm"
	"Source/Display-DisplayInfo.cppm"
	"Source/Display-IDisplayObserver.cppm"
	"Source/Display-IDisplayService.cppm"
	"Source/Display-KeyCode.cppm"
	"Source/Display-KeyInput.cppm"
	"Source/Display-KeyModifier.cppm"
	"Source/Display-MouseButton.cppm"
	"Source/Display-MouseButtonInput.cppm"
	"Source/Display-MouseWheel.cppm"
	"Source/Display-MouseWheelInput.cppm"
	"Source/Display-ToggleKey.cppm"
	"Source/Display-WindowHandle.cppm"
	"Source/Display-WindowMode.cppm"
	"Source/Display-WindowParams.cppm"
	"Source/Display-WindowSupport.cppm"
)

set_target_properties(PonyEngine.Display PROPERTIES
	POSITION_INDEPENDENT_CODE TRUE
)

target_link_libraries(PonyEngine.Display PUBLIC
	PonyEngine.Core
)
