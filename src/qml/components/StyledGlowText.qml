pragma ComponentBehavior: Bound

import ns.plugins.Services

import QtQuick
import QtQuick.Effects

StyledText {
  id: root

  layer.enabled: !Gamemode.active
  layer.effect: MultiEffect {
    shadowEnabled: true
    shadowColor: root.color
    brightness: 0.2
    contrast: 0.3
    blur: 8
    blurMultiplier: 1
  }
}
