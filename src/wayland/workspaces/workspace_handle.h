#pragma once

#include <cstdint>

#include <QList>
#include <QObject>
#include <QProperty>
#include <QtQmlIntegration>

#include "compositor_support.h"
#include "qwayland-ext-workspace-v1.h"
#include "workspace_enums.h"

namespace ns::wayland::toplevels {
class ToplevelHandle;
}

namespace ns::wayland::workspaces {

class WorkspaceHandle : public QObject,
                        public QtWayland::ext_workspace_handle_v1 {
  Q_OBJECT

public:
  explicit WorkspaceHandle(CompositorData *compositorData);
  ~WorkspaceHandle() override;

  [[nodiscard]] CompositorSupport compositorId() const;
  void                            requestActive();

  [[nodiscard]] QString                      id() const;
  [[nodiscard]] QString                      name() const;
  [[nodiscard]] WorkspaceState::Flags        state() const;
  [[nodiscard]] WorkspaceCapabilities::Flags capabilities() const;
  [[nodiscard]] QList<uint32_t>              coordinates() const;

  void ext_workspace_handle_v1_id(const QString &id) override;
  void ext_workspace_handle_v1_name(const QString &name) override;
  void ext_workspace_handle_v1_coordinates(wl_array *coordinates) override;
  void ext_workspace_handle_v1_state(uint32_t state) override;
  void ext_workspace_handle_v1_capabilities(uint32_t capabilities) override;
  void ext_workspace_handle_v1_removed() override;

  [[nodiscard]] ICompositorSpecs *compositorSpecs() const;

signals:
  void activateRequested();
  void destroying();

private:
  CompositorData *m_compositorData;

  QString                      m_id;
  QString                      m_name;
  WorkspaceState::Flags        m_state        = WorkspaceState::None;
  WorkspaceCapabilities::Flags m_capabilities = WorkspaceCapabilities::None;
  QList<uint32_t>              m_coordinates;
};
} // namespace ns::wayland::workspaces
