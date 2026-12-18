#pragma once

#include "gamemode.h"
#include "hypr_toplevel_manager.h"
#include "shell_global.h"

namespace ns::wayland::hyprland {
class HyprlandPrivate {
public:
  ns::ShellGlobal            *shellGlobal         = nullptr;
  ns::services::Gamemode     *gamemodeService     = nullptr;
  HyprToplevelMappingManager *hyprToplevelManager = nullptr;
};
} // namespace ns::wayland::hyprland
