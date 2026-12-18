#pragma once

#include <memory>

#include <QObject>
#include <QScreen>
#include <QtQmlIntegration>

#include "iscreen_data.h"
#include "workspace_model.h"

namespace ns {
class ScreenInfo : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(ShellScreen)
  QML_UNCREATABLE("")

  Q_PROPERTY(QString name READ name CONSTANT)
  Q_PROPERTY(QString model READ model CONSTANT)
  Q_PROPERTY(QString serial READ serial CONSTANT)

  Q_PROPERTY(QScreen *screen READ screen CONSTANT)

  Q_PROPERTY(ns::WorkspaceModel *workspaces READ workspaces CONSTANT)

public:
  explicit ScreenInfo(QScreen *screen);
  ~ScreenInfo() override;

  Q_INVOKABLE [[nodiscard]] ScreenInfo *self() { return this; }

  [[nodiscard]] QString name() const;
  [[nodiscard]] QString model() const;
  [[nodiscard]] QString serial() const;

  [[nodiscard]] QScreen *screen();
  [[nodiscard]] bool     hasData() const;
  [[nodiscard]] QObject *data();

  // manually cast to wl_output
  [[nodiscard]] void *handle() const;

  void attachWorkspace(WorkspaceInstance *workspace);
  void detachWorkspace(WorkspaceInstance *workspace);

  [[nodiscard]] WorkspaceModel *workspaces();

  // MAY BE NULL!
  template <typename T>
    requires std::is_base_of_v<IScreenData, T>
  T *getData() {
    if (!m_data) {
      m_data = std::make_unique<T>();
    }
    T *cast = qobject_cast<T *>(m_data.get());
    if (!cast) return nullptr;
    return cast;
  };

private:
  QScreen                 *m_screen;
  std::unique_ptr<QObject> m_data = nullptr;

  WorkspaceModel m_workspaces;
};
} // namespace ns
