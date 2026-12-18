#pragma once

#include <QDir>
#include <QObject>
#include <QPixmap>
#include <QQuickImageProvider>
#include <QSize>
#include <QString>
#include <QStringView>

namespace ns::iconprovider {
inline constexpr QStringView PROVIDER_PREFIX_STR = u"icons";

class IconProvider : public QQuickImageProvider {
public:
  explicit IconProvider(const QString &path);

  QPixmap requestPixmap(const QString &id, QSize *size,
                        const QSize &requestedSize) override;

  QPixmap missingPixmap(const QSize &size);

  [[nodiscard]] static QString urlForSystemIcon(const QString &iconName,
                                                const QString &fallback = {},
                                                const QString &iconPath = {});

private:
  const QDir m_path;

  QPixmap handleSystemIcon(const QString &name, QSize *size,
                           const QSize &resolvedSize);
  QPixmap handleShellIcon(const QString &name, QSize *size,
                          const QSize &resolvedSize);
};
} // namespace ns::iconprovider
