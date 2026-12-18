ns_qml_module(
  ns_shell_modules_bar
  URI "ns.modules.bar"
  VERSION 0.1
  FILES Bar.qml ToplevelTitle.qml Workspaces.qml WorkspaceItem.qml BarLeft.qml BarRight.qml DashboardButton.qml TimeWidget.qml
)

ns_link_modules(ns_shell_modules_bar ns_shell_modules)
