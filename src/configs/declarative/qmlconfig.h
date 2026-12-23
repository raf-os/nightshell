#pragma once

#include <QObject>
#include <QtQmlIntegration/qqmlintegration.h>

#include "config.h"

namespace ns::configs {
struct QMLConfigs {
  Q_GADGET
  QML_FOREIGN(ns::configs::Config)
  QML_SINGLETON
  QML_NAMED_ELEMENT(Config)
  QML_UNCREATABLE("Provided by C++")
};
} // namespace ns::configs
