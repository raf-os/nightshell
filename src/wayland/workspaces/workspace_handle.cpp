#include "workspace_handle.h"

#include <span>

#include "ns_wayland_workspaces_debug.h"

namespace ns::wayland::workspaces {
WorkspaceHandle::WorkspaceHandle(CompositorData *compositorData)
    : m_compositorData(compositorData) {}

WorkspaceHandle::~WorkspaceHandle() = default;

CompositorSupport WorkspaceHandle::compositorId() const {
  return m_compositorData->current();
}

void WorkspaceHandle::requestActive() {
  if ((m_capabilities & WorkspaceCapabilities::Activate) !=
      WorkspaceCapabilities::Activate)
  {
    qCWarning(NS_LOG_WAYLAND_WORKSPACES)
        << "Unable to activate workspace: no activate capability.";
    return;
  }
  ext_workspace_handle_v1::activate();
  emit activateRequested();
}

QString WorkspaceHandle::id() const { return m_id; }

QString WorkspaceHandle::name() const { return m_name; }

WorkspaceState::Flags WorkspaceHandle::state() const { return m_state; }

WorkspaceCapabilities::Flags WorkspaceHandle::capabilities() const {
  return m_capabilities;
}

QList<uint32_t> WorkspaceHandle::coordinates() const { return m_coordinates; }

void WorkspaceHandle::ext_workspace_handle_v1_id(const QString &id) {
  m_id = id;
}

void WorkspaceHandle::ext_workspace_handle_v1_name(const QString &name) {
  m_name = name;
}

void WorkspaceHandle::ext_workspace_handle_v1_coordinates(
    wl_array *coordinates) {
  m_coordinates.clear();
  if (coordinates->size == 0) return;

  size_t item_n = coordinates->size / sizeof(uint32_t);

  std::span<const uint32_t> view{
      static_cast<const uint32_t *>(coordinates->data), item_n};

  for (auto coord : view) {
    m_coordinates.append(coord);
  }
}

void WorkspaceHandle::ext_workspace_handle_v1_state(uint32_t state) {
  m_state = static_cast<WorkspaceState::Flag>(state);
}

void WorkspaceHandle::ext_workspace_handle_v1_capabilities(
    uint32_t capabilities) {
  m_capabilities = static_cast<WorkspaceCapabilities::Flag>(capabilities);
}

void WorkspaceHandle::ext_workspace_handle_v1_removed() {
  emit destroying();

  deleteLater();
}

ICompositorSpecs *WorkspaceHandle::compositorSpecs() const {
  return m_compositorData->specs();
}

} // namespace ns::wayland::workspaces
