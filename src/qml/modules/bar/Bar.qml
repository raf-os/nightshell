import ns.plugins.Configs
import ns.plugins.Core

import ns.utils as UTILS

import QtQuick

Item {
  id: root

  required property UTILS.InstanceContext context

  readonly property int padding: 4

  implicitHeight: Styles.bar_height

  WorkspaceModelProxy {
    id: wpModel
    parentModel: root.context.screen.workspaces
  }

  BarLeft {
    id: barLeft

    context: root.context

    anchors {
      top: root.top
      bottom: root.bottom
      left: root.left
      right: workspacesItem.left
      margins: root.padding
      leftMargin: Styles.padding_lg
    }
  }

  Workspaces {
    id: workspacesItem

    context: root.context
    workspaceModel: wpModel

    anchors {
      top: root.top
      topMargin: root.padding
      bottom: root.bottom
      bottomMargin: root.padding
      horizontalCenter: root.horizontalCenter
    }
  }

  BarRight {
    id: barRight

    context: root.context

    anchors {
      top: parent.top
      bottom: parent.bottom
      left: workspacesItem.right
      right: root.right
      margins: root.padding
      rightMargin: Styles.padding_lg
    }
  }
}
