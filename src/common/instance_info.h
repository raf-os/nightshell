#pragma once

#include <QDataStream>
#include <QDateTime>
#include <QDir>
#include <sys/types.h>

struct InstanceInfo {
  QString   instanceId;
  QDateTime launchTime;
  pid_t     pid = -1;

  static InstanceInfo &current();
};

QDataStream &operator<<(QDataStream &stream, const InstanceInfo &info);
QDataStream &operator>>(QDataStream &stream, InstanceInfo &info);

namespace ns::crash {
struct CrashInfo {
  // Instance info - heap allocations are unreliable during crashes so
  // it must pre-emptively saved to a file that a forked child process can read
  // from. These are created through memfd_create
  int info_fd = -1;
  // Stack trace fd
  int trace_fd = -1;

  // stack allocated, hopefully will survive a program's heap corruption
  static CrashInfo instance;
};

QDir get_crash_dir(const QString &id);
} // namespace ns::crash
