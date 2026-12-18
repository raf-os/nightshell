#pragma once

#include <QObject>
#include <QString>
#include <QtQmlIntegration>

namespace ns::utils {
class SystemInfo : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Must be created by C++")

  Q_PROPERTY(QString name READ name CONSTANT)
  Q_PROPERTY(QString id READ id CONSTANT)
  Q_PROPERTY(QString iconName READ iconName CONSTANT)

public:
  explicit SystemInfo(QObject *parent = nullptr);

  [[nodiscard]] QString name() const;
  [[nodiscard]] QString id() const;
  [[nodiscard]] QString iconName() const;

  QString m_name;
  QString m_id;
  QString m_iconName;
};
} // namespace ns::utils
