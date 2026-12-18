pragma ComponentBehavior: Bound

import ns.components

import ns.plugins.Components
import ns.plugins.Core
import ns.plugins.Configs

import QtQuick
import QtQuick.Effects

SMouseArea {
  id: root

  required property int size
  required property Workspace modelData

  readonly property bool isActive: modelData.isActive
  readonly property bool isUrgent: modelData.isUrgent

  enabled: modelData.canActivate
  visible: !modelData.hidden
  hoverEnabled: true

  readonly property int animDuration: 300

  implicitWidth: size
  implicitHeight: size

  onClicked: {
    root.modelData.activate();
  }

  SimpleGlowBg {
    id: bgGlow

    anchors.fill: bgRect
    color: root.isUrgent ? Colors.accent : Colors.secondary

    opacity: (root.isActive || root.isUrgent) ? 1 : 0

    Behavior on opacity {
      PropertyAnimation {
        duration: 250
        easing.type: Easing.InQuad
      }
    }
  }

  ChamferRect {
    id: bgRect

    anchors.fill: parent
    color: Colors.primaryContent
    bottomRightChamfer: 4

    borderWidth: 1
    borderColor: Colors.primaryMuted

    states: [
      State {
        name: "urgent"
        when: root.isUrgent
        PropertyChanges {
          bgRect.color: Colors.accent
          bgRect.borderColor: Colors.accent
        }
      },
      State {
        name: "active"
        when: root.isActive
        PropertyChanges {
          bgRect.color: Colors.secondaryContent
          bgRect.borderColor: Colors.secondary
        }
      },
      State {
        name: "hover"
        when: root.containsMouse && root.enabled
        PropertyChanges {
          bgRect.color: Colors.primaryMuted
          bgRect.borderColor: Colors.primary
        }
      },
      State {
        name: ""
        PropertyChanges {
          bgRect.color: Colors.primaryContent
          bgRect.borderColor: Colors.primaryMuted
        }
      }
    ]

    transitions: [
      Transition {
        to: "urgent"
        SequentialAnimation {
          loops: Animation.Infinite

          ColorAnimation {
            from: Colors.accent
            to: Colors.accentContent
            duration: 1250
            easing.type: Easing.InQuad
          }
          ColorAnimation {
            from: Colors.accentContent
            to: Colors.accent
            duration: 1250
            easing.type: Easing.OutQuart
          }
        }
      },
      Transition {
        ColorAnimation {
          duration: root.animDuration
          easing.type: Easing.OutCubic
        }
      }
    ]
  }

  Loader {
    anchors.centerIn: parent
    active: ShellGlobal.canMapToplevelToWorkspace
    sourceComponent: ShellIcon {
      icon: (root.modelData.toplevels.size < 2) ? "window" : "window_multiple"
      visible: root.modelData.toplevels.size > 0
      size: 18

      layer.enabled: true
      layer.effect: MultiEffect {
        colorization: 1
        colorizationColor: root.isUrgent ? Colors.accentContent : root.isActive ? Colors.secondary : Colors.primary
      }
    }
  }
}
