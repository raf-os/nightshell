#include "dbusimage.h"

#include <QMap>
#include <QtDBus/qdbusargument.h>

#include "ns_dbusprovider_debug.h"

namespace ns::dbusprovider {
namespace {
QMap<QString, DBusImageHandler *> activeAsyncImageHandles;
QMap<QString, BaseImageHandle *>  activeImageHandles;
quint32                           asyncHandleIndex = 0;
quint32                           imageHandleIndex = 0;

void parseRequest(const QString &request, QString &outTarget,
                  QString &outParam) {
  auto idx = request.indexOf("/");
  if (idx != -1) {
    outTarget = request.sliced(0, idx);
    outParam  = request.sliced(idx + 1);
  } else {
    outTarget = request;
  }
}
} // namespace

const QDBusArgument &operator>>(const QDBusArgument   &argument,
                                DBusNotificationImage &pixmap) {
  QMutexLocker locker(&pixmap.mutex);
  argument.beginStructure();
  argument >> pixmap.width;
  argument >> pixmap.height;
  auto rowstride = qdbus_cast<qint32>(argument);
  argument >> pixmap.hasAlpha;
  auto sampleBits = qdbus_cast<qint32>(argument);
  auto channels   = qdbus_cast<qint32>(argument);
  argument >> pixmap.data;
  argument.endStructure();

  return argument; // NOLINT
}

const QDBusArgument &operator<<(QDBusArgument               &argument,
                                const DBusNotificationImage &pixmap) {
  argument.beginStructure();
  argument << pixmap.width;
  argument << pixmap.height;
  argument << pixmap.width * (pixmap.hasAlpha ? 4 : 3);
  argument << pixmap.hasAlpha;
  argument << 8;
  argument << (pixmap.hasAlpha ? 4 : 3);
  argument << pixmap.data;
  argument.endStructure();
  return argument;
}

DBusPixmapProvider::DBusPixmapProvider()
    : QQuickImageProvider(QQuickImageProvider::Pixmap) {}

QPixmap DBusPixmapProvider::requestPixmap(const QString &id, QSize *size,
                                          const QSize &requestedSize) {
  QString target;
  QString param;
  parseRequest(id, target, param);
  QSize resolvedSize = requestedSize.isValid() ? requestedSize : QSize(24, 24);

  auto handler = activeImageHandles.value(target);
  if (handler) {
    return handler->requestPixmap(param, size, requestedSize);
  } else {
    return this->placeholderPixmap(size, resolvedSize);
  }
}

QPixmap DBusPixmapProvider::placeholderPixmap(const QSize &resolvedSize) {
  return placeholderPixmap(nullptr, resolvedSize);
}

QPixmap DBusPixmapProvider::placeholderPixmap(QSize       *size,
                                              const QSize &resolvedSize) {
  QPixmap pmap(resolvedSize);
  pmap.fill(Qt::magenta);
  if (size) {
    *size = resolvedSize;
  }
  return pmap;
}

DBusImageHandler::DBusImageHandler()
    : m_id(QString::number(++asyncHandleIndex)) {
  activeAsyncImageHandles.insert(m_id, this);
}

DBusImageHandler::~DBusImageHandler() { activeAsyncImageHandles.remove(m_id); }

BaseImageHandle::BaseImageHandle() : m_id(QString::number(++imageHandleIndex)) {
  activeImageHandles.insert(m_id, this);
}

BaseImageHandle::~BaseImageHandle() { activeImageHandles.remove(m_id); }

QPixmap BaseImageHandle::requestPixmap(const QString & /*unused*/,
                                       QSize * /*unused*/,
                                       const QSize & /*unused*/) {
  qCWarning(NS_LOG_DBUS_IMAGE) << "Received request for a pixmap, but" << this
                               << "has not implemented this functionality.";
  return QPixmap();
}

QImage BaseImageHandle::requestImage(const QString & /*unused*/,
                                     QSize * /*unused*/,
                                     const QSize & /*unused*/) {
  qCWarning(NS_LOG_DBUS_IMAGE) << "Received request for an image, but" << this
                               << "has not implemented this functionality.";
  return QImage();
}

QString BaseImageHandle::urlFor() const {
  return QString("image://dbus/" + m_id);
}

QString BaseIndexedImageHandle::urlFor() const {
  return BaseImageHandle::urlFor() % "/" % QString::number(m_changeIndex);
}

void BaseIndexedImageHandle::imageChanged() { ++m_changeIndex; }

DBusNotificationImage *DBusImageHandler::imageData() { return &this->image; }

QString DBusImageHandler::urlFor() const {
  QString url = "image://" + PROVIDER_PREFIX_STR + "/" + m_id + "/" +
                QString::number(m_changeIndex);
  return url;
}

void DBusImageHandler::imageChanged() { ++m_changeIndex; }
} // namespace ns::dbusprovider
