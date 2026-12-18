#include "shell_root.h"

namespace ns {
ShellRoot::ShellRoot(QObject *parent) : QObject(parent) {
  setObjectName(QStringLiteral("ShellRoot"));
}

QQmlListProperty<QObject> ShellRoot::data() {
  return QQmlListProperty<QObject>(this, &m_children);
}
} // namespace ns
