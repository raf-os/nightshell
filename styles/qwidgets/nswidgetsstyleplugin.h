#pragma once

#include <QObject>
#include <QStylePlugin>

class NsWidgetsStylePlugin : public QStylePlugin {
  Q_OBJECT
  Q_PLUGIN_METADATA(IID "org.nightshell.WidgetsStylePlugin" FILE
                        "nightshellstyleplugin.json")

public:
  explicit NsWidgetsStylePlugin(QObject *parent = nullptr)
      : QStylePlugin(parent) {}

  QStyle *create(const QString &key) override;
};
