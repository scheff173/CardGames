file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

qt_add_executable(FreeCell ${sources} ${headers} FreeCell.svg)
set_app_svg_icon(FreeCell "${CMAKE_CURRENT_SOURCE_DIR}/FreeCell.svg")
target_link_libraries(FreeCell PRIVATE CardGames)

set_target_properties(FreeCell
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
