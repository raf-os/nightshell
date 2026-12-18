#pragma once

#include <QList>
#include <QObject>
#include <QPointer>
#include <QtDBus/QDBusContext>
#include <QtDBus/QDBusServiceWatcher>
#include <QtTypes>

namespace ns::systemtray {
class StatusNotifierHost;

class StatusNotifierWatcher : public QObject, protected QDBusContext {
  Q_OBJECT

  Q_PROPERTY(qint32 ProtocolVersion READ protocolVersion)
  Q_PROPERTY(bool IsStatusNotifierHostRegistered READ isRegistered)
  Q_PROPERTY(QStringList RegisteredStatusNotifierItems READ registeredItems)

public:
  explicit StatusNotifierWatcher(QObject *parent = nullptr);

  [[nodiscard]] bool isRegistered() const;
  [[nodiscard]] bool isHostRegistered() const;

  [[nodiscard]] qint32 protocolVersion() const { return 0; }

  [[nodiscard]] QStringList registeredItems() const;

  void setStatusNotifierHost(StatusNotifierHost *host);

  // DBUS ADAPTOR
  void RegisterStatusNotifierHost(const QString &host);
  void RegisterStatusNotifierItem(const QString &item);
  // DBUS ADAPTOR

signals:
  // DBUS ADAPTOR
  void StatusNotifierHostRegistered();
  void StatusNotifierHostUnregistered();
  void StatusNotifierItemRegistered(const QString &service);
  void StatusNotifierItemUnregistered(const QString &service);
  // DBUS ADAPTOR

private slots:
  void onServiceUnregistered(const QString &service);

private:
  void    tryRegister();
  QString normalizeItemId(const QString &item);

  QPointer<StatusNotifierHost> m_statusNotifierHost = nullptr;

  bool                m_isRegistered = false;
  QDBusServiceWatcher m_serviceWatcher;
  QStringList         m_items;
  QStringList         m_hosts;
};
} // namespace ns::systemtray
