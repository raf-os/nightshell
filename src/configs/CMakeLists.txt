find_package(Qt6 REQUIRED COMPONENTS Core Qml Gui Quick)

qt6_add_library(nightshell_configs SHARED)

add_subdirectory(generated)

target_sources(nightshell_configs PRIVATE colors.cpp config.cpp)

set_target_properties(
  nightshell_configs
  PROPERTIES POSITION_INDEPENDENT_CODE ON
)

target_include_directories(
  nightshell_configs
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

set_source_files_properties(
  Styles.qml
  Fonts.qml
  PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

set_source_files_properties(
  "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
  PROPERTIES QT_RESOURCE_ALIAS fonts/Oxanium.ttf
)

qt_generate_export_macros(
  nightshell_configs
  HEADER "ns_configs_export.h"
  NAME "NS_CONFIGS"
)

qt_declare_logging_category(
  nightshell_configs
  IDENTIFIER "ns::configs::NS_LOG_CONFIGS"
  HEADER "ns_configs_debug.h"
  CATEGORY_NAME "ns.configs"
  DEFAULT_SEVERITY Debug
)

qt6_add_qml_module(
  nightshell_configs
  URI "ns.plugins.Configs"
  VERSION 0.1
  QML_FILES Styles.qml Fonts.qml
  SOURCES qmlcolors.h
  RESOURCES "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
  DEPENDENCIES TARGET nightshell_configs_generated
  IMPORTS TARGET nightshell_configs_generated
)

set_target_properties(
  nightshell_configs_generatedplugin
  PROPERTIES POSITION_INDEPENDENT_CODE ON
)

target_link_libraries(
  nightshell_configs
  PRIVATE
    Qt6::Core
    Qt6::Qml
    Qt6::Gui
    Qt6::Quick
    tomlplusplus::tomlplusplus
    nightshell_includes
    nightshell_configs_generatedplugin
  PUBLIC nightshell_configs_generated ns_utils
)

# install_qml_module(nightshell_configs)

install(
  FILES generated/config.json
  DESTINATION "${CMAKE_INSTALL_DATADIR}/nightshell"
)
