#include "statusnotifierwatcher.h"

#include <algorithm>

#include <QtDBus/QDBusConnection>
#include <QtDBus/QDBusMetaType>

#include "dbus_watcher.h"
#include "ns_systemtray_debug.h"
#include "statusnotifierhost.h"

namespace ns::systemtray {
StatusNotifierWatcher::StatusNotifierWatcher(QObject *parent)
    : QObject(parent) {
  new StatusNotifierWatcherAdaptor(this);

  auto bus = QDBusConnection::sessionBus();

  if (!bus.isConnected()) {
    qCWarning(NS_LOG_SYSTEMTRAY) << "Unable to connect to DBus.";
    return;
  }

  if (!bus.registerObject("/StatusNotifierWatcher", this)) {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Unable to register StatusNotifierWatcher "
           "object with DBus. Is another one already running?";
    return;
  }

  QObject::connect(&m_serviceWatcher, &QDBusServiceWatcher::serviceUnregistered,
                   this, &StatusNotifierWatcher::onServiceUnregistered);

  m_serviceWatcher.setWatchMode(QDBusServiceWatcher::WatchForUnregistration);
  m_serviceWatcher.addWatchedService("org.kde.StatusNotifierWatcher");
  m_serviceWatcher.setConnection(bus);

  tryRegister();
}

bool StatusNotifierWatcher::isRegistered() const { return m_isRegistered; }

bool StatusNotifierWatcher::isHostRegistered() const { return true; }

void StatusNotifierWatcher::tryRegister() {
  auto bus  = QDBusConnection::sessionBus();
  auto succ = bus.registerService("org.kde.StatusNotifierWatcher");

  if (!succ) {
    qCWarning(NS_LOG_SYSTEMTRAY) << "Unable to register status notifier "
                                    "watcher. Is one already running?";
    return;
  }

  qCDebug(NS_LOG_SYSTEMTRAY) << "Registered service watcher successfully.";
  m_isRegistered = true;
}

void StatusNotifierWatcher::onServiceUnregistered(const QString &service) {
  if (service == "org.kde.StatusNotifierWatcher") {
    qCDebug(NS_LOG_SYSTEMTRAY)
        << "Current service unregistered, attempting registration...";
    tryRegister();
    return;
  }

  auto it = std::ranges::find_if(m_items.begin(), m_items.end(),
                                 [&service](const QString &item) {
                                   if (item.startsWith(service)) {
                                     return true;
                                   }
                                   return false;
                                 });

  if (it != m_items.end()) {
    if (m_statusNotifierHost) {
      m_statusNotifierHost->prepareForUnregistration(service);
    }
    qCDebug(NS_LOG_SYSTEMTRAY) << "Unregistered StatusNotifierItem" << *it;
    emit StatusNotifierItemUnregistered(*it);
    m_items.erase(it);
  } else if (m_hosts.removeAll(service) != 0) {
    qCDebug(NS_LOG_SYSTEMTRAY) << "Unregistered StatusNotifierHost" << service;
    emit StatusNotifierHostUnregistered();
  } else {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Received unregistration event, but provided service" << service
        << "was not previously registered.";
  }

  m_serviceWatcher.removeWatchedService(service);
}

QStringList StatusNotifierWatcher::registeredItems() const { return m_items; }

void StatusNotifierWatcher::setStatusNotifierHost(StatusNotifierHost *host) {
  m_statusNotifierHost = host;
}

void StatusNotifierWatcher::RegisterStatusNotifierHost(const QString &host) {
  if (m_hosts.contains(host)) {
    qCDebug(NS_LOG_SYSTEMTRAY)
        << "Attempted registering host" << host
        << ", but it was already being tracked. Skipping.";
    return;
  }

  if (!QDBusConnection::sessionBus().interface()->serviceOwner(host).isValid())
  {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Attempted registering invalid host" << host << ", skipping.";
    return;
  }

  m_serviceWatcher.addWatchedService(host);
  m_hosts.append(host);
  qCDebug(NS_LOG_SYSTEMTRAY)
      << "Sucecssfully registered StatusNotifierHost" << host;
  emit StatusNotifierHostRegistered();
}

void StatusNotifierWatcher::RegisterStatusNotifierItem(const QString &item) {
  auto normalizedItem = normalizeItemId(item);

  if (m_items.contains(normalizedItem)) {
    qCDebug(NS_LOG_SYSTEMTRAY)
        << "Attempted registering duplicate StatusNotifierItem"
        << normalizedItem << ", skipping.";
    return;
  }

  auto service = normalizedItem.split("/").at(0);

  if (!QDBusConnection::sessionBus()
           .interface()
           ->serviceOwner(service)
           .isValid())
  {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Attempted registering invalid StatusNotifierItem" << normalizedItem
        << ", skipping.";
    return;
  }

  m_serviceWatcher.addWatchedService(service);
  m_items.append(normalizedItem);

  qCDebug(NS_LOG_SYSTEMTRAY)
      << "Successfully registered StatusNotifierItem" << normalizedItem;

  emit StatusNotifierItemRegistered(normalizedItem);
}

QString StatusNotifierWatcher::normalizeItemId(const QString &item) {
  QString normalized;
  if (item.startsWith("/")) {
    normalized = QDBusContext::message().service() + item;
  } else {
    normalized = item;
  }

  if (!normalized.contains("/")) {
    normalized += "/StatusNotifierItem";
  }

  return normalized;
}
} // namespace ns::systemtray
