pragma ComponentBehavior: Bound

import ns.plugins.Core
import ns.utils as UTILS

import QtQuick
import QtQuick.Layouts

Item {
  id: root

  required property UTILS.InstanceContext context

  RowLayout {
    id: mainLayout

    anchors.fill: parent

    DashboardButton {
      Layout.fillHeight: true
    }

    Loader {
      active: ShellGlobal.canShowRecentToplevel

      Layout.fillWidth: active ? true : false
      Layout.fillHeight: true

      sourceComponent: ToplevelTitle {
        id: toplevelTitle
        context: root.context
      }
    }
  }
}
