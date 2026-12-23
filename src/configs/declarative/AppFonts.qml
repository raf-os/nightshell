pragma Singleton

import ns.plugins.Configs
import QtQuick

Item {
  id: root

  readonly property string resourcePrefix: "qrc:/qt/qml/ns/plugins/Configs/fonts"

  readonly property string sans: {
    if (Config.appearance.fonts.sans !== "") {
      return Config.appearance.fonts.sans;
    } else {
      return sansFont.name;
    }
  }

  FontLoader {
    id: sansFont
    source: `${root.resourcePrefix}/Oxanium.ttf`
  }
}
