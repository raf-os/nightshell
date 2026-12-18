#include "toplevel_instance.h"

#include <QScopedPropertyUpdateGroup>

#include "toplevel_handle.h"

namespace ns {
ToplevelInstance::ToplevelInstance(ToplevelInstance::handle_t *handle,
                                   QObject                    *parent)
    : QObject(parent), m_handle(handle) {
  QObject::connect(handle, &handle_t::atomicUpdate, this,
                   &ToplevelInstance::onAtomicUpdate);

  m_identifier = m_handle->identifier();
}

ToplevelInstance::handle_t *ToplevelInstance::waylandHandle() {
  return m_handle;
}

QString ToplevelInstance::identifier() const { return m_identifier; }

QBindable<QString> ToplevelInstance::bindableTitle() const { return &b_title; }

QBindable<QString> ToplevelInstance::bindableAppId() const { return &b_appId; }

void ToplevelInstance::activate() {
  if (!hasData()) {
    return;
  }

  m_interface->activate();
  emit focused();
}

bool ToplevelInstance::hasData() const { return m_interface.get() != nullptr; }

void ToplevelInstance::onAtomicUpdate() {
  QScopedPropertyUpdateGroup scope;

  b_title = m_handle->title();
  b_appId = m_handle->appId();
}
} // namespace ns
