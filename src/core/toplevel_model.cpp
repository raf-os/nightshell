#include "toplevel_model.h"

#include <algorithm>
#include <iterator>

#include "ns_core_debug.h"
#include "toplevel_handle.h"
#include "toplevel_manager.h"

namespace ns {
GlobalToplevelModel::GlobalToplevelModel(
    wayland::toplevels::ToplevelManager *manager,
    wayland::CompositorData *compositorData, QObject *parent)
    : AbstractToplevelModel(
          compositorData->hasSupportFor(
              wayland::CompositorFeatureSupport::ToplevelFocusNotify),
          parent),
      m_manager(manager), m_compositor(compositorData) {
  // Create initial toplevels
  for (auto [id, toplevel] : m_manager->toplevels().asKeyValueRange()) {
    onToplevelCreated(toplevel);
  }

  // Connect signals to manager
  QObject::connect(m_manager,
                   &wayland::toplevels::ToplevelManager::toplevelCreated, this,
                   &GlobalToplevelModel::onToplevelCreated);
  QObject::connect(m_manager,
                   &wayland::toplevels::ToplevelManager::toplevelDestroyed,
                   this, &GlobalToplevelModel::onToplevelRemoved);
}

bool GlobalToplevelModel::canActivate() const {
  Q_ASSERT(m_compositor != nullptr);

  return m_compositor->hasSupportFor(
      wayland::CompositorFeatureSupport::ToplevelActivation);
}

QHash<AbstractToplevelModel::handle_t *, ToplevelInstance *>
GlobalToplevelModel::handleMap() const {
  return m_handleMap;
}

void GlobalToplevelModel::onToplevelCreated(handle_t *handle) {
  auto *h = new ToplevelInstance(handle, this);
  h->onAtomicUpdate();
  AbstractToplevelModel::insertToplevel(h);
  m_handleMap.insert(handle, h);
}

void GlobalToplevelModel::onToplevelRemoved(handle_t *handle) {
  auto it = m_handleMap.find(handle);

  if (it == m_handleMap.end()) {
    qCWarning(NS_LOG_CORE)
        << "GlobalToplevelModel: Handle" << handle
        << "was destroyed, yet it was not mapped in the lookup table.";
    return;
  }

  auto inst = it.value();
  AbstractToplevelModel::removeToplevel(inst);
  m_handleMap.erase(it);
  inst->deleteLater();
}

// AbstractToplevelModel
AbstractToplevelModel::AbstractToplevelModel(bool     autoArrangeOnFocus,
                                             QObject *parent)
    : QObject(parent), m_autoArrangeOnFocus((autoArrangeOnFocus)) {}

QQmlListProperty<ToplevelInstance> AbstractToplevelModel::qmlValues() {
  return QQmlListProperty<ToplevelInstance>(
      this, &m_toplevels, &AbstractToplevelModel::qmllist_count,
      &AbstractToplevelModel::qmllist_at);
}

QList<ToplevelInstance *> AbstractToplevelModel::values() const {
  return m_toplevels;
}

void AbstractToplevelModel::onToplevelFocused() {
  auto tl = static_cast<ToplevelInstance *>(sender());
  emit toplevelFocused(tl);
  moveToTop(tl);
}

void AbstractToplevelModel::onToplevelDestroyed() {
  auto tl = static_cast<ToplevelInstance *>(sender());
  removeToplevel(tl);
}

QList<ToplevelInstance *>::const_reference
AbstractToplevelModel::valueAt(qsizetype index) {
  return m_toplevels.at(index);
}

void AbstractToplevelModel::moveToTop(ToplevelInstance *instance) {
  auto it = std::ranges::find(m_toplevels, instance);
  if (it == m_toplevels.end()) return;

  auto idx = std::distance(m_toplevels.begin(), it);
  moveToplevel(idx, 0);
}

void AbstractToplevelModel::clearToplevels() {
  m_toplevels.clear();
  modelReset();
  emit valuesChanged();
}

qsizetype AbstractToplevelModel::size() const { return m_toplevels.size(); }

bool AbstractToplevelModel::hasIndex(qsizetype idx) const {
  return idx >= 0 && idx < m_toplevels.size();
}

void AbstractToplevelModel::moveToplevel(qsizetype from, qsizetype to) {
  if (!hasIndex(from) || !hasIndex(to)) return;

  emit toplevelAboutToMove(from, to);
  m_toplevels.move(from, to);
  emit toplevelMoved(from, to);
}

bool AbstractToplevelModel::removeAt(qsizetype idx) {
  if (!hasIndex(idx)) return false;

  auto instance = m_toplevels.at(idx);

  m_toplevels.removeAt(idx);
  emit toplevelRemoved(instance);
  emit valuesChanged();
  return true;
}

qsizetype
AbstractToplevelModel::qmllist_count(QQmlListProperty<ToplevelInstance> *prop) {

  return static_cast<QList<ToplevelInstance *> *>(prop->data)->size();
}

ToplevelInstance *
AbstractToplevelModel::qmllist_at(QQmlListProperty<ToplevelInstance> *prop,
                                  qsizetype                           index) {
  return static_cast<QList<ToplevelInstance *> *>(prop->data)->at(index);
}

void AbstractToplevelModel::insertToplevel(ToplevelInstance *instance) {
  QObject::connect(instance, &QObject::destroyed, this,
                   &AbstractToplevelModel::onToplevelDestroyed);
  if (m_autoArrangeOnFocus) {
    QObject::connect(instance, &ToplevelInstance::focused, this,
                     &AbstractToplevelModel::onToplevelFocused);
  }
  m_toplevels.append(instance);
  emit toplevelAdded(size() - 1);
  emit valuesChanged();
}

void AbstractToplevelModel::removeToplevel(ToplevelInstance *instance) {
  auto idx = m_toplevels.indexOf(instance);
  if (idx == -1) return;

  QObject::disconnect(instance, nullptr, this, nullptr);

  m_toplevels.removeAt(idx);
  emit toplevelRemoved(instance);
  emit valuesChanged();
}

ToplevelModelProxy::ToplevelModelProxy(QObject *parent)
    : QAbstractListModel(parent) {}

int ToplevelModelProxy::rowCount(const QModelIndex &parent) const {
  if (parent.isValid()) return 0;
  return static_cast<int>(m_toplevels.size());
}

QHash<int, QByteArray> ToplevelModelProxy::roleNames() const {
  return {
      {Roles::ModelData, "modelData"}
  };
}

QVariant ToplevelModelProxy::data(const QModelIndex &index, int role) const {
  if (!index.isValid()) return {};
  if (!m_parentModel) return {};

  if (role == Roles::ModelData) {
    auto inst = m_toplevels.at(index.row());
    return QVariant::fromValue(inst);
  }

  return {};
}

AbstractToplevelModel *ToplevelModelProxy::parentModel() const {
  return m_parentModel.get();
}

void ToplevelModelProxy::setParentModel(AbstractToplevelModel *model) {
  if (m_parentModel.get() == model) return;

  if (m_parentModel) {
    QObject::disconnect(m_parentModel.get(), nullptr, this, nullptr);
  }

  m_parentModel = model;

  if (model) {
    QObject::connect(model, &AbstractToplevelModel::toplevelAdded, this,
                     &ToplevelModelProxy::onToplevelAdded);
    QObject::connect(model, &AbstractToplevelModel::toplevelRemoved, this,
                     &ToplevelModelProxy::onToplevelRemoved);
    QObject::connect(model, &AbstractToplevelModel::modelReset, this,
                     &ToplevelModelProxy::onModelReset);
  }

  emit parentModelChanged();

  apply();
}

void ToplevelModelProxy::onToplevelAdded(qsizetype index) {
  auto inst = m_parentModel->valueAt(index);
  auto idx  = static_cast<int>(m_toplevels.size());
  beginInsertRows({}, idx, idx);
  m_toplevels.append(inst);
  endInsertRows();
}

void ToplevelModelProxy::onToplevelRemoved(ToplevelInstance *instance) {

  auto it = std::ranges::find(m_toplevels, instance);

  if (it == m_toplevels.end()) return;
  auto idx = static_cast<int>(std::distance(m_toplevels.begin(), it));
  beginRemoveRows({}, idx, idx);
  m_toplevels.erase(it);
  endRemoveRows();
}

void ToplevelModelProxy::onModelReset() {
  beginResetModel();
  m_toplevels.clear();
  endResetModel();
}

void ToplevelModelProxy::apply() {
  beginResetModel();
  m_toplevels.clear();

  if (!m_parentModel) {
    endResetModel();
    return;
  }

  for (qsizetype i = 0; i < m_parentModel->size(); i++) {
    const auto inst = m_parentModel->valueAt(i);
    m_toplevels.append(inst);
  }

  endResetModel();
}

} // namespace ns
