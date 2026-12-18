import ns.plugins.Services

import QtQuick
import QtQuick.Effects

MultiEffect {
  id: root

  readonly property bool shouldEnable: !Gamemode.active
}
