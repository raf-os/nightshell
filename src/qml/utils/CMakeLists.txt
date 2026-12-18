ns_qml_module(
  ns_shell_utils
  URI "ns.utils"
  VERSION 0.1
  FILES InstanceContext.qml
  OPTIONAL_IMPORTS TARGET ns_shell_modules_bar
)

ns_link_modules(ns_shell_utils ns_shell_root)
