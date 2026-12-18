import ns.plugins.Core

import QtQuick

Image {
  id: root

  required property string icon
  required property int size
  property string fallback
  property string path

  asynchronous: true
  width: size
  height: size
  sourceSize: Qt.size(24, 24)

  source: ShellGlobal.urlForSystemIcon(root.icon, root.fallback, root.path)
}
