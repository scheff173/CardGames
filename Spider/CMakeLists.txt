file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

add_executable(Spider ${sources} ${headers} Spider.svg)
set_app_svg_icon(Spider "${CMAKE_CURRENT_SOURCE_DIR}/Spider.svg")
target_link_libraries(Spider PRIVATE CardGames)

set_target_properties(Spider
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
