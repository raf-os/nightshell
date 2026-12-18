#pragma once

#include <QObject>
#include <QtWaylandClient>

#include "qwayland-wlr-foreign-toplevel-management-unstable-v1.h"

namespace ns::wayland::wlr {
class ToplevelHandle : public QObject,
                       public QtWayland::zwlr_foreign_toplevel_handle_v1 {
  Q_OBJECT

public:
  explicit ToplevelHandle(QObject *parent = nullptr);
  explicit ToplevelHandle(::zwlr_foreign_toplevel_handle_v1 *handle,
                          QObject                           *parent = nullptr);

  void zwlr_foreign_toplevel_handle_v1_done() override;
  void zwlr_foreign_toplevel_handle_v1_closed() override;
  void zwlr_foreign_toplevel_handle_v1_app_id(const QString &appId) override;
  void zwlr_foreign_toplevel_handle_v1_title(const QString &title) override;
  void zwlr_foreign_toplevel_handle_v1_state(wl_array *stateArray) override;
  void zwlr_foreign_toplevel_handle_v1_output_enter(wl_output *output) override;
  void zwlr_foreign_toplevel_handle_v1_output_leave(wl_output *output) override;
  void zwlr_foreign_toplevel_handle_v1_parent(
      ::zwlr_foreign_toplevel_handle_v1 *parent) override;

  [[nodiscard]] bool ready() const;
  void               setReady(bool value);

  void requestActivate();
  void requestClose();

signals:
  void atomicUpdate();

private:
  bool m_ready = false;

  QString m_appId;
  QString m_title;
};
} // namespace ns::wayland::wlr
