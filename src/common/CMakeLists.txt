find_package(Qt6 REQUIRED COMPONENTS Core)

qt6_add_library(ns_common STATIC)

target_sources(ns_common PRIVATE instance_info.cpp)

target_include_directories(ns_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(ns_common PRIVATE Qt6::Core)
