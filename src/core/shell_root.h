#pragma once

#include <QList>
#include <QObject>
#include <QQmlListProperty>
#include <QtQmlIntegration>

namespace ns {
class ShellRoot : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(ShellRoot)

  Q_PROPERTY(QQmlListProperty<QObject> data READ data)
  Q_CLASSINFO("DefaultProperty", "data")

public:
  explicit ShellRoot(QObject *parent = nullptr);

  QQmlListProperty<QObject> data();

private:
  QList<QObject *> m_children;
};
} // namespace ns
