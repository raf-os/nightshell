find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt6_add_executable(ns_styles_qwidgets_testapp main.cpp)

target_sources(ns_styles_qwidgets_testapp PRIVATE window.cpp)

set_target_properties(
  ns_styles_qwidgets_testapp
  PROPERTIES OUTPUT_NAME "qwidgets_styles_test"
)

target_link_libraries(
  ns_styles_qwidgets_testapp
  PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets nightshell_widgets_style_plugin
)
