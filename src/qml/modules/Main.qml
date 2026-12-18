pragma ComponentBehavior: Bound

import ns.modules.bar as BAR
import ns.utils as UTILS

import QtQuick
import QtQuick.Window

import ns.plugins.Core
import ns.plugins.Wayland

ScreenObjectRepeater {
  id: root

  screens: ShellGlobal.screens

  Window {
    id: bwin

    required property ShellScreen modelData

    visible: true
    color: "transparent"

    LayerWindow.wlrNamespace: `nightshell_taskbar_${bwin.modelData.name}`
    LayerWindow.exclusionZone: 0
    LayerWindow.layer: WlrLayer.Top
    LayerWindow.anchors: LayerAnchor.Top | LayerAnchor.Left | LayerAnchor.Right | LayerAnchor.Bottom
    LayerWindow.screen: modelData.screen
    LayerWindow.keyboardInteractivity: KeyboardInteractivity.None

    WindowMask.mask: PanelMask {
      x: 0
      y: 0
      width: bwin.width
      height: bwin.height

      WindowMask {
        x: barComponent.x
        y: barComponent.y
        width: barComponent.width
        height: barComponent.implicitHeight

        method: WindowMask.Not
      }
    }

    UTILS.InstanceContext {
      id: instanceContext

      bar: barComponent
      screen: bwin.modelData
    }

    BAR.Bar {
      id: barComponent
      context: instanceContext

      anchors {
        left: parent.left
        top: parent.top
        right: parent.right
      }
    }
  }
}
