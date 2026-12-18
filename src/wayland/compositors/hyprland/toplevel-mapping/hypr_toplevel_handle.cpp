#include "hypr_toplevel_handle.h"

namespace ns::wayland::hyprland {
HyprToplevelWindowMapping::HyprToplevelWindowMapping(
    ::hyprland_toplevel_window_mapping_handle_v1 *handle, void *data,
    success_callback_t on_success_callback, fail_callback_t on_fail_callback)
    : success_callback(on_success_callback), fail_callback(on_fail_callback),
      m_data(data) {
  if (!isInitialized()) init(handle);
}

void HyprToplevelWindowMapping::
    hyprland_toplevel_window_mapping_handle_v1_window_address(
        quint32 address_hi, quint32 address_lo) {
  quint64 address =
      static_cast<quint64>(address_hi) << 32 | static_cast<quint64>(address_lo);
  if (success_callback) {
    success_callback(m_data, address);
  }
  delete this;
}

void HyprToplevelWindowMapping::
    hyprland_toplevel_window_mapping_handle_v1_failed() {
  if (fail_callback) {
    fail_callback(m_data);
  }
  delete this;
}

} // namespace ns::wayland::hyprland
