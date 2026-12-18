qt6_add_library(ns_dbus STATIC)

set_source_files_properties(
  org.freedesktop.DBus.Properties.xml
  PROPERTIES CLASSNAME DBusIntrospectionProperties
)
qt6_add_dbus_interface(
  DBUS_INTROSPECTION_INTERFACES
  org.freedesktop.DBus.Properties.xml
  dbus_introspection_properties
)

target_include_directories(
  ns_dbus
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

target_sources(
  ns_dbus
  PRIVATE dbusutils.cpp dbus_bindable_group.cpp ${DBUS_INTROSPECTION_INTERFACES}
)

qt_declare_logging_category(
  ns_dbus
  IDENTIFIER "ns::dbus::NS_LOG_DBUS"
  HEADER "ns_dbus_debug.h"
  CATEGORY_NAME "ns.dbus"
  DEFAULT_SEVERITY Debug
)

target_link_libraries(ns_dbus PRIVATE Qt6::Core Qt6::DBus nightshell_includes)

add_subdirectory(dbusmenu)
