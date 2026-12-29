file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

qt_add_executable(Spiderette ${sources} ${headers})
target_link_libraries(Spiderette PRIVATE CardGames)

set_target_properties(Spiderette
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
