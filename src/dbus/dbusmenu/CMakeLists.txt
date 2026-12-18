find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick DBus)

set_source_files_properties(
  com.canonical.dbusmenu.xml
  PROPERTIES
    CLASSNAME DBusMenuInterface
    INCLUDE ${CMAKE_CURRENT_SOURCE_DIR}/dbusmenu_types.h
)

qt6_add_dbus_interface(DBUS_INTERFACES com.canonical.dbusmenu.xml dbus_menu)

qt6_add_library(ns_dbus_dbusmenu STATIC)

target_sources(
  ns_dbus_dbusmenu
  PRIVATE
    dbusmenu_types.cpp
    dbusmenu_enums.cpp
    dbusmenupngimage.cpp
    dbusmenumodel.cpp
    scopeddbusmenuview.cpp
    ${DBUS_INTERFACES}
)

target_include_directories(
  ns_dbus_dbusmenu
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

qt_declare_logging_category(
  ns_dbus
  IDENTIFIER "ns::dbusmenu::NS_LOG_DBUSMENU"
  HEADER "ns_dbusmenu_debug.h"
  CATEGORY_NAME "ns.dbus.dbusmenu"
  DEFAULT_SEVERITY Debug
)

qt6_add_qml_module(ns_dbus_dbusmenu URI "ns.plugins.DBusMenu" VERSION 0.1)

target_link_libraries(
  ns_dbus_dbusmenu
  PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::DBus
    ns_dbus
    ns_dbus_imageprovider
    ns_icon_provider
)
