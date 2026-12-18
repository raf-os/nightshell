#pragma once
#include <functional>

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QObject>
#include <QPointer>
#include <QQmlListProperty>
#include <QQmlParserStatus>
#include <QtQmlIntegration>

#include "workspace_enums.h"
#include "workspace_instance.h"

namespace ns {
namespace QmlWorkspaceCapabilities {
Q_NAMESPACE
QML_NAMED_ELEMENT(WorkspaceCapabilities)
QML_FOREIGN_NAMESPACE(ns::WorkspaceCapabilities)
}; // namespace QmlWorkspaceCapabilities

namespace QmlWorkspaceState {
Q_NAMESPACE
QML_NAMED_ELEMENT(WorkspaceState)
QML_FOREIGN_NAMESPACE(ns::WorkspaceState)
}; // namespace QmlWorkspaceState

namespace WorkspacePropChange {
enum Flag { None = 0, Screens = 1 << 0 };

Q_DECLARE_FLAGS(Flags, Flag)
Q_DECLARE_OPERATORS_FOR_FLAGS(Flags)
}; // namespace WorkspacePropChange

class AbstractToplevelModel;

class WorkspaceSortererBase : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("Use derived classes")

  Q_PROPERTY(SortOrder order READ order WRITE setOrder NOTIFY methodChanged)

public:
  enum SortOrder { Ascending, Descending };
  Q_ENUM(SortOrder)

  virtual bool compare(WorkspaceInstance *lhs, WorkspaceInstance *rhs) const {
    return false;
  }

  [[nodiscard]] SortOrder order() const { return m_order; }

  void setOrder(SortOrder value) {
    if (m_order == value) return;
    m_order = value;
    emit methodChanged();
  }

signals:
  void methodChanged();

private:
  SortOrder m_order = SortOrder::Ascending;
};

class WorkspaceFiltererBase : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("Use derived classes")

public:
  virtual bool shouldFilter(WorkspaceInstance *instance) const { return false; }

  [[nodiscard]] virtual WorkspacePropChange::Flags listeners() const {
    return WorkspacePropChange::None;
  }

signals:
  void filterChanged();
};

// Main model
class WorkspaceModel : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")

  Q_PROPERTY(qsizetype size READ size NOTIFY valuesChanged)
  Q_PROPERTY(QQmlListProperty<ns::WorkspaceInstance> values READ qmlValues
                 NOTIFY valuesChanged)

public:
  explicit WorkspaceModel(QObject *parent = nullptr);

  [[nodiscard]] QList<WorkspaceInstance *> values() const;

  [[nodiscard]] qsizetype                           size() const;
  [[nodiscard]] QQmlListProperty<WorkspaceInstance> qmlValues();

  void removeIf(const std::function<bool(WorkspaceInstance *)> &fn);

public slots:
  void addWorkspace(WorkspaceInstance *instance);
  void removeWorkspace(WorkspaceInstance *instance);

signals:
  void valuesChanged();
  void modelReset();
  void workspaceAdded(WorkspaceInstance *instance);
  void workspaceRemoved(WorkspaceInstance *instance);
  void workspaceUpdated(WorkspaceInstance        *instance,
                        WorkspacePropChange::Flag flags);

protected:
  void addWorkspaceDirect(WorkspaceInstance *instance) {
    m_instances.append(instance);
  }

private:
  QList<WorkspaceInstance *> m_instances;
};

// "Viewer" class
class WorkspaceModelProxy : public QAbstractListModel {
  Q_OBJECT
  QML_NAMED_ELEMENT(WorkspaceModelProxy)

  Q_PROPERTY(ns::WorkspaceModel *parentModel READ parentModel WRITE
                 setParentModel NOTIFY parentModelChanged)
  Q_PROPERTY(ns::WorkspaceFiltererBase *filterer READ filterer WRITE setFilterer
                 NOTIFY filtererChanged)
  Q_PROPERTY(ns::WorkspaceSortererBase *sorterer READ sorterer WRITE setSorterer
                 NOTIFY sortererChanged)

  Q_PROPERTY(QQmlListProperty<ns::WorkspaceInstance> values READ values NOTIFY
                 valuesChanged)

public:
  explicit WorkspaceModelProxy(QObject *parent = nullptr);
  ~WorkspaceModelProxy() override = default;

  enum Roles { ModelDataRole = Qt::UserRole };

  [[nodiscard]] int rowCount(const QModelIndex &index) const override;
  [[nodiscard]] QHash<int, QByteArray> roleNames() const override;
  [[nodiscard]] QVariant               data(const QModelIndex &index,
                                            int                role) const override;

  [[nodiscard]] WorkspaceModel *parentModel();
  void                          setParentModel(WorkspaceModel *value);

  [[nodiscard]] WorkspaceFiltererBase *filterer();
  void setFilterer(WorkspaceFiltererBase *value);

  [[nodiscard]] WorkspaceSortererBase *sorterer();
  void setSorterer(WorkspaceSortererBase *value);

  void apply();

  QQmlListProperty<WorkspaceInstance> values();

  static WorkspaceInstance *
  qmllist_at(QQmlListProperty<WorkspaceInstance> *prop, qsizetype index);
  static qsizetype qmllist_count(QQmlListProperty<WorkspaceInstance> *prop);

signals:
  void filtererChanged();
  void sortererChanged();
  void parentModelChanged();
  void valuesChanged();

private slots:
  void evalWorkspaceUpdate(WorkspaceInstance        *instance,
                           WorkspacePropChange::Flag flags);
  void onWorkspaceAdded(WorkspaceInstance *instance);
  void onWorkspaceRemoved(WorkspaceInstance *instance);
  void onModelReset();

private:
  QPointer<WorkspaceModel>   m_parent = nullptr;
  QList<WorkspaceInstance *> m_instances;

  QPointer<WorkspaceFiltererBase> m_filter = nullptr;
  QPointer<WorkspaceSortererBase> m_sorter = nullptr;
};
} // namespace ns
