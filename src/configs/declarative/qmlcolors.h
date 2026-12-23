#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

#include "colors.h"

namespace ns::configs {
struct QmlColorsConfig {
  Q_GADGET
  QML_FOREIGN(ns::configs::ColorsConfig)
  QML_SINGLETON
  QML_NAMED_ELEMENT(Colors)
  QML_UNCREATABLE("Provided by C++")
};
} // namespace ns::configs
