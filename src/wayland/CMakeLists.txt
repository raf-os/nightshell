qt6_add_library(ns_wayland)

add_subdirectory(common)
add_subdirectory(layer-shell)
add_subdirectory(toplevels)
add_subdirectory(workspaces)
add_subdirectory(xdg-activation)
add_subdirectory(wlr/toplevel-management)
add_subdirectory(compositors)

target_sources(ns_wayland PRIVATE layer-shell/qml_layer_window.cpp)

target_include_directories(
  ns_wayland
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/layer-shell"
)

qt6_add_qml_module(
  ns_wayland
  URI "ns.plugins.Wayland"
  VERSION 0.1
  DEPENDENCIES QtQml
)

target_link_libraries(
  ns_wayland
  PRIVATE Qt6::WaylandClient Qt6::WaylandClientPrivate
  PUBLIC
    ns_wayland_common
    ns_wlr_layer_shell
    ns_wl_toplevels
    ns_wl_wlr_toplevel_management
    nightshell_wayland_workspaces
)
