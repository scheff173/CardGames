file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

qt_add_executable(Klondike ${sources} ${headers})
target_link_libraries(Klondike PRIVATE CardGames)

set_target_properties(Klondike
  PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>)
