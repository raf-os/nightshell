import ns.plugins.Configs
import ns.components
import ns.modules
import ns.plugins.Services

import QtQuick
import QtQuick.Layouts

BaseWidget {
  id: root

  implicitWidth: (dateFontMetrics.averageCharacterWidth * 8) + (timeFontMetrics.averageCharacterWidth * 5) + mainLayout.spacing + padding * 2

  readonly property int padding: Styles.padding_xs

  readonly property font timeFont: ({
      family: Fonts.sans,
      pointSize: Styles.text_lg,
      weight: 600
    })

  readonly property font dateFont: ({
      family: Fonts.sans,
      pointSize: Styles.text_sm
    })

  FontMetrics {
    id: timeFontMetrics
    font: root.timeFont
  }

  FontMetrics {
    id: dateFontMetrics
    font: root.dateFont
  }

  RowLayout {
    id: mainLayout

    spacing: Styles.spacing_sm

    anchors {
      top: parent.top
      bottom: parent.bottom
      right: parent.right
      margins: root.padding
    }

    StyledGlowText {
      id: dateText
      text: Qt.formatDateTime(SystemTime.date, "dd/MM/yy")
      color: Colors.primary

      font: root.dateFont

      Layout.alignment: Qt.AlignTop
    }
    StyledGlowText {
      id: timeText
      text: Qt.formatDateTime(SystemTime.date, "hh:mm")
      color: Colors.primary

      font: root.timeFont

      Layout.alignment: Qt.AlignTop
    }
  }
}
