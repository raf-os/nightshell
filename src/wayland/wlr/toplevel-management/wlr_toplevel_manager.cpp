#include "wlr_toplevel_manager.h"

#include "wlr_toplevel_handle.h"

namespace ns::wayland::wlr {
ToplevelManager::ToplevelManager(QObject *parent)
    : QWaylandClientExtensionTemplate(1, parent) {}

QList<ToplevelHandle *> ToplevelManager::toplevels() const {
  return m_readyToplevels;
}

void ToplevelManager::zwlr_foreign_toplevel_manager_v1_toplevel(
    ::zwlr_foreign_toplevel_handle_v1 *handle) {
  auto _handle = new ToplevelHandle(handle, this);

  QObject::connect(_handle, &QObject::destroyed, this,
                   &ToplevelManager::onToplevelDestroyed);
  QObject::connect(_handle, &ToplevelHandle::atomicUpdate, this,
                   &ToplevelManager::onAtomicUpdate);
}

void ToplevelManager::zwlr_foreign_toplevel_manager_v1_finished() {}

void ToplevelManager::onToplevelDestroyed() {
  auto tl = static_cast<ToplevelHandle *>(sender());

  if (tl->ready()) {
    m_stagingToplevels.removeOne(tl);
  } else {
    m_readyToplevels.removeOne(tl);
    emit toplevelDestroyed(tl);
  }
}

void ToplevelManager::onAtomicUpdate() {
  auto tl = static_cast<ToplevelHandle *>(sender());

  if (!tl->ready()) {
    m_stagingToplevels.removeOne(tl);
    m_readyToplevels.append(tl);
    emit toplevelCreated(tl);
  }
}

} // namespace ns::wayland::wlr
