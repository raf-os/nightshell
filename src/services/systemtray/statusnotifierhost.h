#pragma once

#include <QHash>
#include <QList>
#include <QObject>
#include <QtDBus/QDBusServiceWatcher>

class QDBusStatusNotifierWatcher;

namespace ns::systemtray {
class StatusNotifierItem;

// On the Dbus side, this will only register a unique service
class StatusNotifierHost : public QObject {
  Q_OBJECT

  Q_MOC_INCLUDE("statusnotifieritem.h")

public:
  explicit StatusNotifierHost(QObject *parent = nullptr);

  static StatusNotifierHost *instance();

  void connectToWatcher();

  [[nodiscard]] QList<StatusNotifierItem *> items() const;
  void prepareForUnregistration(const QString &name);

signals:
  void itemRegistered(StatusNotifierItem *item);
  void itemReady(StatusNotifierItem *item);
  void itemUnregistered(StatusNotifierItem *item);

private slots:
  void onWatcherRegistered();
  void onWatcherUnregistered();
  void onItemRegistered(const QString &item);
  void onItemUnregistered(const QString &item);
  void onItemReady();

private:
  QString                              m_hostId;
  QDBusServiceWatcher                  m_serviceWatcher;
  QDBusStatusNotifierWatcher          *m_watcher = nullptr;
  QHash<QString, StatusNotifierItem *> m_items;
};
} // namespace ns::systemtray
