#include "dbusmenupngimage.h"

#include <qpixmap.h>
#include <qsize.h>

#include "ns_dbusmenu_debug.h"

namespace ns::dbusmenu {
QPixmap DBusMenuPngImage::requestPixmap(const QString & /*unused*/, QSize *size,
                                        const QSize & /*unused*/) {
  auto pixmap = QPixmap();
  if (!pixmap.loadFromData(this->data, "PNG")) {
    qCWarning(NS_LOG_DBUSMENU) << "Unable to load dbusmenu item png";
  }

  if (size != nullptr) *size = pixmap.size();
  return pixmap;
}
} // namespace ns::dbusmenu
