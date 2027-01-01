file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

qt_add_executable(Klondike ${sources} ${headers} Klondike.svg)
set_app_svg_icon(Klondike "${CMAKE_CURRENT_SOURCE_DIR}/Klondike.svg")
target_link_libraries(Klondike PRIVATE CardGames)

set_target_properties(Klondike
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
