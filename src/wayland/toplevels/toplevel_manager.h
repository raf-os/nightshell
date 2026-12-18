#pragma once

#include <QList>
#include <QMap>
#include <QObject>
#include <QString>
#include <QtWaylandClient>

#include "compositor_support.h"
#include "qwayland-ext-foreign-toplevel-list-v1.h"

namespace ns::wayland::toplevels {
class ToplevelHandle;

class ToplevelManager : public QWaylandClientExtensionTemplate<ToplevelManager>,
                        public QtWayland::ext_foreign_toplevel_list_v1 {
  Q_OBJECT

public:
  explicit ToplevelManager(CompositorData *compositorData,
                           QObject        *parent = nullptr);

  void startup();

  void ext_foreign_toplevel_list_v1_toplevel(
      ::ext_foreign_toplevel_handle_v1 *handle) override;
  void ext_foreign_toplevel_list_v1_finished() override;

  [[nodiscard]] QMap<QString, ToplevelHandle *> toplevels() const;

signals:
  void toplevelCreated(ToplevelHandle *toplevel);
  void toplevelDestroyed(ToplevelHandle *toplevel);
  void toplevelUpdated(ToplevelHandle *toplevel);
  void toplevelsCleared();

private slots:
  void onToplevelDestroyed();
  void onToplevelAtomicUpdate();

private:
  CompositorData                 *m_compositor;
  QList<ToplevelHandle *>         m_stagingToplevels;
  QMap<QString, ToplevelHandle *> m_readyToplevels;
};
} // namespace ns::wayland::toplevels
