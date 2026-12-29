file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

add_executable(Spider ${sources} ${headers})
target_link_libraries(Spider PRIVATE CardGames)

set_target_properties(Spider
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
