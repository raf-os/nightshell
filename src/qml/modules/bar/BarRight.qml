import ns.utils as UTILS

import QtQuick
import QtQuick.Layouts

Item {
  id: root

  required property UTILS.InstanceContext context

  RowLayout {
    anchors.fill: parent

    Item {
      Layout.fillWidth: true
    }

    TimeWidget {
      Layout.fillHeight: true
    }
  }
}
