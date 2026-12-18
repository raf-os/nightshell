#include "screen_info.h"

#include <QtGui/qpa/qplatformscreen.h>
#include <QtLogging>
#include <QtWaylandClient/private/qwaylandscreen_p.h>
#include <QtWaylandClient>

namespace ns {
ScreenInfo::ScreenInfo(QScreen *screen) : QObject(screen), m_screen(screen) {}

ScreenInfo::~ScreenInfo() = default;

QString ScreenInfo::name() const { return m_screen->name(); }

QString ScreenInfo::model() const { return m_screen->model(); }

QString ScreenInfo::serial() const { return m_screen->serialNumber(); }

QScreen *ScreenInfo::screen() { return m_screen; }

bool ScreenInfo::hasData() const { return m_data.get() != nullptr; }

QObject *ScreenInfo::data() { return m_data.get(); }

void *ScreenInfo::handle() const {
  auto wlDisp =
      dynamic_cast<QtWaylandClient::QWaylandScreen *>(m_screen->handle());

  if (!wlDisp) {
    qFatal() << "Unable to dynamic cast QScreen to QWaylandScreen. Is this "
                "program running outside of a wayland session?";
  }
  return wlDisp->output();
}

void ScreenInfo::attachWorkspace(WorkspaceInstance *workspace) {
  m_workspaces.addWorkspace(workspace);
}

void ScreenInfo::detachWorkspace(WorkspaceInstance *workspace) {
  m_workspaces.removeWorkspace(workspace);
}

WorkspaceModel *ScreenInfo::workspaces() { return &m_workspaces; }

} // namespace ns
