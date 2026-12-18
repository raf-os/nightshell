#pragma once

#include <memory>

#include <QObject>
#include <QProperty>
#include <QtQmlIntegration>

#include "itoplevel_interface.h"

namespace ns::wayland::toplevels {
class ToplevelHandle;
}; // namespace ns::wayland::toplevels

namespace ns {
class ToplevelInstance : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")

  Q_MOC_INCLUDE("toplevel_handle.h")

  Q_PROPERTY(QString identifier READ identifier CONSTANT)
  Q_PROPERTY(bool hasInterface READ hasData NOTIFY dataAttached)
  Q_PROPERTY(
      QString title READ default NOTIFY titleChanged BINDABLE bindableTitle)
  Q_PROPERTY(
      QString appId READ default NOTIFY appIdChanged BINDABLE bindableAppId)

public:
  using handle_t = wayland::toplevels::ToplevelHandle;

  explicit ToplevelInstance(handle_t *handle, QObject *parent = nullptr);

  [[nodiscard]] handle_t *waylandHandle();

  [[nodiscard]] QString            identifier() const;
  [[nodiscard]] QBindable<QString> bindableTitle() const;
  [[nodiscard]] QBindable<QString> bindableAppId() const;

  Q_INVOKABLE void activate();

  [[nodiscard]] bool hasData() const;

  template <typename T>
    requires std::is_base_of_v<IToplevelInterface, T>
  T *getData() {
    if (!m_interface) {
      m_interface = std::make_unique<T>();
      emit dataAttached();
    }
    T *cast = qobject_cast<T *>(m_interface->toQObject());
    if (!cast) return nullptr;
    return cast;
  }

public slots:
  void onAtomicUpdate();

signals:
  void dataAttached();
  void titleChanged();
  void appIdChanged();
  void focused();

private:
  handle_t                           *m_handle;
  QString                             m_identifier;
  std::unique_ptr<IToplevelInterface> m_interface = nullptr;

  Q_OBJECT_BINDABLE_PROPERTY(ToplevelInstance, QString, b_title,
                             &ToplevelInstance::titleChanged)
  Q_OBJECT_BINDABLE_PROPERTY(ToplevelInstance, QString, b_appId,
                             &ToplevelInstance::appIdChanged)
};
} // namespace ns
