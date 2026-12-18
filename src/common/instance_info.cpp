#include "instance_info.h"

#include <QStandardPaths>

InstanceInfo &InstanceInfo::current() {
  static InstanceInfo s;
  return s;
};

QDataStream &operator<<(QDataStream &stream, const InstanceInfo &info) {
  stream << info.instanceId << info.launchTime << info.pid;
  return stream;
}

QDataStream &operator>>(QDataStream &stream, InstanceInfo &info) {
  stream >> info.instanceId >> info.launchTime >> info.pid;
  return stream;
}

namespace ns::crash {
QDir get_crash_dir(const QString &id) {
  Q_UNUSED(id)
  auto dir =
      QDir(QStandardPaths::writableLocation(QStandardPaths::CacheLocation));
  dir = QDir(dir.filePath("nightshell/crashlogs"));
  return dir;
}

CrashInfo CrashInfo::instance = {};
} // namespace ns::crash
