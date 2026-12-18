#pragma once

#include <QList>
#include <QObject>
#include <QtWaylandClient>

#include "hypr_toplevel_handle.h"
#include "qwayland-hyprland-toplevel-mapping-v1.h"

namespace ns::wayland::hyprland {
class HyprToplevelMappingManager
    : public QWaylandClientExtensionTemplate<HyprToplevelMappingManager>,
      public QtWayland::hyprland_toplevel_mapping_manager_v1 {
  Q_OBJECT

public:
  explicit HyprToplevelMappingManager(QObject *parent = nullptr);
  ~HyprToplevelMappingManager() override;

  // WARNING: Treat this object as temporary, do not keep references
  HyprToplevelWindowMapping *
  tryMap(::ext_foreign_toplevel_handle_v1 *handle, void *data,
         HyprToplevelWindowMapping::success_callback_t onSuccess,
         HyprToplevelWindowMapping::fail_callback_t    onFail);
};
} // namespace ns::wayland::hyprland
