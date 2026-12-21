cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED VERSION)
  execute_process(
    COMMAND git describe --tags --abbrev=0
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    OUTPUT_VARIABLE VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE
  )

  if("${VERSION}" STREQUAL "")
    message(FATAL_ERROR "Failed to get VERSION from git")
  endif()
endif()

string(REGEX REPLACE "^v" "" VERSION "${VERSION}")

project(nightshell VERSION ${VERSION} LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

set(QT_NO_PRIVATE_MODULE_WARNING ON)

set(ENABLE_HYPRLAND_SUPPORT ON)

include(FetchContent)

include(GNUInstallDirs)

include(cmake/gen-wayland-protocol.cmake)
include(cmake/QtDeclareLoggingCategory.cmake)
include(cmake/QtGenerateExportMacros.cmake)

find_package(
  Qt6
  6.12.1
  REQUIRED
  COMPONENTS
    Core
    Gui
    Qml
    Quick
    Widgets
    WaylandClient
    WaylandClientPrivate
    Xml
    Svg
    Network
    DBus
    ShaderTools
)
qt_standard_project_setup(REQUIRES 6.12.1)

FetchContent_Declare(
  rapidfuzz
  GIT_REPOSITORY https://github.com/rapidfuzz/rapidfuzz-cpp.git
  GIT_TAG v3.3.3
)
FetchContent_MakeAvailable(rapidfuzz)

FetchContent_Declare(
  tomlplusplus
  GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
  GIT_TAG v3.5.1
)
FetchContent_MakeAvailable(tomlplusplus)

set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml")

add_subdirectory(assets)
add_subdirectory(src)
add_subdirectory(styles)
add_subdirectory(tests)
