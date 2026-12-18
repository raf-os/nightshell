pragma Singleton

import QtQuick

Item {
  id: root

  property alias sans: sansFont.name

  FontLoader {
    id: sansFont
    source: "qrc:/qt/qml/ns/plugins/Configs/fonts/Oxanium.ttf"
  }
}
