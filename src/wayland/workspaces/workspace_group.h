#pragma once

#include <QList>
#include <QObject>

#include "compositor_support.h"
#include "qwayland-ext-workspace-v1.h"
#include "workspace_enums.h"

namespace ns::wayland::workspaces {
class WorkspaceHandle;

class WorkspaceGroup : public QObject,
                       public QtWayland::ext_workspace_group_handle_v1 {
  Q_OBJECT

  Q_PROPERTY(ns::WorkspaceGroupCapabilities::Flags capabilities READ
                 capabilities NOTIFY capabilitiesChanged)

public:
  explicit WorkspaceGroup(CompositorData *compositorData);
  ~WorkspaceGroup() override;

  [[nodiscard]] QList<::wl_output *>               outputs() const;
  [[nodiscard]] QList<::ext_workspace_handle_v1 *> workspaces() const;

  [[nodiscard]] QList<WorkspaceHandle *> handles() const;
  void setHandles(const QList<WorkspaceHandle *> &handles);
  void clearHandles();

  [[nodiscard]] WorkspaceGroupCapabilities::Flags capabilities() const;
  void                                            createWorkspace();

  void
  ext_workspace_group_handle_v1_capabilities(uint32_t capabilities) override;
  void ext_workspace_group_handle_v1_output_enter(
      struct ::wl_output *output) override;
  void ext_workspace_group_handle_v1_output_leave(
      struct ::wl_output *output) override;
  void ext_workspace_group_handle_v1_workspace_enter(
      struct ::ext_workspace_handle_v1 *workspace) override;
  void ext_workspace_group_handle_v1_workspace_leave(
      struct ::ext_workspace_handle_v1 *workspace) override;
  void ext_workspace_group_handle_v1_removed() override;

signals:
  void outputsChanged();
  void outputEnter(::wl_output *output);
  void outputLeave(::wl_output *output);
  void workspaceEnter(::ext_workspace_handle_v1 *handle);
  void workspaceExit(::ext_workspace_handle_v1 *handle);
  void destroying();
  void capabilitiesChanged();

private:
  CompositorData                   *m_compositorData;
  WorkspaceGroupCapabilities::Flags m_capabilities;

  QList<::ext_workspace_handle_v1 *> m_workspaces;
  QList<::wl_output *>               m_outputs;

  QList<WorkspaceHandle *> m_handles;
};
} // namespace ns::wayland::workspaces
