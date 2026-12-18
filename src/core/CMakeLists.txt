find_package(
  Qt6
  REQUIRED
  COMPONENTS Core Qml Gui Quick WaylandClient WaylandClientPrivate
)

set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml")

add_subdirectory(includes)
# add_subdirectory(utils)
# add_subdirectory(configs)
# add_subdirectory(interfaces)

qt6_add_library(ns_core STATIC)

target_include_directories(
  ns_core
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

target_sources(
  ns_core
  PRIVATE
    shell_global.cpp
    shell_root.cpp
    object_repeater.cpp
    screen_info.cpp
    workspace_instance.cpp
    workspace_model.cpp
    workspace_sort_filter.cpp
    global_workspaces.cpp
    toplevel_model.cpp
    toplevel_instance.cpp
    windowmask.cpp
    active_toplevel_viewer.cpp
)

qt_declare_logging_category(
  ns_core
  IDENTIFIER "ns::NS_LOG_CORE"
  HEADER "ns_core_debug.h"
  CATEGORY_NAME "ns.core"
  DEFAULT_SEVERITY Debug
)

qt6_add_qml_module(
  ns_core
  URI "ns.plugins.Core"
  VERSION 0.1
  PLUGIN_TARGET ns_core_plugin
  DEPENDENCIES QtQml
)

target_link_libraries(
  ns_core
  PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Gui
    Qt6::WaylandClient
    Qt6::WaylandClientPrivate
    nightshell_wayland_workspaces
    nightshell_includes
    ns_build_info
  PUBLIC ns_wayland_common ns_wl_toplevels
)
