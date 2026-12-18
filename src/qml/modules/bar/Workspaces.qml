pragma ComponentBehavior: Bound

import ns.utils

import ns.plugins.Core
import ns.plugins.Configs

import QtQuick

Item {
  id: root

  required property InstanceContext context
  required property WorkspaceModelProxy workspaceModel

  implicitWidth: Math.min(listView.contentWidth, 256)

  ListView {
    id: listView

    spacing: Styles.spacing_sm

    anchors {
      top: root.top
      bottom: root.bottom
      horizontalCenter: root.horizontalCenter
    }

    implicitWidth: root.implicitWidth
    acceptedButtons: Qt.NoButton

    orientation: ListView.Horizontal

    model: root.workspaceModel

    delegate: WorkspaceItem {
      size: listView.height
    }
  }
}
