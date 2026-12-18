#pragma once

#include <QList>
#include <QObject>
#include <QtWaylandClient>

#include "qwayland-ext-workspace-v1.h"
#include "wayland-ext-workspace-v1-client-protocol.h"
#include "workspace_handle.h"

namespace ns::wayland::workspaces {
class WorkspaceHandle;
class WorkspaceGroup;

class WorkspaceManager
    : public QWaylandClientExtensionTemplate<WorkspaceManager>,
      public QtWayland::ext_workspace_manager_v1 {
  Q_OBJECT

public:
  explicit WorkspaceManager(CompositorData *compositorData,
                            QObject        *parent = nullptr);

  void startup();

  [[nodiscard]] QList<WorkspaceHandle *> workspaces() const;
  [[nodiscard]] QList<WorkspaceGroup *>  groups() const;
  [[nodiscard]] qsizetype                workspaceCount() const;

  void ext_workspace_manager_v1_workspace(
      ::ext_workspace_handle_v1 *handle) override;
  void ext_workspace_manager_v1_workspace_group(
      ::ext_workspace_group_handle_v1 *handle) override;
  void ext_workspace_manager_v1_done() override;
  void ext_workspace_manager_v1_finished() override;

signals:
  void workspacesAdded(const QList<WorkspaceHandle *> &newWorkspaces);
  void workspaceRemoved(WorkspaceHandle *workspace);
  void workspacesCleared();
  void atomicUpdate();

private slots:
  void onWorkspaceActivateRequested();
  void onWorkspaceDestroyed();
  void onWorkspaceGroupDestroyed();

private:
  CompositorData *m_compositorData;

  QList<WorkspaceGroup *>  m_groups;
  QList<WorkspaceHandle *> m_stagingWorkspaces;
  // Workspaces indexed by their IDs
  QList<WorkspaceHandle *> m_readyWorkspaces;
};
} // namespace ns::wayland::workspaces
