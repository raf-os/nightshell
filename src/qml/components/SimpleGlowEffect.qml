import QtQuick
import QtQuick.Effects

WrappedMultiEffect {
  id: root

  property color color

  property bool active: true

  colorization: 1
  colorizationColor: color
  shadowEnabled: shouldEnable && active
  shadowColor: color
  blurMax: 8
  blurMultiplier: 1
}
