qt6_add_dbus_adaptor(DBUS_INTERFACES
  org.kde.StatusNotifierWatcher.xml
  statusnotifierwatcher.h
  ns::systemtray::StatusNotifierWatcher
  dbus_watcher
  StatusNotifierWatcherAdaptor
)

set_source_files_properties(
  org.kde.StatusNotifierItem.xml
  PROPERTIES
    CLASSNAME QDBusStatusNotifierItem
    INCLUDE dbustypes.h # haha D bust types
)

qt6_add_dbus_interface(DBUS_INTERFACES org.kde.StatusNotifierItem.xml dbus_item)

set_source_files_properties(
  org.kde.StatusNotifierWatcher.xml
  PROPERTIES CLASSNAME QDBusStatusNotifierWatcher
)

qt6_add_dbus_interface(DBUS_INTERFACES
  org.kde.StatusNotifierWatcher.xml
  dbus_watcher_interface
)

qt6_add_library(ns_systemtray STATIC)

target_sources(
  ns_systemtray
  PRIVATE
    dbustypes.cpp
    statusnotifierhost.cpp
    statusnotifierwatcher.cpp
    statusnotifieritem.cpp
    trayimagehandle.cpp
    systemtrayqml.cpp
    ${DBUS_INTERFACES}
)

qt_declare_logging_category(
  ns_systemtray
  IDENTIFIER "ns::systemtray::NS_LOG_SYSTEMTRAY"
  HEADER "ns_systemtray_debug.h"
  CATEGORY_NAME "ns.systemtray"
  DEFAULT_SEVERITY Warning
)

target_include_directories(
  ns_systemtray
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

qt6_add_qml_module(
  ns_systemtray
  URI "ns.plugins.SystemTray"
  VERSION 0.1
  DEPENDENCIES "ns.plugins.DBusMenu" # fix for qmlls
)

target_link_libraries(
  ns_systemtray
  PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::DBus
    ns_dbus
    ns_dbus_dbusmenu
    ns_dbus_imageprovider
    ns_icon_provider
    nightshell_includes
    ns_utils
)
