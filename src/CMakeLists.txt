find_package(
  Qt6
  REQUIRED
  COMPONENTS
    Core
    Gui
    Qml
    Xml
    Svg
    Quick
    Network
    DBus
    WaylandClient
    WaylandClientPrivate
    ShaderTools
)

qt6_add_executable(nightshell main.cpp)

# target_sources(nightshell PRIVATE)

add_subdirectory(build-info)
add_subdirectory(core)
add_subdirectory(common)
add_subdirectory(components)
add_subdirectory(configs)
add_subdirectory(iconprovider)
add_subdirectory(dbusimageprovider)
add_subdirectory(dbus)
add_subdirectory(crash)
add_subdirectory(services)
add_subdirectory(utils)
add_subdirectory(wayland)
add_subdirectory(qml)
add_subdirectory(crash-gui)

target_link_libraries(
  nightshell
  PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    ns_common
    ns_crash
    ns_core
    ns_services
    ns_servicesplugin
    ns_utils
    ns_utilsplugin
    nightshell_configs
    ns_configs_declarative
    ns_configs_declarativeplugin
    nightshell_components
    ns_wayland
    ns_shell_root
    ns_shell_rootplugin
    ns_build_info
    ns_icon_provider
    ns_dbus_imageprovider
    ns_systemtray
    ns_systemtrayplugin
)

if(DEVMODE)
  target_compile_definitions(nightshell PRIVATE QT_QML_DEBUG)

  qt6_add_qml_preview(nightshell)
endif()
