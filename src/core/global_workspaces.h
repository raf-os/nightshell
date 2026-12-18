#pragma once

#include <QList>
#include <QObject>
#include <QtQmlIntegration>

#include "workspace_model.h"

struct wl_output;

namespace ns {
namespace wayland::workspaces {
class WorkspaceHandle;
class WorkspaceManager;
} // namespace wayland::workspaces

class GlobalWorkspaceModel : public WorkspaceModel {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("Provided by ShellGlobal")

  Q_MOC_INCLUDE("workspace_handle.h")
  Q_MOC_INCLUDE("workspace_manager.h")

public:
  using manager_t = ns::wayland::workspaces::WorkspaceManager;
  using handle_t  = ns::wayland::workspaces::WorkspaceHandle;

  explicit GlobalWorkspaceModel(manager_t *manager, QObject *parent = nullptr);

signals:
  void atomicUpdate();

public slots:
  void screensChanged(const QList<ScreenInfo *> &screens);

private slots:
  void onAtomicUpdate();
  void onWorkspaceDestroyed();
  void onWorkspacesAdded(const QList<handle_t *> &workspaces);
  void onWorkspaceRemoved(handle_t *handle);
  void onWorkspaceScreensChanged();

private:
  manager_t           *m_manager = nullptr;
  QList<ScreenInfo *>  m_screens;
  QList<::wl_output *> m_pendingScreens;

  QList<WorkspaceInstance *> m_stagingWorkspaces;

  WorkspaceInstance *createWorkspace(handle_t *handle);
  void               assignScreensToWorkspace(WorkspaceInstance *instance);
  WorkspaceInstance *addWorkspace(handle_t *handle);
  void               iterateScreens(const QList<ScreenInfo *> &screens);
};
} // namespace ns
