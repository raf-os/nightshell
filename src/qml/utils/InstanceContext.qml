import QtQuick

import ns.modules.bar as MODULES_BAR

import ns.plugins.Core

QtObject {
  id: root

  property MODULES_BAR.Bar bar
  property ShellScreen screen
}
