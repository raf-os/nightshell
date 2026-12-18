find_package(Qt6 REQUIRED COMPONENTS Core)

include(FetchContent)
FetchContent_Declare(
  cpptrace
  GIT_REPOSITORY https://github.com/jeremy-rifkin/cpptrace.git
  GIT_TAG v1.0.4
)
set(CPPTRACE_UNWIND_WITH_LIBUNWIND True)
FetchContent_MakeAvailable(cpptrace)

qt6_add_library(ns_crash STATIC)

target_include_directories(ns_crash PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(ns_crash PRIVATE crash_handler.cpp)

target_link_libraries(
  ns_crash
  PRIVATE Qt6::Core cpptrace::cpptrace ns_build_info ns_common
)
