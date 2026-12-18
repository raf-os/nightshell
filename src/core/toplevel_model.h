#pragma once
#include <QAbstractListModel>
#include <QHash>
#include <QList>
#include <QObject>
#include <QQmlListProperty>
#include <QtQmlIntegration>
#include <QtTypes>

#include "compositor_support.h"
#include "toplevel_instance.h"

namespace ns::wayland::toplevels {
class ToplevelManager;
class ToplevelHandle;
}; // namespace ns::wayland::toplevels

namespace ns {
class AbstractToplevelModel : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(ToplevelModel)
  QML_UNCREATABLE("")

  Q_PROPERTY(qsizetype size READ size NOTIFY valuesChanged)
  Q_PROPERTY(QQmlListProperty<ns::ToplevelInstance> values READ qmlValues NOTIFY
                 valuesChanged)

  Q_MOC_INCLUDE("toplevel_handle.h")
  Q_MOC_INCLUDE("toplevel_manager.h")

public:
  using handle_t = ns::wayland::toplevels::ToplevelHandle;

  explicit AbstractToplevelModel(bool     autoArrangeOnFocus = false,
                                 QObject *parent             = nullptr);

  [[nodiscard]] QQmlListProperty<ToplevelInstance> qmlValues();
  [[nodiscard]] QList<ToplevelInstance *>          values() const;
  [[nodiscard]] QList<ToplevelInstance *>::const_reference
                          valueAt(qsizetype index);
  [[nodiscard]] qsizetype size() const;
  [[nodiscard]] bool      hasIndex(qsizetype idx) const;

  void moveToplevel(qsizetype from, qsizetype to);
  bool removeAt(qsizetype idx);

  static ToplevelInstance *qmllist_at(QQmlListProperty<ToplevelInstance> *prop,
                                      qsizetype index);
  static qsizetype qmllist_count(QQmlListProperty<ToplevelInstance> *prop);

public slots:
  void insertToplevel(ToplevelInstance *instance);
  void removeToplevel(ToplevelInstance *instance);
  void moveToTop(ToplevelInstance *instance);
  void clearToplevels();

signals:
  void toplevelAdded(qsizetype index);
  void toplevelRemoved(ToplevelInstance *instance);
  void toplevelAboutToMove(qsizetype from, qsizetype to);
  void toplevelMoved(qsizetype from, qsizetype to);
  void toplevelFocused(ToplevelInstance *instance);
  void modelReset();
  void valuesChanged();

private slots:
  void onToplevelFocused();
  void onToplevelDestroyed();

private:
  QList<ToplevelInstance *> m_toplevels;
  const bool                m_autoArrangeOnFocus;
};

class GlobalToplevelModel : public AbstractToplevelModel {
  Q_OBJECT
  QML_NAMED_ELEMENT(GlobalToplevelModel)
  QML_UNCREATABLE("Provided by ShellGlobal")

  Q_PROPERTY(bool canActivate READ canActivate CONSTANT)

public:
  explicit GlobalToplevelModel(wayland::toplevels::ToplevelManager *manager,
                               wayland::CompositorData *compositorData,
                               QObject                 *parent = nullptr);

  [[nodiscard]] bool                                  canActivate() const;
  [[nodiscard]] QHash<handle_t *, ToplevelInstance *> handleMap() const;

private slots:
  void onToplevelCreated(handle_t *handle);
  void onToplevelRemoved(handle_t *handle);

private:
  wayland::toplevels::ToplevelManager *m_manager    = nullptr;
  wayland::CompositorData             *m_compositor = nullptr;

  QHash<handle_t *, ToplevelInstance *> m_handleMap; // lookup table
};

class ToplevelModelProxy : public QAbstractListModel {
  Q_OBJECT
  QML_ELEMENT

public:
  explicit ToplevelModelProxy(QObject *parent = nullptr);

  enum Roles { ModelData = Qt::UserRole };

  [[nodiscard]] int rowCount(const QModelIndex &parent) const override;
  [[nodiscard]] QHash<int, QByteArray> roleNames() const override;
  [[nodiscard]] QVariant               data(const QModelIndex &index,
                                            int                role) const override;

  [[nodiscard]] AbstractToplevelModel *parentModel() const;
  void setParentModel(AbstractToplevelModel *model);

public slots:
  void onToplevelAdded(qsizetype index);
  void onToplevelRemoved(ToplevelInstance *instance);
  void onModelReset();

signals:
  void parentModelChanged();

private:
  QList<ToplevelInstance *>       m_toplevels;
  QPointer<AbstractToplevelModel> m_parentModel = nullptr;

  void apply();
};
} // namespace ns
