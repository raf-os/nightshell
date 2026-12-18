add_library(ns_build_info INTERFACE)

if(NOT DEFINED GIT_REVISION)
  execute_process(
    COMMAND git rev-parse HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_REVISION
    OUTPUT_STRIP_TRAILING_WHITESPACE
  )
endif()

if(DEVMODE)
  set(DATADIR_LOCATION "${CMAKE_SOURCE_DIR}/assets")
else()
  set(
    DATADIR_LOCATION
    "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_DATADIR}/nightshell"
  )
endif()

configure_file(buildinfo.h.in buildinfo.h @ONLY ESCAPE_QUOTES)
target_include_directories(ns_build_info INTERFACE ${CMAKE_CURRENT_BINARY_DIR})
