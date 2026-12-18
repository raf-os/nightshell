#include "icon_provider.h"

#include <utility>

#include <QFile>
#include <QIcon>
#include <QPainter>
#include <QSvgRenderer>
#include <QUrlQuery>

#include "ns_iconprovider_debug.h"

namespace ns::iconprovider {
IconProvider::IconProvider(const QString &path)
    : QQuickImageProvider(QQuickImageProvider::Pixmap), m_path(path) {
  QIcon::setThemeName("breeze-dark");
}

QPixmap IconProvider::requestPixmap(const QString &id, QSize *size,
                                    const QSize &requestedSize) {
  if (id.isEmpty()) return missingPixmap(QSize(24, 24));

  const QSize resolvedSize =
      requestedSize.isValid() ? requestedSize : QSize(24, 24);

  auto idx = id.indexOf("/");

  if (idx == -1) {
    return handleSystemIcon(id, size, resolvedSize);
  } else if (id.first(idx) == QStringLiteral("qt")) {
    return handleSystemIcon(id.sliced(idx + 1), size, resolvedSize);
  } else if (id.first(idx) == QStringLiteral("ns")) {
    return handleShellIcon(id.sliced(idx + 1), size, resolvedSize);
  } else {
    return missingPixmap(QSize(24, 24));
  }
}

QPixmap IconProvider::missingPixmap(const QSize &size) {
  auto pmap = QPixmap(size.width(), size.height());
  pmap.fill(QColorConstants::Black);
  auto painter = QPainter(&pmap);

  auto halfWidth  = size.width() / 2;
  auto halfHeight = size.height() / 2;

  painter.fillRect(QRect(halfWidth, 0, halfWidth, halfHeight),
                   QColorConstants::Magenta);
  painter.fillRect(QRect(0, halfWidth, halfWidth, halfHeight),
                   QColorConstants::Magenta);

  return pmap;
}

QString IconProvider::urlForSystemIcon(const QString &iconName,
                                       const QString &fallback,
                                       const QString &iconPath) {
  auto url = QString("image://%1/qt/%2").arg(PROVIDER_PREFIX_STR).arg(iconName);
  QUrlQuery query;
  if (!fallback.isEmpty()) {
    query.addQueryItem(QStringLiteral("fallback"), fallback);
  }
  if (!iconPath.isEmpty()) {
    query.addQueryItem(QStringLiteral("path"), iconPath);
  }

  if (!query.isEmpty()) {
    url.append('?' + query.query());
  }

  return url;
}

QPixmap IconProvider::handleSystemIcon(const QString &name, QSize *size,
                                       const QSize &resolvedSize) {
  auto    queryIdx = name.indexOf('?');
  QString iconName;
  QString path;
  QString fallback;

  if (queryIdx != -1) {
    iconName        = name.sliced(0, queryIdx);
    const auto rest = name.sliced(queryIdx + 1);

    auto args = rest.split('&');
    for (const auto &arg : args) {
      if (arg.startsWith("path=")) {
        QDir dir = arg.sliced(5);
        path     = dir.filePath(iconName.sliced(iconName.lastIndexOf('/') + 1));
      } else if (arg.startsWith("fallback=")) {
        fallback = arg.sliced(9);
      }
    }
  } else {
    iconName = name;
  }

  QIcon requestedIcon;

  if (path.isEmpty()) {
    requestedIcon = QIcon::fromTheme(iconName);
  } else {
    requestedIcon = QPixmap(path);
  }

  if (requestedIcon.isNull()) {
    requestedIcon = QIcon::fromTheme(fallback);
  }

  if (requestedIcon.isNull()) {
    return missingPixmap(QSize(24, 24));
  }

  if (size) {
    *size = resolvedSize;
  }

  return requestedIcon.pixmap(resolvedSize, QIcon::Normal);
}

QPixmap IconProvider::handleShellIcon(const QString &name, QSize *size,
                                      const QSize &resolvedSize) {
  QFile iconfile{m_path.filePath(name + ".svg")};

  if (!iconfile.exists()) {
    qCWarning(NS_LOG_ICONPROVIDER)
        << "Icon file" << iconfile.fileName() << "does not exist.";
    return missingPixmap(QSize(24, 24));
  }

  if (!iconfile.open(QFile::ReadOnly)) {
    qWarning() << "Failed opening icon file" << iconfile.fileName();
    return missingPixmap(QSize(24, 24));
  }

  auto buffer = iconfile.readAll();
  iconfile.close();

  QSvgRenderer renderer{buffer};
  renderer.setAspectRatioMode(Qt::KeepAspectRatio);

  if (!renderer.isValid()) {
    return missingPixmap(QSize(24, 24));
  }

  QPixmap pixmap{resolvedSize};
  pixmap.fill(Qt::transparent);
  QPainter painter{&pixmap};
  renderer.render(&painter);

  return pixmap;
}

} // namespace ns::iconprovider
