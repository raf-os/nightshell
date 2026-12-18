qt6_add_library(ns_icon_provider STATIC)

target_sources(ns_icon_provider PRIVATE icon_provider.cpp)

target_include_directories(
  ns_icon_provider
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

qt_declare_logging_category(
  ns_icon_provider
  IDENTIFIER "ns::iconprovider::NS_LOG_ICONPROVIDER"
  HEADER "ns_iconprovider_debug.h"
  CATEGORY_NAME "ns.iconprovider"
  DEFAULT_SEVERITY Debug
)

target_link_libraries(
  ns_icon_provider
  PRIVATE Qt6::Core Qt6::Qml Qt6::Quick Qt6::Gui Qt6::Svg ns_build_info
)
