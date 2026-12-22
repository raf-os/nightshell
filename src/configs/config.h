#pragma once

#include <QFileSystemWatcher>
#include <QJSEngine>
#include <QJsonObject>
#include <QObject>
#include <QQmlEngine>
#include <QTimer>
#include <QtQmlIntegration>

#include "generated/config_defs_include.h"
#include "generated/gen_config_model.h" // IWYU pragma: keep
#include "ns_configs_export.h"

namespace ns::configs {
class NS_CONFIGS_EXPORT Config : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON

public:
  explicit Config(QObject *parent = nullptr);

  static Config *instance();
  static Config *create(QQmlEngine *engine, QJSEngine * /*unused*/);

  NS_GENERATED_CONFIG_MACRO

  Q_INVOKABLE void saveConfigs();

signals:
  void loaded();
  void saved();

private slots:
  void onConfigFileChanged(const QString & /*unused*/ = QString());

private:
  QHash<QString, QObject *> m_propertyTable;
  QFileSystemWatcher        m_fileWatcher;
  QTimer                    m_saveCooldown;
  bool                      m_isSaveQueued = false;

  bool readFromFile();
  bool readFromFile(const QString &path);

  bool saveToFile();
  bool saveToFile(const QString &path);

  void        serializeFromJson(QObject *target, const QJsonObject &payload);
  QJsonObject serializeToJson(QObject *target);

  void attachFileWatcher();
};
} // namespace ns::configs
