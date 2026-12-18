#pragma once

#include <QObject>
#include <QtTypes>
#include <QtWaylandClient>

#include "qwayland-hyprland-toplevel-mapping-v1.h"

namespace ns::wayland::hyprland {
class HyprToplevelWindowMapping
    : public QtWayland::hyprland_toplevel_window_mapping_handle_v1 {
public:
  using success_callback_t = void (*)(void *, quint64);
  using fail_callback_t    = void (*)(void *);

  explicit HyprToplevelWindowMapping(
      ::hyprland_toplevel_window_mapping_handle_v1 *handle, void *data,
      success_callback_t on_success_callback, fail_callback_t on_fail_callback);
  ~HyprToplevelWindowMapping() override = default;
  Q_DISABLE_COPY_MOVE(HyprToplevelWindowMapping)

  void hyprland_toplevel_window_mapping_handle_v1_window_address(
      quint32 address_hi, quint32 address_lo) override;
  void hyprland_toplevel_window_mapping_handle_v1_failed() override;

private:
  success_callback_t success_callback = nullptr;
  fail_callback_t    fail_callback    = nullptr;

  void *m_data = nullptr;
};
} // namespace ns::wayland::hyprland
