qt6_add_library(ns_wl_hyprland_toplevel_mapping STATIC)

target_sources(
  ns_wl_hyprland_toplevel_mapping
  PRIVATE hypr_toplevel_manager.cpp hypr_toplevel_handle.cpp
)

target_include_directories(
  ns_wl_hyprland_toplevel_mapping
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

gen_wayland_protocol(
  wlp-hyprland-toplevel-mapping
  hyprland-toplevel-mapping-v1
  "${CMAKE_CURRENT_SOURCE_DIR}"
  DEPENDENCIES wlp-wlr-foreign-toplevel wlp-ext-foreign-toplevel
)

# gen_wayland_protocol(
#   wlp-wlr-foreign-toplevel
#   wlr-foreign-toplevel-management-unstable-v1
#   "${CMAKE_CURRENT_SOURCE_DIR}"
# )

# target_link_libraries(
#   wlp-hyprland-toplevel-mapping
#   PUBLIC wlp-wlr-foreign-toplevel
# )

target_link_libraries(
  ns_wl_hyprland_toplevel_mapping
  PRIVATE
    Qt6::Core
    Qt6::WaylandClient
    Qt6::WaylandClientPrivate
    wlp-wlr-foreign-toplevel
    wlp-ext-foreign-toplevel
  PUBLIC wlp-hyprland-toplevel-mapping
)
