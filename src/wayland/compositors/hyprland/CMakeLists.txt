find_package(Qt6 REQUIRED COMPONENTS Core Qml Network)

add_subdirectory(toplevel-mapping)

qt6_add_library(ns_wl_hyprland STATIC)

target_sources(
  ns_wl_hyprland
  PRIVATE
    hyprland.cpp
    hyprctl.cpp
    hyprevents.cpp
    hypr_monitor.cpp
    hypr_workspace.cpp
    hypr_toplevel.cpp
    hypr_configs.cpp
)

qt_declare_logging_category(
  ns_wl_hyprland
  IDENTIFIER "ns::wayland::hyprland::NS_LOG_HYPRLAND"
  HEADER "ns_hyprland_debug.h"
  CATEGORY_NAME "ns.wayland.hyprland"
  DEFAULT_SEVERITY Debug
)

target_include_directories(
  ns_wl_hyprland
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

qt6_add_qml_module(ns_wl_hyprland URI "ns.plugins.Wayland.Hyprland" VERSION 0.2)

target_link_libraries(
  ns_wl_hyprland
  PRIVATE
    Qt6::Core
    Qt6::Qml
    Qt6::Network
    nightshell_wayland_workspaces
    ns_utils
    ns_core
    ns_services
    ns_wl_hyprland_toplevel_mapping
  PUBLIC ns_wayland_common
)

target_link_libraries(nightshell PRIVATE ns_wl_hyprland ns_wl_hyprlandplugin)
