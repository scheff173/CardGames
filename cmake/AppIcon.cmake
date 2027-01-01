include_guard(GLOBAL)

find_program(MAGICK_EXE magick REQUIRED)

function(set_app_svg_icon TARGET_NAME SVG_FILE)
  set(ICO_FILE "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.ico")
  set(RC_FILE  "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_icon.rc")
  # 1. convert .svg file to multi resolution .ico file
  add_custom_command(
    OUTPUT "${ICO_FILE}"
    COMMAND "${MAGICK_EXE}"
      -background none "${SVG_FILE}"
      -define icon:auto-resize=256,128,64,48,32,24,16 "${ICO_FILE}"
    DEPENDS "${SVG_FILE}"
    COMMENT "Make .ico file for ${TARGET_NAME}..."
    VERBATIM)
  # 2. create Windows resourcen file (.rc)
  file(GENERATE OUTPUT "${RC_FILE}"
   CONTENT "IDI_ICON1 ICON \"${ICO_FILE}\"\n")
  # 3. set dependencies explicitly
  set_source_files_properties("${RC_FILE}"
    PROPERTIES OBJECT_DEPENDS "${ICO_FILE}")
  # 4. link resource file to executable
  target_sources(${TARGET_NAME} PRIVATE "${RC_FILE}")
endfunction()
