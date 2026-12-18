#include "workspace_model.h"

#include <utility>

#include <QList>
#include <QMap>
#include <QMetaObject>
#include <QMetaProperty>
#include <QScopedPropertyUpdateGroup>
#include <QtLogging>
#include <QtWaylandClient>

#include "qlisthelpers.h"

namespace ns {
WorkspaceModel::WorkspaceModel(QObject *parent) : QObject(parent) {}

QList<WorkspaceInstance *> WorkspaceModel::values() const {
  return m_instances;
}

qsizetype WorkspaceModel::size() const { return m_instances.size(); }

QQmlListProperty<WorkspaceInstance> WorkspaceModel::qmlValues() {
  return QmlListHelper<WorkspaceInstance>::readonly_list(this, &m_instances);
}

void WorkspaceModel::removeIf(
    const std::function<bool(WorkspaceInstance *)> &fn) {
  for (auto it = m_instances.begin(); it != m_instances.end();) {
    if (fn(*it)) {
      it = m_instances.erase(it);
      emit workspaceRemoved(*it);
      continue;
    } else {
      it++;
    }
  }
}

void WorkspaceModel::addWorkspace(WorkspaceInstance *instance) {
  m_instances.append(instance);
  emit workspaceAdded(instance);
  emit valuesChanged();
}

void WorkspaceModel::removeWorkspace(WorkspaceInstance *instance) {
  auto it = std::ranges::find(m_instances, instance);
  if (it == m_instances.end()) return;

  m_instances.erase(it);
  emit workspaceRemoved(*it);
  emit valuesChanged();
}

// WorkspaceModelProxy
WorkspaceModelProxy::WorkspaceModelProxy(QObject *parent)
    : QAbstractListModel(parent) {}

int WorkspaceModelProxy::rowCount(const QModelIndex &index) const {
  return index.isValid() ? 0 : static_cast<int>(m_instances.size());
}

QHash<int, QByteArray> WorkspaceModelProxy::roleNames() const {
  return {
      {Roles::ModelDataRole, "modelData"}
  };
}

QVariant WorkspaceModelProxy::data(const QModelIndex &index, int role) const {
  if (!index.isValid()) return {};

  if (role == Roles::ModelDataRole) {
    return QVariant::fromValue(m_instances.at(index.row()));
  }

  return {};
}

WorkspaceModel *WorkspaceModelProxy::parentModel() { return m_parent; }

void WorkspaceModelProxy::setParentModel(WorkspaceModel *value) {
  if (m_parent == value) return;

  m_parent = value;

  if (value) {
    QObject::connect(value, &WorkspaceModel::workspaceAdded, this,
                     &WorkspaceModelProxy::onWorkspaceAdded);
    QObject::connect(value, &WorkspaceModel::workspaceRemoved, this,
                     &WorkspaceModelProxy::onWorkspaceRemoved);
    QObject::connect(value, &WorkspaceModel::modelReset, this,
                     &WorkspaceModelProxy::onModelReset);
    QObject::connect(value, &WorkspaceModel::workspaceUpdated, this,
                     &WorkspaceModelProxy::evalWorkspaceUpdate);
  }

  apply();
  emit parentModelChanged();
}

WorkspaceFiltererBase *WorkspaceModelProxy::filterer() {
  return m_filter.get();
}

void WorkspaceModelProxy::setFilterer(WorkspaceFiltererBase *value) {
  if (m_filter == value) return;
  m_filter = value;
  apply();
  emit filtererChanged();
}

WorkspaceSortererBase *WorkspaceModelProxy::sorterer() {
  return m_sorter.get();
}

void WorkspaceModelProxy::setSorterer(WorkspaceSortererBase *value) {
  if (m_sorter == value) return;
  m_sorter = value;
  apply();
  emit filtererChanged();
}

void WorkspaceModelProxy::apply() {
  beginResetModel();
  if (m_parent) {
    const auto                 plist = m_parent->values();
    QList<WorkspaceInstance *> staging;
    staging.reserve(plist.size());

    for (const auto &instance : plist) {
      const bool shouldFilter =
          m_filter ? m_filter->shouldFilter(instance) : false;

      if (shouldFilter) continue;

      if (!m_sorter) {
        m_instances.append(instance);
      } else {
        auto idx = 0;
        while (idx < m_instances.size()) {
          if (m_sorter->compare(instance, m_instances.at(idx))) break;
          idx++;
        }
        m_instances.insert(idx, instance);
      }
    }

    if (m_instances != staging) {
      m_instances = std::move(staging);
    }
  } else {
    m_instances.clear();
  }
  endResetModel();

  emit valuesChanged();
}

QQmlListProperty<WorkspaceInstance> WorkspaceModelProxy::values() {
  return QQmlListProperty<WorkspaceInstance>(
      this, &m_instances, &WorkspaceModelProxy::qmllist_count,
      &WorkspaceModelProxy::qmllist_at);
}

WorkspaceInstance *
WorkspaceModelProxy::qmllist_at(QQmlListProperty<WorkspaceInstance> *prop,
                                qsizetype                            index) {
  return static_cast<QList<WorkspaceInstance *> *>(prop->data)->at(index);
}

qsizetype
WorkspaceModelProxy::qmllist_count(QQmlListProperty<WorkspaceInstance> *prop) {
  return static_cast<QList<WorkspaceInstance *> *>(prop->data)->size();
}

void WorkspaceModelProxy::evalWorkspaceUpdate(WorkspaceInstance *instance,
                                              WorkspacePropChange::Flag flags) {
  if (!m_filter) return;
  if (!m_filter->listeners().testFlag(flags)) return;

  const bool shouldFilter = m_filter->shouldFilter(instance);
  auto       idx          = static_cast<int>(m_instances.indexOf(instance));

  if (shouldFilter && idx != -1) {
    beginRemoveRows({}, idx, idx);
    m_instances.removeAt(idx);
    endRemoveRows();

    emit valuesChanged();
  } else if (!shouldFilter && idx == -1) {
    int ii = m_sorter ? 0 : static_cast<int>(m_instances.size());
    if (m_sorter) {
      while (ii < m_instances.size()) {
        if (m_sorter->compare(instance, m_instances.at(ii))) break;
        ii++;
      }
    }
    beginInsertRows({}, ii, ii);
    m_instances.insert(ii, instance);
    endInsertRows();

    emit valuesChanged();
  }
}

void WorkspaceModelProxy::onWorkspaceAdded(WorkspaceInstance *instance) {
  const auto plist        = m_parent->values();
  const bool shouldFilter = m_filter ? m_filter->shouldFilter(instance) : false;

  if (shouldFilter) return;

  int idx = m_sorter ? 0 : static_cast<int>(m_instances.size());
  if (m_sorter) {
    while (idx < m_instances.size()) {
      if (m_sorter->compare(instance, m_instances.at(idx))) break;
      idx++;
    }
  }
  beginInsertRows({}, idx, idx);
  m_instances.insert(idx, instance);
  endInsertRows();

  emit valuesChanged();
}

void WorkspaceModelProxy::onWorkspaceRemoved(WorkspaceInstance *instance) {
  const auto plist = m_parent->values();
  auto       idx   = static_cast<int>(m_instances.indexOf(instance));

  if (idx != -1) {
    beginRemoveRows({}, idx, idx);
    m_instances.removeAt(idx);
    endRemoveRows();

    emit valuesChanged();
  }
}

void WorkspaceModelProxy::onModelReset() { apply(); }

} // namespace ns
