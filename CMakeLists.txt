cmake_minimum_required(VERSION 3.21)

# CONFIGURATION

project(CardGames VERSION 1.0.0 LANGUAGES CXX)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

include_directories("${CMAKE_SOURCE_DIR}")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(AppIcon)

# SHARED LIBRARY

file(GLOB headers CONFIGURE_DEPENDS *.h)
file(GLOB sources CONFIGURE_DEPENDS *.cc)

add_library(CardGames ## @todo SHARED
  ${sources} ${headers})
qt6_add_resources(CardGames "CardGames"
  PREFIX "/"
  FILES
    icons/edit-redo.svg
    icons/edit-undo.svg)
target_link_libraries(CardGames PUBLIC Qt6::Widgets)

# APPLICATIONS

#add_subdirectory(tests)
add_subdirectory(FreeCell)
add_subdirectory(Klondike)
add_subdirectory(Spider)
add_subdirectory(Spiderette)

# DEPLOYMENT

install(TARGETS FreeCell Klondike Spider Spiderette
  RUNTIME DESTINATION bin
  COMPONENT applications)

get_target_property(_qmake_executable Qt6::qmake IMPORTED_LOCATION)
get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}" REQUIRED)

install(CODE "
    foreach(exe FreeCell.exe Klondike.exe Spider.exe Spiderette.exe)
        execute_process(
            COMMAND \"${WINDEPLOYQT_EXECUTABLE}\"
                --release
                --no-translations
                --no-opengl-sw
                \"\${CMAKE_INSTALL_PREFIX}/bin/\${exe}\"
            COMMAND_ERROR_IS_FATAL ANY
        )
    endforeach()
" COMPONENT applications)

file(WRITE "${CMAKE_BINARY_DIR}/installscript.qs" [[
function Component() {}
Component.prototype.createOperations = function()
{
    component.createOperations();
    if (systemInfo.kernelType === "winnt" || installer.value("os") === "win") {
        component.addOperation("CreateShortcut", "@TargetDir@/bin/FreeCell.exe", "@StartMenuDir@/FreeCell.lnk", "workingDirectory=@TargetDir@/bin");
        component.addOperation("CreateShortcut", "@TargetDir@/bin/Klondike.exe", "@StartMenuDir@/Klondike.lnk", "workingDirectory=@TargetDir@/bin");
        component.addOperation("CreateShortcut", "@TargetDir@/bin/Spider.exe", "@StartMenuDir@/Spider.lnk", "workingDirectory=@TargetDir@/bin");
        component.addOperation("CreateShortcut", "@TargetDir@/bin/Spiderette.exe", "@StartMenuDir@/Spiderette.lnk", "workingDirectory=@TargetDir@/bin");
    }
}
]])

set(CPACK_GENERATOR "IFW")
set(CPACK_PACKAGE_NAME "CardGames")
set(CPACK_PACKAGE_VENDOR "D. Scheffter")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Collection of Classic Card Games (FreeCell, Klondike, Spider, Spiderette)")
set(CPACK_PACKAGE_FILE_NAME "CardGames-Setup-${PROJECT_VERSION}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "Card Games")

set(CPACK_COMPONENTS_ALL applications)

set(CPACK_IFW_ROOT "D:/Qt6/Tools/QtInstallerFramework/4.11")
set(CPACK_IFW_PACKAGE_TITLE "Card Games Setup")
set(CPACK_IFW_PACKAGE_START_MENU_DIRECTORY "Card Games")

file(WRITE "${CMAKE_BINARY_DIR}/controlscript.qs" [[
function Controller()
{
}

Controller.prototype.TargetDirectoryPageCallback = function()
{
  var page = gui.currentPageWidget();
  if (page == null) return;
  // function to remove existing installation
  var purgeExisting = function() {
    var dir = page.TargetDirectoryLineEdit.text;
    var maintenanceTool = dir + "/maintenancetool.exe";
    if (installer.fileExists(maintenanceTool)) {
      console.log("Remove existing installation from " + dir);
      installer.execute(maintenanceTool, ["--confirm-command", "purge"]);
    }
  };
  // check immediately  
  purgeExisting();
  // check input of user
  page.TargetDirectoryLineEdit.textChanged.connect(purgeExisting);
}
]])
set(CPACK_IFW_PACKAGE_CONTROL_SCRIPT "${CMAKE_BINARY_DIR}/controlscript.qs")

include(CPack)
include(CPackIFW)

# make start menu links in the installer
cpack_add_component(applications
  DISPLAY_NAME "Card Games"
  DESCRIPTION "FreeCell, Klondike, Spider, and Spiderette"
  REQUIRED)
cpack_ifw_configure_component(applications
  VERSION "${PROJECT_VERSION}"
  SCRIPT "${CMAKE_BINARY_DIR}/installscript.qs")

# custom target for deploy in VS

if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_custom_target(CardGamesDeploy
    COMMAND "${CMAKE_CPACK_COMMAND}" -C "$<CONFIG>" --config "${CMAKE_BINARY_DIR}/CPackConfig.cmake"
    DEPENDS FreeCell Klondike Spider Spiderette
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    COMMENT "CardGames (Deploy $<CONFIG>)..."
    VERBATIM)
endif()
