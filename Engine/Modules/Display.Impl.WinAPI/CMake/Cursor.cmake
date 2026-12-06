set(PONY_CURSOR_LIST_SOURCE_FILE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Source/Display-CursorList.cppm.in")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSOR_LIST_SOURCE_FILE_PATH "${PONY_CURSOR_LIST_SOURCE_FILE_PATH}")
set(PONY_CURSOR_LIST_TARGET_FILE_PATH "${CMAKE_CURRENT_BINARY_DIR}/Generated/Source/Display-CursorList.cppm")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSOR_LIST_TARGET_FILE_PATH "${PONY_CURSOR_LIST_TARGET_FILE_PATH}")
set(PONY_DISPLAY_CURSOR_COUNT 0)
set(PONY_DISPLAY_CURSORS "")
configure_file("${PONY_CURSOR_LIST_SOURCE_FILE_PATH}" "${PONY_CURSOR_LIST_TARGET_FILE_PATH}")
target_sources(PonyEngine.Display.Impl PRIVATE FILE_SET CXX_MODULES BASE_DIRS "${CMAKE_CURRENT_BINARY_DIR}" FILES "${PONY_CURSOR_LIST_TARGET_FILE_PATH}")
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSOR_COUNT 0)
set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSORS "")

function(pony_add_cursor_shape id cursor)
	get_target_property(cursor_count PonyEngine.Display.Impl PONY_CURSOR_COUNT)
	math(EXPR cursor_count "${cursor_count} + 1")
	set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSOR_COUNT "${cursor_count}")

	get_target_property(cursors PonyEngine.Display.Impl PONY_CURSORS)
	string(APPEND cursors
		"std::pair(std::string_view(\"${id}\"), std::string_view(\"${cursor}\")),\n"
	)
	set_target_properties(PonyEngine.Display.Impl PROPERTIES PONY_CURSORS "${cursors}")

	get_target_property(cursor_list_source_file_path PonyEngine.Display.Impl PONY_CURSOR_LIST_SOURCE_FILE_PATH)
	get_target_property(cursor_list_target_file_path PonyEngine.Display.Impl PONY_CURSOR_LIST_TARGET_FILE_PATH)
	set(PONY_DISPLAY_CURSOR_COUNT "${cursor_count}")
	set(PONY_DISPLAY_CURSORS "${cursors}")
	configure_file("${cursor_list_source_file_path}" "${cursor_list_target_file_path}")
endfunction()
