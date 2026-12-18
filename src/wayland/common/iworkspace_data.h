#pragma once

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include <QtPlugin>

#include "compositor_support.h"

namespace ns {
class IWorkspaceData {
public:
  virtual ~IWorkspaceData() = default;

  [[nodiscard]] virtual QObject *qobject()                  = 0;
  [[nodiscard]] virtual int      propCount() const          = 0;
  [[nodiscard]] virtual QVariant varAt(qsizetype idx) const = 0;
};
} // namespace ns

// NOLINTNEXTLINE
#define IWorkspaceData_iid "org.nightshell.Wayland.IWorkspaceData/1.0"
Q_DECLARE_INTERFACE(ns::IWorkspaceData, IWorkspaceData_iid)
