qt6_add_library(ns_wl_wlr_toplevel_management STATIC)

target_sources(
  ns_wl_wlr_toplevel_management
  PRIVATE wlr_toplevel_manager.cpp wlr_toplevel_handle.cpp
)

target_include_directories(
  ns_wl_wlr_toplevel_management
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

gen_wayland_protocol(
  wlp-wlr-foreign-toplevel
  wlr-foreign-toplevel-management-unstable-v1
  "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(
  ns_wl_wlr_toplevel_management
  PRIVATE Qt6::Core Qt6::WaylandClient Qt6::WaylandClientPrivate
  PUBLIC wlp-wlr-foreign-toplevel
)
