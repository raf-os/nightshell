#include "wlr_toplevel_handle.h"

#include <QtWaylandClient/private/qwaylandclientextension_p.h>
#include <QtWaylandClient/private/qwaylandinputdevice_p.h>

namespace ns::wayland::wlr {
ToplevelHandle::ToplevelHandle(QObject *parent) : QObject(parent) {}

ToplevelHandle::ToplevelHandle(::zwlr_foreign_toplevel_handle_v1 *handle,
                               QObject                           *parent)
    : ToplevelHandle(parent) {
  init(handle);
}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_done() {
  emit atomicUpdate();
}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_closed() { deleteLater(); }

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_app_id(
    const QString &appId) {
  m_appId = appId;
}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_title(
    const QString &title) {
  m_title = title;
}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_state(
    wl_array *stateArray) {}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_output_enter(
    wl_output *output) {}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_output_leave(
    wl_output *output) {}

void ToplevelHandle::zwlr_foreign_toplevel_handle_v1_parent(
    ::zwlr_foreign_toplevel_handle_v1 *parent) {}

bool ToplevelHandle::ready() const { return m_ready; }

void ToplevelHandle::setReady(bool value) { m_ready = value; }

void ToplevelHandle::requestActivate() {
  auto *display = QtWaylandClient::QWaylandIntegration::instance()->display();
  auto *inputDevice = display->lastInputDevice();
  if (inputDevice == nullptr) return;
  QtWayland::zwlr_foreign_toplevel_handle_v1::activate(inputDevice->object());
}

void ToplevelHandle::requestClose() {
  QtWayland::zwlr_foreign_toplevel_handle_v1::close();
}

} // namespace ns::wayland::wlr
