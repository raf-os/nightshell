find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt6_add_executable(nightshell_crash_reporter main.cpp)

target_sources(nightshell_crash_reporter PRIVATE mainwindow.cpp)

target_link_libraries(
  nightshell_crash_reporter
  PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets
)
