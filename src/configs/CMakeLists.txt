find_package(Qt6 REQUIRED COMPONENTS Core Qml Gui Quick)

function(generate_configs arg_TARGET)
  set(options GENERATE_DECLARATIVE GENERATE_JSON_SCHEMA)
  set(
    oneValueArgs
    OUTPUT_DIR
    NAMESPACE
    CLASSNAME
    HEADER
    OUT_DECLARATIVE_HEADERS
    OUT_JSON_PATH
  )
  set(multiValueArgs INPUT_FILES)

  cmake_parse_arguments(
    ARG
    "${options}"
    "${oneValueArgs}"
    "${multiValueArgs}"
    ${ARGN}
  )

  if(NOT TARGET ${arg_TARGET})
    message(FATAL_ERROR "Passed invalid target to generate_configs")
  endif()

  if(NOT ARG_INPUT_FILES)
    message(FATAL_ERROR "No input files provided for generate_configs")
  endif()

  if(NOT ARG_OUTPUT_DIR)
    message(FATAL_ERROR "No output dir provided for generate_configs")
  endif()

  set(INPUT_ARGS "")
  foreach(item IN ITEMS ${ARG_INPUT_FILES})
    list(APPEND INPUT_ARGS "-i" ${item})
  endforeach()

  set(CMD "")
  if(ARG_GENERATE_DECLARATIVE)
    list(APPEND CMD "--declarative")
  endif()

  list(APPEND CMD "--noclangd")
  list(APPEND CMD "--classname" ${ARG_CLASSNAME})
  list(APPEND CMD "--header" ${ARG_HEADER})
  list(APPEND CMD ${INPUT_ARGS})
  list(APPEND CMD "--output" ${ARG_OUTPUT_DIR}/generated)

  if(ARG_NAMESPACE)
    list(APPEND CMD "--namespace" "${ARG_NAMESPACE}")
  endif()

  if(ARG_GENERATE_JSON_SCHEMA)
    list(APPEND CMD "--json")
  endif()

  set(CMDARGS "")
  list(JOIN CMD " " CMDARGS)

  set(PROCESS_RESULT "")
  set(PROCESS_ERROR "")
  execute_process(
    COMMAND "${CMAKE_SOURCE_DIR}/scripts/configgenerator.py" ${CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE PROCESS_RESULT
    ERROR_VARIABLE PROCESS_ERROR
  )
  if(NOT PROCESS_ERROR STREQUAL "")
    message(
      FATAL_ERROR
      "Error generating config files for target ${arg_TARGET}:\n${PROCESS_ERROR}"
    )
  endif()

  target_include_directories(${arg_TARGET} PUBLIC ${ARG_OUTPUT_DIR})

  message(STATUS "Sucessfully generated configs for target ${arg_TARGET}")

  set(GENERATED_SOURCES "")
  string(JSON count LENGTH "${PROCESS_RESULT}" GENERATED)
  if(count GREATER 0)
    math(EXPR last "${count} - 1")
    foreach(i RANGE ${last})
      string(JSON path GET "${PROCESS_RESULT}" GENERATED ${i})
      list(APPEND GENERATED_SOURCES "${path}")
    endforeach()
  endif()

  target_sources(${arg_TARGET} PRIVATE ${GENERATED_SOURCES})

  if(ARG_GENERATE_DECLARATIVE)
    if(ARG_OUT_DECLARATIVE_HEADERS)
      string(JSON headers GET "${PROCESS_RESULT}" DECLARATIVE)
      set(${ARG_OUT_DECLARATIVE_HEADERS} ${headers} PARENT_SCOPE)
    endif()
  endif()

  if(ARG_GENERATE_JSON_SCHEMA)
    if(ARG_OUT_JSON_PATH)
      string(JSON jsonpath GET "${PROCESS_RESULT}" JSON_OUTPUT)
      set(${ARG_OUT_JSON_PATH} ${jsonpath} PARENT_SCOPE)
    endif()
  endif()
endfunction()

qt6_add_library(nightshell_configs SHARED)

# add_subdirectory(generated)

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

# set_source_files_properties(
#   Styles.qml
#   Fonts.qml
#   PROPERTIES QT_QML_SINGLETON_TYPE TRUE
# )
#
# set_source_files_properties(
#   "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
#   PROPERTIES QT_RESOURCE_ALIAS fonts/Oxanium.ttf
# )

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

set(CONFIG_DECLARATIVE_HEADERS "")
set(CONFIG_GENERATED_DEFAULT_JSON_PATH "")
# required to be passed onto the declarative module
set(CONFIG_GENERATED_BASEDIR ${CMAKE_CURRENT_BINARY_DIR}/include)

generate_configs(
  nightshell_configs
  GENERATE_DECLARATIVE
  GENERATE_JSON_SCHEMA
  CLASSNAME
    Config
  HEADER
    config.h
  NAMESPACE
    ns::configs
  INPUT_FILES
    xml/appearance.xml
    xml/bar.xml
    xml/modules.xml
  OUTPUT_DIR
  ${CONFIG_GENERATED_BASEDIR}
  OUT_DECLARATIVE_HEADERS CONFIG_DECLARATIVE_HEADERS
  OUT_JSON_PATH CONFIG_GENERATED_DEFAULT_JSON_PATH
)

# qt6_add_qml_module(
#   nightshell_configs
#   URI "ns.plugins.Configs"
#   VERSION 0.1
#   QML_FILES Styles.qml Fonts.qml
#   SOURCES qmlcolors.h
#   RESOURCES "${CMAKE_SOURCE_DIR}/assets/fonts/Oxanium.ttf"
# )

# set_target_properties(
#   nightshell_configs_generatedplugin
#   PROPERTIES POSITION_INDEPENDENT_CODE ON
# )

target_link_libraries(
  nightshell_configs
  PRIVATE Qt6::Core Qt6::Gui tomlplusplus::tomlplusplus
)

add_subdirectory(declarative)

# install_qml_module(nightshell_configs)

install(
  FILES ${CONFIG_GENERATED_DEFAULT_JSON_PATH}
  DESTINATION "${CMAKE_INSTALL_DATADIR}/nightshell"
)
