#include "nswidgetsstyleplugin.h"

#include "nightshellstyle.h"

QStyle *NsWidgetsStylePlugin::create(const QString &key) {
  QString lckey = key.toLower();

  if (lckey == "nightshell") {
    return new NightshellStyle;
  }

  return nullptr;
}
