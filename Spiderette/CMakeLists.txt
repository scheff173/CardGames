file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

qt_add_executable(Spiderette ${sources} ${headers} Spiderette.svg)
set_app_svg_icon(Spiderette "${CMAKE_CURRENT_SOURCE_DIR}/Spiderette.svg")
target_link_libraries(Spiderette PRIVATE CardGames)

set_target_properties(Spiderette
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
