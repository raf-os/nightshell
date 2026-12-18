import ns.plugins.Configs
import ns.plugins.Components
import ns.plugins.Utils
import ns.components

import QtQuick
import QtQuick.Effects

SMouseArea {
  id: root

  implicitWidth: 48

  SimpleGlowBg {
    anchors.fill: parent
    color: Colors.primary
  }

  ChamferRect {
    anchors.fill: root
    color: Colors.primaryContent
    borderWidth: 1
    borderColor: Colors.primary

    bottomLeftChamfer: Math.round(height / 4)
  }

  XDGIcon {
    id: osIcon

    anchors.centerIn: parent

    icon: SystemInfo.iconName
    size: 18
    sourceSize: Qt.size(size, size)

    layer.enabled: true
    layer.effect: MultiEffect {
      colorization: 1
      colorizationColor: Colors.primary
      brightness: 0.5
      saturation: -0.1
    }
  }
}
