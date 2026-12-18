#include "compositor_support.h"

namespace ns::wayland {
CompositorData::CompositorData(CompositorSupport compositor)
    : m_activeCompositor(compositor) {
  using enum CompositorSupport;
  switch (compositor) {
  case Hyprland: m_specs = std::make_unique<HyprSpecs>(); break;
  default:       m_specs = std::make_unique<GenericWaylandSpecs>(); break;
  }
}

CompositorData::~CompositorData() = default;

CompositorSupport CompositorData::current() const { return m_activeCompositor; }

ICompositorSpecs *CompositorData::specs() const { return m_specs.get(); }

constexpr Compositor::Enum
CompositorData::supportFor(CompositorFeatureSupport feature) const {
  using enum CompositorFeatureSupport;
  // NOLINTBEGIN (bugprone-branch-clone)
  switch (feature) {
  case ToplevelActivation:     return Compositor::Hyprland;
  case ToplevelFocusNotify:    return Compositor::Hyprland;
  case MapToplevelToWorkspace: return Compositor::Hyprland;
  case KeyboardLayoutSupport:  return Compositor::Hyprland;
  }
  // NOLINTEND (bugprone-branch-clone)

  return Compositor::None;
}

bool CompositorData::hasSupportFor(CompositorFeatureSupport feature) const {
  if (m_activeCompositor == CompositorSupport::None) return false;
  return (supportFor(feature) & m_activeCompositor) == m_activeCompositor;
}

} // namespace ns::wayland
