#pragma once

#include <QMutex>
#include <QObject>
#include <QPixmap>
#include <QQuickImageProvider>
#include <QSize>
#include <QStringView>
#include <QtDBus/QDBusArgument>
#include <QtTypes>

namespace ns::dbusprovider {
inline constexpr QStringView PROVIDER_PREFIX_STR = u"dbus";

struct DBusNotificationImage {
  qint32     width    = 0;
  qint32     height   = 0;
  bool       hasAlpha = false;
  QByteArray data;
  QMutex     mutex;
};

const QDBusArgument &operator>>(const QDBusArgument   &argument,
                                DBusNotificationImage &pixmap);
const QDBusArgument &operator<<(QDBusArgument               &argument,
                                const DBusNotificationImage &pixmap);

class DBusPixmapProvider : public QQuickImageProvider {
public:
  explicit DBusPixmapProvider();

  QPixmap requestPixmap(const QString &id, QSize *size,
                        const QSize &requestedSize) override;

  static QPixmap placeholderPixmap(const QSize &resolvedSize);
  static QPixmap placeholderPixmap(QSize *size, const QSize &resolvedSize);
};

class BaseImageHandle {
public:
  explicit BaseImageHandle();
  virtual ~BaseImageHandle();
  Q_DISABLE_COPY_MOVE(BaseImageHandle)

  virtual QPixmap requestPixmap(const QString &id, QSize *size,
                                const QSize &requestedSize);
  virtual QImage  requestImage(const QString &id, QSize *size,
                               const QSize &requestedSize);

  [[nodiscard]] virtual QString urlFor() const;

private:
  QString m_id;
};

class BaseIndexedImageHandle : public BaseImageHandle {
public:
  [[nodiscard]] QString urlFor() const override;
  void                  imageChanged();

private:
  quint32 m_changeIndex = 0;
};

class DBusImageHandler {
public:
  explicit DBusImageHandler();
  ~DBusImageHandler();
  Q_DISABLE_COPY_MOVE(DBusImageHandler)

  DBusNotificationImage *imageData();

  [[nodiscard]] bool hasData() const { return !this->image.data.isEmpty(); }

  void clear() { this->image.data.clear(); }

  [[nodiscard]] QString urlFor() const;
  void                  imageChanged();

  [[nodiscard]] DBusNotificationImage &writeImage() {
    this->imageChanged();
    return this->image;
  }

private:
  quint32               m_changeIndex = 0;
  QString               m_id;
  DBusNotificationImage image;
};
} // namespace ns::dbusprovider
