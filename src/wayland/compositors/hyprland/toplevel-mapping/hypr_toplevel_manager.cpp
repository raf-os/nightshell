#include "hypr_toplevel_manager.h"

namespace ns::wayland::hyprland {
HyprToplevelMappingManager::HyprToplevelMappingManager(QObject *parent)
    : QWaylandClientExtensionTemplate(1, parent) {
  if (!isInitialized()) {
    initialize();
  }
}

HyprToplevelMappingManager::~HyprToplevelMappingManager() = default;

HyprToplevelWindowMapping *HyprToplevelMappingManager::tryMap(
    ::ext_foreign_toplevel_handle_v1 *handle, void *data,
    HyprToplevelWindowMapping::success_callback_t onSuccess,
    HyprToplevelWindowMapping::fail_callback_t    onFail) {
  auto wlh    = get_window_for_toplevel(handle);
  auto mapper = new HyprToplevelWindowMapping(wlh, data, onSuccess, onFail);

  return mapper;
}

} // namespace ns::wayland::hyprland
