qt6_add_library(ns_wl_toplevels STATIC)

target_sources(ns_wl_toplevels PRIVATE toplevel_manager.cpp toplevel_handle.cpp)

target_include_directories(
  ns_wl_toplevels
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

gen_wayland_protocol(
  wlp-ext-foreign-toplevel
  ext-foreign-toplevel-list-v1
  "${WAYLAND_PROTOCOLS}/staging/ext-foreign-toplevel-list"
)

qt_declare_logging_category(
  ns_wl_toplevels
  IDENTIFIER "ns::wayland::toplevels::NS_LOG_WAYLAND_TOPLEVELS"
  HEADER "ns_wayland_toplevels_debug.h"
  CATEGORY_NAME "ns.wayland.toplevels"
  DEFAULT_SEVERITY Debug
)

target_link_libraries(
  ns_wl_toplevels
  PRIVATE Qt6::Core Qt6::WaylandClient Qt6::WaylandClientPrivate
  PUBLIC wlp-ext-foreign-toplevel ns_wayland_common
)
