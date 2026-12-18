#include "hypr_toplevel.h"

#include "hypr_toplevel_manager.h"
#include "hyprland.h"
#include "toplevel_handle.h"

namespace ns::wayland::hyprland {
QObject *HyprToplevel::toQObject() { return qobject_cast<QObject *>(this); }

void HyprToplevel::activate() {
  if (isValid()) {
    m_hyprland->activateToplevel(m_address);
  }
}

quint64 HyprToplevel::address() const { return m_address; }

ToplevelInstance *HyprToplevel::instance() { return m_instance; }

void HyprToplevel::setInitialProperties(
    Hyprland *hyprSingleton, HyprToplevelMappingManager *toplevelManager,
    ToplevelInstance *instance) {
  m_hyprland = hyprSingleton;
  m_manager  = toplevelManager;
  m_instance = instance;

  if (toplevelManager) {
    toplevelManager->tryMap(instance->waylandHandle()->object(), this,
                            &HyprToplevel::on_mapping_success,
                            &HyprToplevel::on_mapping_fail);
  }
}

bool HyprToplevel::isValid() const { return b_isValid.value(); }

bool HyprToplevel::fullscreen() const { return b_fullscreen.value(); }

void HyprToplevel::setFullscreen(bool value) { b_fullscreen = value; }

QString HyprToplevel::workspaceAddress() const {
  return b_workspaceAddress.value();
}

void HyprToplevel::setWorkspaceAddress(const QString &value) {
  b_workspaceAddress = value;
}

void HyprToplevel::on_mapping_fail(void *data) {
  auto self = static_cast<HyprToplevel *>(data);

  self->b_isValid = false;
}

void HyprToplevel::on_mapping_success(void *data, quint64 address) {
  auto self = static_cast<HyprToplevel *>(data);

  self->m_address = address;
  self->b_isValid = true;

  emit self->toplevelAddressed(self, address);
}

} // namespace ns::wayland::hyprland
