option(PONY_ENGINE_APPLICATION_ADD_DEFAULT_MANIFEST "Add default manifest." ON)
set(PONY_ENGINE_APPLICATION_SUPPORTED_OS "8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a" CACHE STRING "Supported OS GUID. By default, it corresponds to Windows 10/11.")

# Adds a manifest to the application
# path - path to a manifest.
function(pony_add_winapi_manifest path)
	target_sources(PonyEngine.Application.Impl PRIVATE "${path}")
endfunction()

if(PONY_ENGINE_APPLICATION_ADD_DEFAULT_MANIFEST)
	string(REGEX REPLACE "\\\\$" "" PONY_WINDOWS_SDK_VERSION "$ENV{WindowsSDKVersion}")
	set(MANIFEST_PATH "${CMAKE_CURRENT_BINARY_DIR}/Generated/Manifests/Application.manifest")
	configure_file("Manifests/Application.manifest.in" "${MANIFEST_PATH}")
	pony_add_winapi_manifest("${MANIFEST_PATH}")
endif()
