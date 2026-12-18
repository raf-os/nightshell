ns_qml_module(
  ns_shell_modules
  URI "ns.modules"
  VERSION 0.1
  FILES Main.qml PanelMask.qml BaseWidget.qml
  DEPENDENCIES TARGET ns_core
)

ns_link_modules(ns_shell_root ns_shell_modules)

add_subdirectory(bar)
