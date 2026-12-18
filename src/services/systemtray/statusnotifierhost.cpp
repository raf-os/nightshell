#include "statusnotifierhost.h"

#include <algorithm>

#include <QtDBus/QDBusConnection>
#include <QtDBus/QDBusError>
#include <unistd.h>

#include "dbus_watcher_interface.h"
#include "dbusutils.h"
#include "ns_systemtray_debug.h"
#include "statusnotifieritem.h"

namespace ns::systemtray {
namespace {
StatusNotifierHost *INSTANCE = nullptr;
}

StatusNotifierHost::StatusNotifierHost(QObject *parent) : QObject(parent) {
  // StatusNotifierWatcher::instance();

  if (INSTANCE) {
    qCWarning(NS_LOG_SYSTEMTRAY) << "Attempting to create a second instance of "
                                    "StatusNotifierHost singleton";
    return;
  }

  INSTANCE = this;
  auto bus = QDBusConnection::sessionBus();

  if (!bus.isConnected()) {
    qCWarning(NS_LOG_SYSTEMTRAY) << "Unable to connect do DBus.";
    return;
  }

  m_hostId =
      QString("org.kde.StatusNotifierHost-%1").arg(QString::number(getpid()));

  auto succ = bus.registerService(m_hostId);

  if (!succ) {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Unable to register StatusNotifierHost with DBus.";
    return;
  }

  QObject::connect(&m_serviceWatcher, &QDBusServiceWatcher::serviceRegistered,
                   this, &StatusNotifierHost::onWatcherRegistered);

  QObject::connect(&m_serviceWatcher, &QDBusServiceWatcher::serviceUnregistered,
                   this, &StatusNotifierHost::onWatcherUnregistered);

  m_serviceWatcher.addWatchedService("org.kde.StatusNotifierWatcher");
  m_serviceWatcher.setConnection(bus);

  m_watcher = new QDBusStatusNotifierWatcher(
      "org.kde.StatusNotifierWatcher", "/StatusNotifierWatcher", bus, this);

  QObject::connect(m_watcher,
                   &QDBusStatusNotifierWatcher::StatusNotifierItemRegistered,
                   this, &StatusNotifierHost::onItemRegistered);

  QObject::connect(m_watcher,
                   &QDBusStatusNotifierWatcher::StatusNotifierItemUnregistered,
                   this, &StatusNotifierHost::onItemUnregistered);

  if (!m_watcher->isValid()) {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Unable to find active StatusNotifierWatcher.";
    return;
  }

  this->connectToWatcher();
}

StatusNotifierHost *StatusNotifierHost::instance() { return INSTANCE; }

void StatusNotifierHost::connectToWatcher() {
  m_watcher->RegisterStatusNotifierHost(m_hostId);

  dbus::asyncReadProperty<QStringList>(
      *m_watcher, "RegisteredStatusNotifierItems",
      [this](const QStringList &value, const QDBusError &error) {
        if (error.isValid()) {
          qCWarning(NS_LOG_SYSTEMTRAY).noquote()
              << "Error reading \"RegisteredStatusNotifierItems\" property of "
                 "wacher"
              << m_watcher->service();
          qCWarning(NS_LOG_SYSTEMTRAY) << error;
        } else {
          qCDebug(NS_LOG_SYSTEMTRAY)
              << "Registering pre-existing status notifier items from watcher:"
              << value;

          for (auto &item : value) {
            this->onItemRegistered(item);
          }
        }
      });
}

void StatusNotifierHost::onWatcherRegistered() { connectToWatcher(); }

void StatusNotifierHost::onWatcherUnregistered() {
  for (auto [service, item] : m_items.asKeyValueRange()) {
    emit itemUnregistered(item);
    item->deleteLater();
  }

  m_items.clear();
}

void StatusNotifierHost::onItemRegistered(const QString &item) {
  if (m_items.contains(item)) {
    qCDebug(NS_LOG_SYSTEMTRAY)
        << "Skipping duplicate StatusNotifierItem" << item;
    return;
  }

  qCDebug(NS_LOG_SYSTEMTRAY) << "Received new StatusNotifierItem:" << item;
  auto *nItem = new StatusNotifierItem(item, this);
  if (!nItem->isValid()) {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Unable to connect to StatusNotifierItem at" << nItem;
    nItem->deleteLater();
    return;
  }

  m_items.insert(item, nItem);
  if (!nItem->isReady()) {
    auto conn = QObject::connect(nItem, &StatusNotifierItem::readied, this,
                                 &StatusNotifierHost::onItemReady);
  } else {
    emit itemReady(nItem);
  }
  emit itemRegistered(nItem);
}

void StatusNotifierHost::prepareForUnregistration(const QString &name) {
  auto it = std::ranges::find_if(
      m_items.keyBegin(), m_items.keyEnd(),
      [name](const QString &h) { return h.startsWith(name); });
  if (it != m_items.keyEnd()) {
    auto item = m_items.value(*it);
    if (item) item->prepareForUnregistration();
  }
}

void StatusNotifierHost::onItemUnregistered(const QString &item) {
  auto it = std::ranges::find_if(
      m_items.keyBegin(), m_items.keyEnd(),
      [item](const QString &name) { return name.startsWith(item); });
  if (it != m_items.keyEnd()) {
    auto nItem = m_items.value(*it);
    m_items.remove(*it);
    emit itemUnregistered(nItem);
    nItem->deleteLater();
    qCDebug(NS_LOG_SYSTEMTRAY)
        << "Unregistered StatusNotifierItem" << item << "from host.";
  } else {
    qCWarning(NS_LOG_SYSTEMTRAY)
        << "Received signal to unregister StatusNotifierItem" << item
        << ", yet said item was not being tracked.";
  }
}

void StatusNotifierHost::onItemReady() {
  if (auto *item = qobject_cast<StatusNotifierItem *>(sender())) {
    emit itemReady(item);
  }
}

QList<StatusNotifierItem *> StatusNotifierHost::items() const {
  auto items = m_items.values();
  items.removeIf([](StatusNotifierItem *item) { return !item->isReady(); });
  return items;
}
} // namespace ns::systemtray
