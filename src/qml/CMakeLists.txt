configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/.qmlls.ini.in"
  "${CMAKE_CURRENT_SOURCE_DIR}/.qmlls.ini"
)

function(ns_qml_module arg_TARGET)
  set(options)
  set(oneValueArgs URI VERSION)
  set(
    multiValueArgs
    LIBRARIES
    FILES
    SOURCES
    DEPENDENCIES
    DEFAULT_IMPORTS
    OPTIONAL_IMPORTS
  )

  cmake_parse_arguments(
    PARSE_ARGV 1
    arg
    "${options}"
    "${oneValueArgs}"
    "${multiValueArgs}"
  )

  string(REPLACE "." "/" URI_PATH ${arg_URI})

  qt6_add_library(${arg_TARGET} STATIC)

  qt6_add_qml_module(
    ${arg_TARGET}
    URI ${arg_URI}
    VERSION ${arg_VERSION}
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/${URI_PATH}"
    QML_FILES ${arg_FILES}
    SOURCES ${arg_SOURCES}
    DEPENDENCIES ${arg_DEPENDENCIES}
    DEFAULT_IMPORTS ${arg_DEFAULT_IMPORTS}
    OPTIONAL_IMPORTS ${arg_OPTIONAL_IMPORTS}
  )

  set(MODULE_LIBRARIES)

  list(APPEND MODULE_LIBRARIES ${arg_LIBRARIES})

  target_link_libraries(${arg_TARGET} ${MODULE_LIBRARIES})
endfunction()

function(ns_link_modules arg_SOURCE arg_TARGET)
  target_link_libraries(${arg_TARGET} PRIVATE ${arg_SOURCE} ${arg_SOURCE}plugin)
endfunction()

ns_qml_module(
  ns_shell_root
  URI "ns"
  VERSION 0.1
  FILES Main.qml
)

ns_link_modules(ns_shell_root nightshell)

add_subdirectory(components)
add_subdirectory(modules)
add_subdirectory(utils)
