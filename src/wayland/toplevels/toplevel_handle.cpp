#include "toplevel_handle.h"

#include "ns_wayland_toplevels_debug.h"

namespace ns::wayland::toplevels {
ToplevelHandle::ToplevelHandle(QObject *parent) : QObject(parent) {}

ToplevelHandle::ToplevelHandle(::ext_foreign_toplevel_handle_v1 *handle,
                               QObject                          *parent)
    : ToplevelHandle(parent) {
  if (!isInitialized()) init(handle);
}

ToplevelHandle::~ToplevelHandle() = default;

bool ToplevelHandle::ready() const { return m_ready; }

void ToplevelHandle::setReady(bool value) { m_ready = value; }

QString ToplevelHandle::title() const { return m_title; }

QString ToplevelHandle::appId() const { return m_appId; }

QString ToplevelHandle::identifier() const { return m_identifier; }

void ToplevelHandle::ext_foreign_toplevel_handle_v1_closed() { deleteLater(); }

void ToplevelHandle::ext_foreign_toplevel_handle_v1_done() {
  emit atomicUpdate();
}

void ToplevelHandle::ext_foreign_toplevel_handle_v1_title(
    const QString &title) {
  m_title = title;
}

void ToplevelHandle::ext_foreign_toplevel_handle_v1_app_id(
    const QString &appId) {
  m_appId = appId;
}

void ToplevelHandle::ext_foreign_toplevel_handle_v1_identifier(
    const QString &identifier) {
  m_identifier = identifier;
}

} // namespace ns::wayland::toplevels
