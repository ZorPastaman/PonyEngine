function(pony_apply_flags target)
	if(TARGET ${target})
		pony_set_log_defines(${target} ${PONY_ENGINE_LOG_LEVEL} ${PONY_ENGINE_LOG_STACKTRACE_LEVEL})
	endif()
endfunction()

macro(pony_add_to_module_list target module_list)
	if(TARGET ${target})
		list(APPEND ${module_list} ${target})
	endif()
endmacro()

macro(pony_manage_module_group module_list group_target intall_targets)
	if(${module_list})
		pony_make_module_group(${group_target} MODULES ${${module_list}})
		pony_apply_flags(${group_target})
		pony_add_application_modules(${group_target})
		list(APPEND ${intall_targets} ${group_target})
	endif()
endmacro()

if(NOT TARGET PonyEngine.Application.Impl)
	message(FATAL_ERROR "PonyEngine.Application.Impl wasn't added to the engine build")
endif()

set(PONY_LOG_MODULES "")
set(PONY_TIME_MODULES "")
set(PONY_JOB_MODULES "")
set(PONY_FILE_MODULES "")
set(PONY_RESOURCE_MODULES "")
set(PONY_DISPLAY_MODULES "")
set(PONY_RENDER_MODULES "")
set(PONY_INPUT_MODULES "")
set(PONY_WORLD_MODULES "")

pony_apply_flags(PonyEngine.Core)

pony_apply_flags(PonyEngine.Log)
pony_apply_flags(PonyEngine.Log.Ext)
pony_apply_flags(PonyEngine.Log.Impl)
pony_add_to_module_list(PonyEngine.Log.Impl PONY_LOG_MODULES)
pony_apply_flags(PonyEngine.Log.Console.Impl)
pony_add_to_module_list(PonyEngine.Log.Console.Impl PONY_LOG_MODULES)
pony_apply_flags(PonyEngine.Log.File.Impl)
pony_add_to_module_list(PonyEngine.Log.File.Impl PONY_LOG_MODULES)
pony_apply_flags(PonyEngine.Log.WinDebug.Impl)
pony_add_to_module_list(PonyEngine.Log.WinDebug.Impl PONY_LOG_MODULES)

pony_apply_flags(PonyEngine.Time)
pony_apply_flags(PonyEngine.Time.Impl)
pony_add_to_module_list(PonyEngine.Time.Impl PONY_TIME_MODULES)

pony_apply_flags(PonyEngine.Job)
pony_apply_flags(PonyEngine.Job.Impl)
pony_add_to_module_list(PonyEngine.Job.Impl PONY_JOB_MODULES)

pony_apply_flags(PonyEngine.File)
pony_apply_flags(PonyEngine.File.Impl)
pony_add_to_module_list(PonyEngine.File.Impl PONY_FILE_MODULES)

pony_apply_flags(PonyEngine.Resource)
pony_apply_flags(PonyEngine.Resource.Ext)
pony_apply_flags(PonyEngine.Resource.Impl)
pony_add_to_module_list(PonyEngine.Resource.Impl PONY_RESOURCE_MODULES)
pony_apply_flags(PonyEngine.Resource.Pack)
pony_apply_flags(PonyEngine.Resource.Pack.Impl)
pony_add_to_module_list(PonyEngine.Resource.Pack.Impl PONY_RESOURCE_MODULES)
pony_apply_flags(PonyEngine.Resource.Text.Impl)
pony_add_to_module_list(PonyEngine.Resource.Text.Impl PONY_RESOURCE_MODULES)
pony_apply_flags(PonyEngine.Resource.World.Ext)
pony_apply_flags(PonyEngine.Resource.World.Impl)
pony_add_to_module_list(PonyEngine.Resource.World.Impl PONY_RESOURCE_MODULES)
pony_apply_flags(PonyEngine.Resource.World.Meta.Impl)
pony_add_to_module_list(PonyEngine.Resource.World.Meta.Impl PONY_RESOURCE_MODULES)
pony_apply_flags(PonyEngine.Resource.World.Hierarchy.Impl)
pony_add_to_module_list(PonyEngine.Resource.World.Hierarchy.Impl PONY_RESOURCE_MODULES)

pony_apply_flags(PonyEngine.Display)
pony_apply_flags(PonyEngine.Display.Impl)
pony_add_to_module_list(PonyEngine.Display.Impl PONY_DISPLAY_MODULES)

pony_apply_flags(PonyEngine.RenderDevice)
pony_apply_flags(PonyEngine.RenderDevice.Ext)
pony_apply_flags(PonyEngine.RenderDevice.Impl)
pony_add_to_module_list(PonyEngine.RenderDevice.Impl PONY_RENDER_MODULES)
pony_apply_flags(PonyEngine.RenderDevice.DXGI)
pony_apply_flags(PonyEngine.RenderDevice.D3D)
pony_apply_flags(PonyEngine.RenderDevice.D3D12.Impl)
pony_add_to_module_list(PonyEngine.RenderDevice.D3D12.Impl PONY_RENDER_MODULES)

pony_apply_flags(PonyEngine.WinInput)
pony_apply_flags(PonyEngine.WinInput.Impl)
pony_add_to_module_list(PonyEngine.WinInput.Impl PONY_INPUT_MODULES)
pony_apply_flags(PonyEngine.RawInput)
pony_apply_flags(PonyEngine.RawInput.Ext)
pony_apply_flags(PonyEngine.RawInput.Impl)
pony_add_to_module_list(PonyEngine.RawInput.Impl PONY_INPUT_MODULES)
pony_apply_flags(PonyEngine.RawInput.Keyboard.Impl)
pony_add_to_module_list(PonyEngine.RawInput.Keyboard.Impl PONY_INPUT_MODULES)
pony_apply_flags(PonyEngine.RawInput.Mouse.Impl)
pony_add_to_module_list(PonyEngine.RawInput.Mouse.Impl PONY_INPUT_MODULES)
pony_apply_flags(PonyEngine.RawInput.XInput.Impl)
pony_add_to_module_list(PonyEngine.RawInput.XInput.Impl PONY_INPUT_MODULES)

pony_apply_flags(PonyEngine.World)
pony_apply_flags(PonyEngine.World.Impl)
pony_add_to_module_list(PonyEngine.World.Impl PONY_WORLD_MODULES)
pony_apply_flags(PonyEngine.World.Meta)
pony_apply_flags(PonyEngine.World.Meta.Impl)
pony_add_to_module_list(PonyEngine.World.Meta.Impl PONY_WORLD_MODULES)
pony_apply_flags(PonyEngine.World.Hierarchy)
pony_apply_flags(PonyEngine.World.Hierarchy.Impl)
pony_add_to_module_list(PonyEngine.World.Hierarchy.Impl PONY_WORLD_MODULES)

pony_apply_flags(PonyEngine.Application)
pony_apply_flags(PonyEngine.Application.Impl)

set(PONY_INSTALL_TARGETS PonyEngine.Application.Impl)
if(PONY_MAKE_GROUPS)
	pony_manage_module_group(PONY_LOG_MODULES PonyModule.Log PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_TIME_MODULES PonyModule.Time PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_JOB_MODULES PonyModule.Job PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_INPUT_MODULES PonyModule.Input PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_DISPLAY_MODULES PonyModule.Display PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_RENDER_MODULES PonyModule.Render PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_FILE_MODULES PonyModule.File PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_RESOURCE_MODULES PonyModule.Resource PONY_INSTALL_TARGETS)
	pony_manage_module_group(PONY_WORLD_MODULES PonyModule.World PONY_INSTALL_TARGETS)
else()
	pony_add_application_modules(
		${PONY_LOG_MODULES}
		${PONY_TIME_MODULES}
		${PONY_JOB_MODULES}
		${PONY_INPUT_MODULES}
		${PONY_DISPLAY_MODULES}
		${PONY_RENDER_MODULES}
		${PONY_FILE_MODULES}
		${PONY_RESOURCE_MODULES}
		${PONY_WORLD_MODULES}
	)
endif()

install(TARGETS ${PONY_INSTALL_TARGETS}
	RUNTIME DESTINATION .
	LIBRARY DESTINATION .
)
