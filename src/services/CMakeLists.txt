qt6_add_library(ns_services STATIC)

target_sources(ns_services PRIVATE gamemode.cpp systemtime.cpp)

target_include_directories(ns_services PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

qt6_add_qml_module(ns_services URI "ns.plugins.Services" VERSION 0.1)

target_link_libraries(ns_services PRIVATE Qt6::Core Qt6::Qml)

add_subdirectory(systemtray)
