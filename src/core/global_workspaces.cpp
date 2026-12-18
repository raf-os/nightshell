#include "global_workspaces.h"

#include <algorithm>

#include <QtWaylandClient>

#include "ns_core_debug.h"
#include "screen_info.h"
#include "workspace_group.h"
#include "workspace_handle.h"
#include "workspace_instance.h"
#include "workspace_manager.h"

namespace ns {
GlobalWorkspaceModel::GlobalWorkspaceModel(manager_t *manager, QObject *parent)
    : WorkspaceModel(parent), m_manager(manager) {
  QObject::connect(manager, &manager_t::workspacesAdded, this,
                   &GlobalWorkspaceModel::onWorkspacesAdded);
  QObject::connect(manager, &manager_t::workspaceRemoved, this,
                   &GlobalWorkspaceModel::onWorkspaceRemoved);
  QObject::connect(manager, &manager_t::atomicUpdate, this,
                   &GlobalWorkspaceModel::onAtomicUpdate);

  for (auto &workspace : m_manager->workspaces()) {
    auto inst = createWorkspace(workspace);
    WorkspaceModel::addWorkspaceDirect(inst);

    emit WorkspaceModel::modelReset();
  }
}

void GlobalWorkspaceModel::screensChanged(const QList<ScreenInfo *> &screens) {
  m_screens = screens;

  if (m_pendingScreens.size() > 0) {
    QList<ScreenInfo *> pending;

    for (auto &screen : screens) {
      auto wlo = static_cast<::wl_output *>(screen->handle());
      if (m_pendingScreens.contains(wlo)) {
        pending.append(screen);
      }
    }

    if (pending.size() > 0) {
      iterateScreens(pending);
      m_pendingScreens.clear();
      m_pendingScreens.squeeze();
      emit atomicUpdate();
    }
  }
}

void GlobalWorkspaceModel::onAtomicUpdate() {
  for (auto &instance : m_stagingWorkspaces) {
    instance->atomicUpdate();
    WorkspaceModel::addWorkspace(instance);
  }
  m_stagingWorkspaces.clear();
  m_stagingWorkspaces.squeeze();

  for (auto &instance : values()) {
    instance->atomicUpdate();
  }

  iterateScreens(m_screens);

  emit atomicUpdate();
}

void GlobalWorkspaceModel::onWorkspaceDestroyed() {
  auto wp = static_cast<WorkspaceInstance *>(sender());
  if (!wp) return;

  removeWorkspace(wp);
}

void GlobalWorkspaceModel::onWorkspacesAdded(
    const QList<handle_t *> &workspaces) {
  m_stagingWorkspaces.reserve(workspaces.size());

  for (const auto &workspace : workspaces) {
    auto inst = createWorkspace(workspace);
    m_stagingWorkspaces.append(inst);
  }
}

void GlobalWorkspaceModel::onWorkspaceRemoved(handle_t *handle) {
  auto it = std::ranges::find(values().begin(), values().end(), handle,
                              &WorkspaceInstance::workspaceHandle);
  if (it == values().end()) {
    return;
  }

  QObject::disconnect(*it, nullptr, this, nullptr);
  WorkspaceModel::removeWorkspace(*it);
}

void GlobalWorkspaceModel::onWorkspaceScreensChanged() {
  auto inst = static_cast<WorkspaceInstance *>(sender());
  assignScreensToWorkspace(inst);
}

WorkspaceInstance *GlobalWorkspaceModel::createWorkspace(handle_t *handle) {
  auto inst = new WorkspaceInstance(handle, this);

  QObject::connect(inst, &QObject::destroyed, this,
                   &GlobalWorkspaceModel::onWorkspaceDestroyed);

  return inst;
}

void GlobalWorkspaceModel::assignScreensToWorkspace(
    WorkspaceInstance *instance) {
  instance->clearScreens();
  auto handle = instance->workspaceHandle();

  // for (auto &output : handle->outputs()) {
  //   auto it = std::ranges::find_if(m_screens, [&output](ScreenInfo *info) {
  //     return static_cast<::wl_output *>(info->handle()) == output;
  //   });
  //
  //   if (it != m_screens.end()) {
  //     instance->appendScreen(*it);
  //   }
  // }

  emit WorkspaceModel::workspaceUpdated(instance, WorkspacePropChange::Screens);
}

WorkspaceInstance *GlobalWorkspaceModel::addWorkspace(handle_t *handle) {
  auto inst = createWorkspace(handle);
  WorkspaceModel::addWorkspace(inst);

  return inst;
}

void GlobalWorkspaceModel::iterateScreens(const QList<ScreenInfo *> &screens) {
  const auto groups = m_manager->groups();

  for (auto &group : groups) {
    const auto outputs = group->outputs();
    for (auto &output : outputs) {
      auto it =
          std::ranges::find_if(m_screens, [&output](ScreenInfo *s) -> bool {
            return static_cast<::wl_output *>(s->handle()) == output;
          });

      if (it == m_screens.end()) {
        m_pendingScreens.append(output);
      }
    }
  }

  for (auto &screen : m_screens) {
    QList<WorkspaceInstance *> wlist;
    wlist.reserve(size());

    auto      *wlo              = static_cast<::wl_output *>(screen->handle());
    const auto screenWorkspaces = screen->workspaces()->values();

    // Map to WorkspaceInstances
    for (auto &group : groups) {
      const auto outputs = group->outputs();
      const auto handles = group->handles();

      if (outputs.contains(wlo)) {
        const auto list = values();
        for (auto &handle : handles) {
          auto it =
              std::ranges::find_if(list.constBegin(), list.constEnd(),
                                   [&handle](WorkspaceInstance *inst) -> bool {
                                     return handle == inst->workspaceHandle();
                                   });
          if (it == list.constEnd()) continue;

          wlist.append(*it);
        }
      }
    }

    // remove invalid
    screen->workspaces()->removeIf(
        [&wlist](WorkspaceInstance *instance) -> bool {
          return !wlist.contains(instance);
        });

    // add missing
    for (auto &workspace : wlist) {
      if (!screenWorkspaces.contains(workspace)) {
        screen->attachWorkspace(workspace);
      }
    }
  }
}

} // namespace ns
