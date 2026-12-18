#pragma once

#include <QObject>
#include <QPointer>
#include <QQmlParserStatus>
#include <QtQmlIntegration>
#include <QtTypes>

#include "shell_global.h"
#include "toplevel_instance.h"
#include "toplevel_model.h"
#include "workspace_instance.h"
#include "workspace_model.h"

namespace ns {
class ActiveToplevelViewer : public QObject, public QQmlParserStatus {
  Q_OBJECT
  QML_ELEMENT
  Q_INTERFACES(QQmlParserStatus)

  Q_PROPERTY(ns::ShellGlobal *shellGlobal READ shellGlobal WRITE setShellGlobal
                 NOTIFY shellGlobalChanged REQUIRED)
  Q_PROPERTY(ns::WorkspaceModel *model READ model WRITE setModel NOTIFY
                 modelChanged REQUIRED)
  Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
  Q_PROPERTY(
      ns::ToplevelInstance *toplevel READ toplevel NOTIFY toplevelChanged)

public:
  explicit ActiveToplevelViewer(QObject *parent = nullptr);

  void classBegin() override {}

  void componentComplete() override;

  ShellGlobal    *shellGlobal();
  void            setShellGlobal(ShellGlobal *value);
  WorkspaceModel *model();
  void            setModel(WorkspaceModel *value);

  [[nodiscard]] bool ready() const;

  [[nodiscard]] ToplevelInstance *toplevel();

signals:
  void readyChanged();
  void shellGlobalChanged();
  void modelChanged();
  void toplevelChanged();

private slots:
  void onAtomicUpdate();
  void onToplevelDestroyed();
  void onModelToplevelCreated(qsizetype idx);
  void onModelToplevelRemoved(ToplevelInstance *instance);
  void onModelToplevelMoved(qsizetype from, qsizetype to);

private:
  void connectToModel(AbstractToplevelModel *model);
  void setToplevel(ToplevelInstance *toplevel);

  bool         m_toplevelPerWorkspace = false;
  bool         m_toplevelFocusNotify  = false;
  bool         m_initialized          = false;
  bool         m_completed            = false;
  ShellGlobal *m_shellGlobal          = nullptr;

  QPointer<WorkspaceModel>    m_workspaceModel = nullptr;
  QPointer<WorkspaceInstance> m_workspace      = nullptr;
  QPointer<ToplevelInstance>  m_toplevel       = nullptr;

  QPointer<AbstractToplevelModel> m_toplevelModel = nullptr;
};
} // namespace ns
