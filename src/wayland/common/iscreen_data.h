#pragma once

#include <QByteArrayList>
#include <QtPlugin>
#include <QtTypes>

namespace ns {
class IScreenData {
public:
  virtual ~IScreenData() = default;

  [[nodiscard]] virtual int      propCount() const          = 0;
  [[nodiscard]] virtual QVariant varAt(qsizetype idx) const = 0;
};
} // namespace ns

// NOLINTNEXTLINE
#define IScreenData_iid "org.nightshell.Wayland.IScreenData/1.0"
Q_DECLARE_INTERFACE(ns::IScreenData, IScreenData_iid)
