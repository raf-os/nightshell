#include "active_toplevel_viewer.h"

#include <algorithm>

#include <QMetaObject>
#include <QTimer>

#include "compositor_support.h"

namespace ns {
static constexpr int CREATION_DEBOUNCE_INTERVAL = 100;

ActiveToplevelViewer::ActiveToplevelViewer(QObject *parent) : QObject(parent) {}

void ActiveToplevelViewer::componentComplete() {
  // Toplevel data arrives at unpredictable intervals, so we wait a small amount
  // of time to let things settle and prevent the UI to flash several different
  // values
  QTimer::singleShot(CREATION_DEBOUNCE_INTERVAL, this, [this] {
    m_completed = true;
    emit readyChanged();
    if (m_toplevelModel && m_toplevelModel->size() > 0) {
      onModelToplevelCreated(m_toplevelModel->size() - 1);
    }
  });

  if (!m_shellGlobal) return;
}

ShellGlobal *ActiveToplevelViewer::shellGlobal() { return m_shellGlobal; }

void ActiveToplevelViewer::setShellGlobal(ShellGlobal *value) {
  if (m_shellGlobal == value) return;

  m_shellGlobal = value;

  if (value) {
    auto cData            = value->compositor();
    m_toplevelFocusNotify = cData->hasSupportFor(
        wayland::CompositorFeatureSupport::ToplevelFocusNotify);

    m_toplevelPerWorkspace =
        cData->hasSupportFor(
            wayland::CompositorFeatureSupport::MapToplevelToWorkspace) &&
        m_toplevelFocusNotify;

    if (!m_toplevelFocusNotify) {
      // absolutely nothing can be done
    } else if (!m_toplevelPerWorkspace) {
      connectToModel(value->globalToplevels());
    } else if (m_toplevelPerWorkspace && m_workspaceModel) {
      if (m_workspaceModel && !m_initialized && value) {
        QObject::connect(value->globalWorkspaces(),
                         &GlobalWorkspaceModel::atomicUpdate, this,
                         &ActiveToplevelViewer::onAtomicUpdate);
        m_initialized = true;
        onAtomicUpdate();
      }
    }
  }

  emit shellGlobalChanged();
}

WorkspaceModel *ActiveToplevelViewer::model() { return m_workspaceModel; }

void ActiveToplevelViewer::setModel(WorkspaceModel *value) {
  if (m_workspaceModel == value) return;

  m_workspaceModel = value;
  emit modelChanged();

  if (m_shellGlobal && m_workspaceModel && m_toplevelPerWorkspace) {
    QObject::connect(m_shellGlobal->globalWorkspaces(),
                     &GlobalWorkspaceModel::atomicUpdate, this,
                     &ActiveToplevelViewer::onAtomicUpdate);
    m_initialized = true;
    onAtomicUpdate();
  }
}

bool ActiveToplevelViewer::ready() const { return m_completed; }

ToplevelInstance *ActiveToplevelViewer::toplevel() { return m_toplevel.get(); }

void ActiveToplevelViewer::onAtomicUpdate() {
  const auto workspaces = m_workspaceModel->values();

  auto it = std::ranges::find_if(workspaces, [](WorkspaceInstance *instance) {
    return instance->isActive();
  });

  if (it == workspaces.end()) {
    if (m_toplevelModel) {
      QObject::disconnect(m_toplevelModel, nullptr, this, nullptr);
    }
    m_toplevelModel = nullptr;
  } else {
    connectToModel((*it)->toplevels());
  }
}

void ActiveToplevelViewer::onToplevelDestroyed() {
  if (!m_toplevelModel || m_toplevelModel->size() == 0) {
    setToplevel(nullptr);
    return;
  }

  setToplevel(m_toplevelModel->valueAt(0));
}

void ActiveToplevelViewer::onModelToplevelCreated(qsizetype idx) {
  if (!m_completed) return;
  setToplevel(m_toplevelModel->valueAt(idx));
}

void ActiveToplevelViewer::onModelToplevelRemoved(ToplevelInstance *instance) {
  if (instance == m_toplevel.get()) {
    if (m_toplevelModel->size() == 0) setToplevel(nullptr);
    else setToplevel(m_toplevelModel->valueAt(0));
  }
}

void ActiveToplevelViewer::onModelToplevelMoved(qsizetype from, qsizetype to) {
  if (to > 0) return;
  setToplevel(m_toplevelModel->valueAt(0));
}

void ActiveToplevelViewer::connectToModel(AbstractToplevelModel *model) {
  if (!m_shellGlobal) return;
  if (model == m_toplevelModel.get()) return;

  if (m_toplevelModel) {
    QObject::disconnect(m_toplevelModel, nullptr, this, nullptr);
  }

  m_toplevelModel = model;
  if (!model) return;

  QObject::connect(model, &AbstractToplevelModel::toplevelAdded, this,
                   &ActiveToplevelViewer::onModelToplevelCreated);
  QObject::connect(model, &AbstractToplevelModel::toplevelRemoved, this,
                   &ActiveToplevelViewer::onModelToplevelRemoved);
  QObject::connect(model, &AbstractToplevelModel::toplevelMoved, this,
                   &ActiveToplevelViewer::onModelToplevelMoved);

  if (m_toplevelPerWorkspace) {
    auto globalModel = m_shellGlobal->globalWorkspaces();
    if (globalModel) {
      QObject::connect(globalModel, &GlobalWorkspaceModel::atomicUpdate, this,
                       &ActiveToplevelViewer::onAtomicUpdate);
    }
  }

  if (model->size() > 0) {
    setToplevel(model->valueAt(0));
  } else {
    setToplevel(nullptr);
  }
}

void ActiveToplevelViewer::setToplevel(ToplevelInstance *toplevel) {
  if (m_toplevel.get() == toplevel) return;

  if (m_toplevel) {
    QObject::disconnect(m_toplevel, nullptr, this, nullptr);
  }

  m_toplevel = toplevel;

  if (toplevel) {
    QObject::connect(toplevel, &QObject::destroyed, this,
                     &ActiveToplevelViewer::onToplevelDestroyed);
  }

  emit toplevelChanged();
}

} // namespace ns
