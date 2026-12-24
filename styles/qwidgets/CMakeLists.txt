qt6_add_library(nightshell_widgets_style_plugin SHARED)

target_sources(
  nightshell_widgets_style_plugin
  PRIVATE nswidgetsstyleplugin.cpp nightshellstyle.cpp
)

target_include_directories(
  nightshell_widgets_style_plugin
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(
  nightshell_widgets_style_plugin
  PRIVATE Qt6::Core Qt6::Widgets
  PUBLIC nightshell_configs
)

add_subdirectory(testapp)
