#pragma once

#include <QObject>
#include <QProperty>
#include <QtQmlIntegration>

namespace ns::services {
class Gamemode : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Gamemode)
  QML_SINGLETON
  QML_UNCREATABLE("Must be provided by C++")

  Q_PROPERTY(bool active READ default WRITE default NOTIFY activeChanged
                 BINDABLE bindableActive)

public:
  explicit Gamemode(QObject *parent = nullptr);

  [[nodiscard]] QBindable<bool> bindableActive();
  Q_INVOKABLE void              toggleActive();

signals:
  void activeChanged();

private:
  Q_OBJECT_BINDABLE_PROPERTY(Gamemode, bool, b_active, &Gamemode::activeChanged)
};
} // namespace ns::services
