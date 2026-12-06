set(PONY_WINDOW_ICON_LIST_SOURCE_FILE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Source/Display-WindowIconList.cppm.in")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICON_LIST_SOURCE_FILE_PATH "${PONY_WINDOW_ICON_LIST_SOURCE_FILE_PATH}")
set(PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH "${CMAKE_CURRENT_BINARY_DIR}/Generated/Source/Display-WindowIconList.cppm")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH "${PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH}")
set(PONY_DISPLAY_WINDOW_ICON_COUNT 0)
set(PONY_DISPLAY_WINDOW_ICONS "")
configure_file("${PONY_WINDOW_ICON_LIST_SOURCE_FILE_PATH}" "${PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH}")
target_sources(PonyEngine.Display.Impl PRIVATE FILE_SET CXX_MODULES BASE_DIRS "${CMAKE_CURRENT_BINARY_DIR}" FILES "${PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH}")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICON_COUNT 0)
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICONS "")

function(pony_add_window_icon id big_icon small_icon)
	get_target_property(window_icon_count PonyEngine.Display.Impl PONY_WINDOW_ICON_COUNT)
	math(EXPR window_icon_count "${window_icon_count} + 1")
	set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICON_COUNT "${window_icon_count}")

	get_target_property(window_icons PonyEngine.Display.Impl PONY_WINDOW_ICONS)
	string(APPEND window_icons
		"std::pair(std::string_view(\"${id}\"), WindowIcon{.bigIcon = \"${big_icon}\", .smallIcon = \"${small_icon}\"}),\n"
	)
	set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_WINDOW_ICONS "${window_icons}")

	get_target_property(window_icon_list_source_file_path PonyEngine.Display.Impl PONY_WINDOW_ICON_LIST_SOURCE_FILE_PATH)
	get_target_property(window_icon_list_target_file_path PonyEngine.Display.Impl PONY_WINDOW_ICON_LIST_TARGET_FILE_PATH)
	set(PONY_DISPLAY_WINDOW_ICON_COUNT "${window_icon_count}")
	set(PONY_DISPLAY_WINDOW_ICONS "${window_icons}")
	configure_file("${window_icon_list_source_file_path}" "${window_icon_list_target_file_path}")
endfunction()
