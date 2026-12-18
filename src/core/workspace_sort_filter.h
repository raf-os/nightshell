#pragma once

#include <QObject>
#include <QtQmlIntegration>

#include "screen_info.h"
#include "workspace_instance.h"
#include "workspace_model.h"

namespace ns {
class WorkspaceSortererAlphabetical : public WorkspaceSortererBase {
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(SortRole role READ role WRITE setRole NOTIFY roleChanged)

public:
  enum SortRole { Id, Name };
  Q_ENUM(SortRole)

  [[nodiscard]] SortRole role() const { return m_role; }

  void setRole(SortRole value) {
    if (m_role == value) return;
    m_role = value;
    emit methodChanged();
  }

  bool compare(WorkspaceInstance *lhs, WorkspaceInstance *rhs) const override {
    bool cmp = false;
    switch (m_role) {
    case Id:   cmp = lhs->id().localeAwareCompare(rhs->id()) < 0; break;
    case Name: cmp = lhs->name().localeAwareCompare(rhs->name()) < 0; break;
    }
    return (order() == WorkspaceSortererBase::Ascending) ? cmp : !cmp;
  }

signals:
  void roleChanged(); // dummy signal

private:
  SortRole m_role = SortRole::Id;
};

class WorkspaceFilterScreen : public WorkspaceFiltererBase {
  Q_OBJECT
  QML_ELEMENT

  Q_PROPERTY(
      ns::ScreenInfo *screen READ screen WRITE setScreen NOTIFY screenChanged)

public:
  bool shouldFilter(WorkspaceInstance *instance) const override {
    return !instance->screens().contains(m_screen);
  }

  [[nodiscard]] WorkspacePropChange::Flags listeners() const override {
    return WorkspacePropChange::Screens;
  }

  [[nodiscard]] ns::ScreenInfo *screen() const { return m_screen; }

  void setScreen(ns::ScreenInfo *screen) {
    if (m_screen == screen) return;
    m_screen = screen;
    emit filterChanged();
  }

signals:
  void screenChanged(); // dummy signal

private:
  ScreenInfo *m_screen = nullptr;
};
} // namespace ns
