qt_add_library(ns_dbus_imageprovider STATIC)

target_sources(ns_dbus_imageprovider PRIVATE dbusimage.cpp)

target_include_directories(
  ns_dbus_imageprovider
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

qt_declare_logging_category(
  ns_dbus_imageprovider
  IDENTIFIER "ns::dbusprovider::NS_LOG_DBUS_IMAGE"
  HEADER "ns_dbusprovider_debug.h"
  CATEGORY_NAME "ns.dbusprovider"
  DEFAULT_SEVERITY Debug
)

# qt_add_qml_module(
#   ns_dbus_imageprovider
#   URI
#   "ns.plugins.DBusImageProvider"
#   VERSION
#   1.0
# )

target_link_libraries(
  ns_dbus_imageprovider
  PRIVATE Qt::Core Qt::Gui Qt::Qml Qt::Quick Qt::DBus
)
