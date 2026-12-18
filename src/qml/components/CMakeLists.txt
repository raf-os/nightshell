ns_qml_module(
  ns_shell_components
  URI "ns.components"
  VERSION 0.1
  FILES StyledText.qml SMouseArea.qml XDGIcon.qml ShellIcon.qml SimpleGlowBg.qml WrappedMultiEffect.qml SimpleGlowEffect.qml StyledGlowText.qml
)

ns_link_modules(ns_shell_components ns_shell_root)
