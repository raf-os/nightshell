#pragma once

#include <QObject>
#include <QtPlugin>

namespace ns {
class IToplevelInterface {
public:
  virtual ~IToplevelInterface() = default;

  virtual QObject *toQObject() = 0;
  virtual void     activate()  = 0;
};
}; // namespace ns

Q_DECLARE_INTERFACE(ns::IToplevelInterface,
                    "org.nightshell.Wayland.IToplevelInterface/1.0")
