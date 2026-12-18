import ns.plugins.Configs
import ns.plugins.Core
import ns.plugins.Components
import ns.components as COMPONENTS
import ns.utils as UTILS

import QtQuick

Item {
  id: root

  required property UTILS.InstanceContext context

  readonly property int hPadding: Styles.padding_md

  ActiveToplevelViewer {
    id: toplevelViewer
    shellGlobal: ShellGlobal
    model: root.context.screen.workspaces
  }

  ChamferRect {
    id: bgRect

    implicitWidth: Math.min(root.width, txt.width)
    implicitHeight: parent.height

    color: Colors.primaryContent
    borderWidth: 1
    borderColor: Colors.primary
    bottomRightChamfer: 8
  }

  TextMetrics {
    id: metrics

    text: toplevelViewer.toplevel?.title ?? "Desktop"
    font: txt.font

    elideWidth: root.width - (root.hPadding * 2) - 8
    elide: Text.ElideRight
  }

  COMPONENTS.StyledGlowText {
    id: txt

    anchors {
      top: parent.top
      bottom: parent.bottom
    }

    text: metrics.elidedText

    font.capitalization: Font.AllUppercase
    font.pointSize: Styles.text_md
    font.weight: 600

    color: Colors.primary

    verticalAlignment: Text.AlignVCenter

    leftPadding: root.hPadding
    rightPadding: root.hPadding + 4
  }
}
