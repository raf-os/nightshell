pragma ComponentBehavior: Bound
import ns.plugins.Core

import QtQuick

Item {
  id: root

  required property string icon
  required property int size

  implicitWidth: size
  implicitHeight: size

  Image {
    id: imgComp

    anchors.centerIn: parent

    asynchronous: true
    width: root.size
    height: root.size
    sourceSize: Qt.size(24, 24)

    source: ShellGlobal.urlForShellIcon(root.icon)
  }
}
