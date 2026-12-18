#pragma once

#include <QObject>
#include <QtWaylandClient>

#include "qwayland-ext-foreign-toplevel-list-v1.h"

namespace ns::wayland::toplevels {
class ToplevelHandle : public QObject,
                       public QtWayland::ext_foreign_toplevel_handle_v1 {
  Q_OBJECT

public:
  explicit ToplevelHandle(QObject *parent = nullptr);
  explicit ToplevelHandle(::ext_foreign_toplevel_handle_v1 *handle,
                          QObject                          *parent = nullptr);
  ~ToplevelHandle() override;

  [[nodiscard]] bool ready() const;
  void               setReady(bool value);

  [[nodiscard]] QString title() const;
  [[nodiscard]] QString appId() const;
  [[nodiscard]] QString identifier() const;

  void ext_foreign_toplevel_handle_v1_closed() override;
  void ext_foreign_toplevel_handle_v1_done() override;
  void ext_foreign_toplevel_handle_v1_title(const QString &title) override;
  void ext_foreign_toplevel_handle_v1_app_id(const QString &appId) override;
  void
  ext_foreign_toplevel_handle_v1_identifier(const QString &identifier) override;

signals:
  void atomicUpdate();
  void dataAttached();

private:
  bool m_ready = false;

  QString m_title;
  QString m_appId;
  QString m_identifier;
};
} // namespace ns::wayland::toplevels
