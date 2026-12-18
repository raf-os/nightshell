#pragma once

#include <QDateTime>
#include <QObject>
#include <QProperty>
#include <QTimer>
#include <QtQmlIntegration>

namespace ns::utils {
class SystemTime : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Provided by C++")

  Q_PROPERTY(QDateTime date READ date NOTIFY dateChanged)
  Q_PROPERTY(
      bool enabled READ default NOTIFY enabledChanged BINDABLE bindableEnabled)

public:
  explicit SystemTime(QObject *parent = nullptr);

  [[nodiscard]] QDateTime       date() const;
  [[nodiscard]] QBindable<bool> bindableEnabled() const;

signals:
  void dateChanged();
  void enabledChanged();

private slots:
  void onTimerTimeout();

private:
  Q_OBJECT_BINDABLE_PROPERTY_WITH_ARGS(SystemTime, bool, b_enabled, true,
                                       &SystemTime::enabledChanged)

  QTimer    m_timer;
  QDateTime m_currentTime;
  QDateTime m_targetTime;

  void update();
  void setTime(const QDateTime &target);
  void schedule(const QDateTime &target);
};
} // namespace ns::utils
