#pragma once

#include <QList>
#include <QObject>
#include <QtWaylandClient>

#include "qwayland-wlr-foreign-toplevel-management-unstable-v1.h"

namespace ns::wayland::wlr {
class ToplevelHandle;

class ToplevelManager : public QWaylandClientExtensionTemplate<ToplevelManager>,
                        public QtWayland::zwlr_foreign_toplevel_manager_v1 {
  Q_OBJECT

public:
  explicit ToplevelManager(QObject *parent = nullptr);

  [[nodiscard]] QList<ToplevelHandle *> toplevels() const;

  void zwlr_foreign_toplevel_manager_v1_toplevel(
      ::zwlr_foreign_toplevel_handle_v1 *handle) override;
  void zwlr_foreign_toplevel_manager_v1_finished() override;

signals:
  void toplevelCreated(ToplevelHandle *handle);
  void toplevelDestroyed(ToplevelHandle *handle);

private slots:
  void onToplevelDestroyed();
  void onAtomicUpdate();

private:
  QList<ToplevelHandle *> m_stagingToplevels;
  QList<ToplevelHandle *> m_readyToplevels;
};
} // namespace ns::wayland::wlr
