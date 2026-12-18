#pragma once

#include <cstdint>

#include <QFlags>
#include <QObject>

namespace ns {
namespace WorkspaceCapabilities {
Q_NAMESPACE

enum Flag : uint8_t {
  None       = 0,
  Activate   = 1 << 0,
  Deactivate = 1 << 1,
  Remove     = 1 << 2,
  Assign     = 1 << 3
};

Q_DECLARE_FLAGS(Flags, Flag)
Q_FLAG_NS(Flags)
Q_DECLARE_OPERATORS_FOR_FLAGS(Flags)
}; // namespace WorkspaceCapabilities

namespace WorkspaceState {
Q_NAMESPACE

enum Flag : uint8_t {
  None   = 0,
  Active = 1 << 0,
  Urgent = 1 << 1,
  Hidden = 1 << 2
};

Q_DECLARE_FLAGS(Flags, Flag)
Q_FLAG_NS(Flags)
Q_DECLARE_OPERATORS_FOR_FLAGS(Flags)
}; // namespace WorkspaceState

namespace WorkspaceGroupCapabilities {
Q_NAMESPACE

enum Flag : uint8_t { None = 0, CreateWorkspace = 1 << 0 };

Q_DECLARE_FLAGS(Flags, Flag)
Q_FLAG_NS(Flags)
Q_DECLARE_OPERATORS_FOR_FLAGS(Flags)
}; // namespace WorkspaceGroupCapabilities
} // namespace ns
