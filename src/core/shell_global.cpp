#include "shell_global.h"

#include <QUrlQuery>

#include "toplevel_manager.h"
#include "workspace_manager.h"

namespace ns {
static ShellGlobal *s_instance = nullptr;

ShellGlobal::ShellGlobal(const ShellGlobalDependencies &dependencies,
                         QStringView iconProviderPrefix, QGuiApplication *app,
                         QObject *parent)
    : QObject(parent), m_app(app), m_compositor(dependencies.compositorData),
      m_workspaceManager(dependencies.workspaceManager),
      m_toplevelManager(dependencies.toplevelManager),
      m_iconProviderPrefix(iconProviderPrefix) {
  if (s_instance) {
    qWarning() << "Attempted to create a ShellGlobal instance, yet one already "
                  "exists.";
    this->deleteLater();
    return;
  }

  s_instance = this;
  for (auto screen : app->screens()) {
    auto sInfo = new ScreenInfo(screen);
    QObject::connect(sInfo, &QObject::destroyed, this,
                     &ShellGlobal::onScreenDestroyed);
    m_screenMap.insert(screen, sInfo);
  }

  QObject::connect(app, &QGuiApplication::screenAdded, this,
                   &ShellGlobal::onScreenAdded);
  QObject::connect(app, &QGuiApplication::screenRemoved, this,
                   &ShellGlobal::onScreenRemoved);

  if (m_workspaceManager) {
    m_workspaces = new GlobalWorkspaceModel(m_workspaceManager, this);
    m_workspaces->screensChanged(screens());

    QObject::connect(this, &ShellGlobal::screensChanged, m_workspaces,
                     [this] { m_workspaces->screensChanged(this->screens()); });
  }

  if (m_toplevelManager) {
    m_toplevels =
        new GlobalToplevelModel(m_toplevelManager, m_compositor, this);
  }
}

ShellGlobal::~ShellGlobal() { s_instance = nullptr; }

ShellGlobal *ShellGlobal::instance() { return s_instance; }

QString ShellGlobal::urlForSystemIcon(const QString &iconName,
                                      const QString &fallback,
                                      const QString &iconPath) const {
  auto url =
      QString("image://%1/qt/%2").arg(m_iconProviderPrefix).arg(iconName);
  QUrlQuery query;
  if (!fallback.isEmpty()) {
    query.addQueryItem(QStringLiteral("fallback"), fallback);
  }
  if (!iconPath.isEmpty()) {
    query.addQueryItem(QStringLiteral("path"), iconPath);
  }

  if (!query.isEmpty()) {
    url.append('?' + query.query());
  }

  return url;
}

QString ShellGlobal::urlForShellIcon(const QString &iconName) const {
  return QString("image://%1/ns/%2").arg(m_iconProviderPrefix).arg(iconName);
}

QList<ScreenInfo *> ShellGlobal::screens() const {
  return m_screenMap.values();
}

ns::wayland::CompositorData *ShellGlobal::compositor() { return m_compositor; }

ns::wayland::CompositorSupport ShellGlobal::compositorId() const {
  return m_compositor->current();
}

GlobalWorkspaceModel *ShellGlobal::globalWorkspaces() { return m_workspaces; }

GlobalToplevelModel *ShellGlobal::globalToplevels() { return m_toplevels; }

bool ShellGlobal::canShowRecentToplevel() const {
  return m_compositor->hasSupportFor(
      wayland::CompositorFeatureSupport::ToplevelFocusNotify);
}

bool ShellGlobal::canMapToplevelToWorkspace() const {
  return m_compositor->hasSupportFor(
      wayland::CompositorFeatureSupport::MapToplevelToWorkspace);
}

ns::wayland::workspaces::WorkspaceManager *ShellGlobal::workspaceManager() {
  if (!m_workspaceManager) {
    m_workspaceManager =
        new ns::wayland::workspaces::WorkspaceManager(m_compositor, this);
  }
  return m_workspaceManager;
}

ns::wayland::toplevels::ToplevelManager *ShellGlobal::toplevelManager() {
  if (!m_toplevelManager) {
    m_toplevelManager =
        new ns::wayland::toplevels::ToplevelManager(m_compositor, this);
  }
  return m_toplevelManager;
}

void ShellGlobal::onScreenAdded(QScreen *screen) {
  if (!screen) return;

  if (!m_screenMap.contains(screen)) {
    auto sInfo = new ScreenInfo(screen);
    m_screenMap.insert(screen, sInfo);
    QObject::connect(sInfo, &QObject::destroyed, this,
                     &ShellGlobal::onScreenDestroyed);

    emit screensChanged();
  }
}

void ShellGlobal::onScreenRemoved(QScreen *screen) {
  auto it = m_screenMap.find(screen);
  if (it == m_screenMap.end()) return;

  auto sInfo = it.value();
  QObject::disconnect(sInfo, &QObject::destroyed, this,
                      &ShellGlobal::onScreenDestroyed);
  m_screenMap.erase(it);

  emit screensChanged();
}

void ShellGlobal::onScreenDestroyed() {
  auto screen = static_cast<ScreenInfo *>(sender());

  if (screen) onScreenRemoved(screen->screen());
}
} // namespace ns
