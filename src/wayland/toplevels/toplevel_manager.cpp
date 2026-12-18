#include "toplevel_manager.h"

#include "toplevel_handle.h"

namespace ns::wayland::toplevels {
ToplevelManager::ToplevelManager(CompositorData *compositorData,
                                 QObject        *parent)
    : QWaylandClientExtensionTemplate(1, parent), m_compositor(compositorData) {
}

void ToplevelManager::startup() {
  if (!isInitialized()) {
    initialize();
  }
}

void ToplevelManager::ext_foreign_toplevel_list_v1_toplevel(
    ::ext_foreign_toplevel_handle_v1 *handle) {
  auto _handle = new ToplevelHandle(handle, this);

  QObject::connect(_handle, &QObject::destroyed, this,
                   &ToplevelManager::onToplevelDestroyed);
  QObject::connect(_handle, &ToplevelHandle::atomicUpdate, this,
                   &ToplevelManager::onToplevelAtomicUpdate);

  m_stagingToplevels.append(_handle);
}

void ToplevelManager::ext_foreign_toplevel_list_v1_finished() {
  for (auto &t : m_stagingToplevels) {
    t->deleteLater();
  }
  m_stagingToplevels.clear();
  for (auto &t : m_readyToplevels) {
    t->deleteLater();
  }
  m_readyToplevels.clear();
  emit toplevelsCleared();
}

QMap<QString, ToplevelHandle *> ToplevelManager::toplevels() const {
  return m_readyToplevels;
}

void ToplevelManager::onToplevelDestroyed() {
  auto tl = static_cast<ToplevelHandle *>(sender());

  if (tl->ready()) {
    m_readyToplevels.remove(tl->identifier());
    emit toplevelDestroyed(tl);
  } else {
    m_stagingToplevels.removeOne(tl);
  }
}

void ToplevelManager::onToplevelAtomicUpdate() {
  auto tl = static_cast<ToplevelHandle *>(sender());

  if (!tl->ready()) {
    m_stagingToplevels.removeOne(tl);
    tl->setReady(true);
    m_readyToplevels.insert(tl->identifier(), tl);

    emit toplevelCreated(tl);
  } else {
    emit toplevelUpdated(tl);
  }
}

} // namespace ns::wayland::toplevels
