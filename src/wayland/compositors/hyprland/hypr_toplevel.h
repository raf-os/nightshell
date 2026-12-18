#pragma once
#include <QObject>
#include <QProperty>
#include <QtTypes>

#include "itoplevel_interface.h"
#include "toplevel_instance.h"
#include "wayland-ext-foreign-toplevel-list-v1-client-protocol.h"

namespace ns::wayland::toplevels {
class ToplevelHandle;
}

namespace ns::wayland::hyprland {
class Hyprland;
class HyprToplevelMappingManager;

class HyprToplevel : public QObject, public IToplevelInterface {
  Q_OBJECT
  Q_INTERFACES(ns::IToplevelInterface)

  Q_MOC_INCLUDE("toplevel_handle.h")

  Q_PROPERTY(bool isValid READ isValid NOTIFY isValidChanged)
  Q_PROPERTY(bool fullscreen READ fullscreen NOTIFY fullscreenChanged)
  Q_PROPERTY(QString workspaceAddress READ workspaceAddress NOTIFY
                 workspaceAddressChanged)

public:
  ~HyprToplevel() override = default;

  QObject *toQObject() override;
  void     activate() override;

  [[nodiscard]] quint64 address() const;

  ToplevelInstance *instance();

  void setInitialProperties(Hyprland                   *hyprSingleton,
                            HyprToplevelMappingManager *toplevelManager,
                            ToplevelInstance           *instance);

  bool isValid() const;

  [[nodiscard]] bool fullscreen() const;
  void               setFullscreen(bool value);

  [[nodiscard]] QString workspaceAddress() const;
  void                  setWorkspaceAddress(const QString &value);

  static void on_mapping_success(void *data, quint64 address);
  static void on_mapping_fail(void *data);

signals:
  void toplevelAddressed(HyprToplevel *self, quint64 address);
  void isValidChanged();
  void fullscreenChanged();
  void workspaceAddressChanged();

private:
  quint64                     m_address  = 0;
  Hyprland                   *m_hyprland = nullptr;
  HyprToplevelMappingManager *m_manager  = nullptr;
  ToplevelInstance           *m_instance = nullptr;

  Q_OBJECT_BINDABLE_PROPERTY(HyprToplevel, bool, b_isValid,
                             &HyprToplevel::isValidChanged)

  Q_OBJECT_BINDABLE_PROPERTY(HyprToplevel, bool, b_fullscreen,
                             &HyprToplevel::fullscreenChanged)
  Q_OBJECT_BINDABLE_PROPERTY(HyprToplevel, QString, b_workspaceAddress,
                             &HyprToplevel::workspaceAddressChanged)
};
} // namespace ns::wayland::hyprland
