#pragma once
#include <memory>

#include <QObject>
#include <QPointer>
#include <QProperty>
#include <QtQmlIntegration>

#include "iworkspace_data.h"
#include "toplevel_model.h"

namespace ns {
namespace wayland::workspaces {
class WorkspaceHandle;
}

class ToplevelInstance;
class ScreenInfo;

class WorkspaceInstance : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Workspace)
  QML_UNCREATABLE("")

  Q_MOC_INCLUDE("workspace_handle.h")

  Q_PROPERTY(QString id READ id NOTIFY idChanged)
  Q_PROPERTY(QString name READ name NOTIFY nameChanged)
  Q_PROPERTY(bool isActive READ isActive NOTIFY isActiveChanged)
  Q_PROPERTY(bool isUrgent READ isUrgent NOTIFY isUrgentChanged)
  Q_PROPERTY(bool hidden READ hidden NOTIFY hiddenChanged)
  Q_PROPERTY(bool canActivate READ canActivate NOTIFY canActivateChanged)

  Q_PROPERTY(ns::AbstractToplevelModel *toplevels READ toplevels CONSTANT)

public:
  using handle_t = ns::wayland::workspaces::WorkspaceHandle;

  explicit WorkspaceInstance(handle_t *handle, QObject *parent = nullptr);

  Q_INVOKABLE void activate();

  [[nodiscard]] QString id() const;
  [[nodiscard]] QString name() const;
  [[nodiscard]] bool    isActive() const;
  [[nodiscard]] bool    isUrgent() const;
  [[nodiscard]] bool    hidden() const;
  [[nodiscard]] bool    canActivate() const;

  [[nodiscard]] bool            hasData() const;
  [[nodiscard]] IWorkspaceData *data();

  [[nodiscard]] QList<quint32> coordinates() const;

  AbstractToplevelModel *toplevels();

  [[nodiscard]] handle_t *workspaceHandle();

  QList<ScreenInfo *> screens() const;
  void                appendScreen(ScreenInfo *screen);
  void                clearScreens();

  void attachToplevel(ToplevelInstance *instance);
  void detachToplevel(ToplevelInstance *instance);
  void clearToplevels();

  template <typename T>
    requires std::is_base_of_v<IWorkspaceData, T>
  T *getData() {
    if (!m_interface) {
      m_interface = std::make_unique<T>();
      emit dataAttached();
    }
    T *cast = qobject_cast<T *>(m_interface->qobject());
    if (!cast) return nullptr;
    return cast;
  }

public slots:
  void atomicUpdate();

signals:
  void dataAttached();
  void idChanged();
  void nameChanged();
  void isActiveChanged();
  void isUrgentChanged();
  void hiddenChanged();
  void canActivateChanged();
  void screensChanged();
  void coordinatesChanged();

private:
  QPointer<handle_t>              m_handle    = nullptr;
  std::unique_ptr<IWorkspaceData> m_interface = nullptr;
  QList<ScreenInfo *>             m_screens;
  AbstractToplevelModel           m_toplevels{true, this};

  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, QString, b_id,
                             &WorkspaceInstance::idChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, QString, b_name,
                             &WorkspaceInstance::nameChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, bool, b_isActive,
                             &WorkspaceInstance::isActiveChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, bool, b_isUrgent,
                             &WorkspaceInstance::isUrgentChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, bool, b_hidden,
                             &WorkspaceInstance::hiddenChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, bool, b_canActivate,
                             &WorkspaceInstance::canActivateChanged)
  Q_OBJECT_BINDABLE_PROPERTY(WorkspaceInstance, QList<quint32>, b_coordinates,
                             &WorkspaceInstance::coordinatesChanged)
};
} // namespace ns
