configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/.qmlls.ini.in"
  "${CMAKE_CURRENT_SOURCE_DIR}/.qmlls.ini"
)

qt6_add_library(ns_configs_declarative STATIC)

set_source_files_properties(
  Styles.qml
  AppFonts.qml
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

set_source_files_properties(
  "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
  PROPERTIES QT_RESOURCE_ALIAS fonts/Oxanium.ttf
)

# qml type registrations needs to pick up the generated folder
target_include_directories(
  ns_configs_declarative
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CONFIG_GENERATED_BASEDIR}/generated
)

qt6_add_qml_module(
  ns_configs_declarative
  URI "ns.plugins.Configs"
  VERSION 0.1
  QML_FILES Styles.qml AppFonts.qml
  SOURCES qmlcolors.h qmlconfig.h ${CONFIG_DECLARATIVE_HEADERS}
  RESOURCES "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
)

target_link_libraries(
  ns_configs_declarative
  PRIVATE Qt6::Core Qt6::Qml Qt6::Quick
  PUBLIC nightshell_configs
)
