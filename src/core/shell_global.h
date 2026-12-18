#pragma once

#include <QGuiApplication>
#include <QJSEngine>
#include <QList>
#include <QMap>
#include <QObject>
#include <QQmlEngine>
#include <QScreen>
#include <QStringView>
#include <QtQmlIntegration>

#include "compositor_support.h"
#include "global_workspaces.h"
#include "screen_info.h"
#include "toplevel_model.h"

namespace ns::wayland {
namespace workspaces {
class WorkspaceManager;
}

namespace toplevels {
class ToplevelManager;
}
} // namespace ns::wayland

namespace ns {
namespace WlCompositorQML {
Q_NAMESPACE
QML_NAMED_ELEMENT(WlCompositor)
QML_FOREIGN_NAMESPACE(ns::wayland::Compositor)
}; // namespace WlCompositorQML

struct ShellGlobalDependencies {
  ns::wayland::CompositorData               *compositorData   = nullptr;
  ns::wayland::workspaces::WorkspaceManager *workspaceManager = nullptr;
  ns::wayland::toplevels::ToplevelManager   *toplevelManager  = nullptr;
};

class ShellGlobal : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Must be provided by C++")

  Q_PROPERTY(QList<ns::ScreenInfo *> screens READ screens NOTIFY screensChanged)
  Q_PROPERTY(
      ns::wayland::Compositor::Enum compositor READ compositorId CONSTANT)
  Q_PROPERTY(
      ns::GlobalWorkspaceModel *workspaces READ globalWorkspaces CONSTANT)
  Q_PROPERTY(ns::GlobalToplevelModel *toplevels READ globalToplevels CONSTANT)

  Q_PROPERTY(bool canShowRecentToplevel READ canShowRecentToplevel CONSTANT)
  Q_PROPERTY(
      bool canMapToplevelToWorkspace READ canMapToplevelToWorkspace CONSTANT)

public:
  explicit ShellGlobal(const ShellGlobalDependencies &dependencies,
                       QStringView iconProviderPrefix, QGuiApplication *app,
                       QObject *parent = nullptr);
  ~ShellGlobal() override;
  Q_DISABLE_COPY_MOVE(ShellGlobal)

  static ShellGlobal *instance();

  [[nodiscard]] Q_INVOKABLE QString
  urlForSystemIcon(const QString &iconName, const QString &fallback = {},
                   const QString &iconPath = {}) const;
  [[nodiscard]] Q_INVOKABLE QString
  urlForShellIcon(const QString &iconName) const;

  [[nodiscard]] QList<ScreenInfo *>            screens() const;
  [[nodiscard]] ns::wayland::CompositorData   *compositor();
  [[nodiscard]] ns::wayland::CompositorSupport compositorId() const;

  GlobalWorkspaceModel *globalWorkspaces();
  GlobalToplevelModel  *globalToplevels();

  [[nodiscard]] bool canShowRecentToplevel() const;
  [[nodiscard]] bool canMapToplevelToWorkspace() const;

  ns::wayland::workspaces::WorkspaceManager *workspaceManager();
  ns::wayland::toplevels::ToplevelManager   *toplevelManager();

signals:
  void screensChanged();

private slots:
  void onScreenAdded(QScreen *screen);
  void onScreenRemoved(QScreen *screen);
  void onScreenDestroyed();

private:
  QGuiApplication *m_app;

  const QString m_iconProviderPrefix;

  GlobalWorkspaceModel *m_workspaces = nullptr;
  GlobalToplevelModel  *m_toplevels  = nullptr;

  QMap<QScreen *, ScreenInfo *> m_screenMap;
  ns::wayland::CompositorData  *m_compositor = nullptr;

  ns::wayland::workspaces::WorkspaceManager *m_workspaceManager = nullptr;
  ns::wayland::toplevels::ToplevelManager   *m_toplevelManager  = nullptr;
};
} // namespace ns
