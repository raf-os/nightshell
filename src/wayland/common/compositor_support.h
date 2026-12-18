#pragma once

#include <cstdint>
#include <memory>

#include <QByteArrayView>
#include <QList>
#include <QObject>

namespace ns::wayland {
namespace Compositor {
Q_NAMESPACE

enum Enum : uint32_t { // NOLINT
  None     = 0,
  Hyprland = 1 << 0
};

Q_ENUM_NS(Enum)
} // namespace Compositor

enum class CompositorFeatureSupport : uint32_t {
  ToplevelActivation,
  ToplevelFocusNotify,
  MapToplevelToWorkspace,
  KeyboardLayoutSupport
};

using CompositorSupport = Compositor::Enum;

class ICompositorSpecs {
public:
  virtual ~ICompositorSpecs() = default;

  [[nodiscard]] virtual constexpr QByteArrayView name() const = 0;
};

class GenericWaylandSpecs : public ICompositorSpecs {
public:
  ~GenericWaylandSpecs() override = default;

  [[nodiscard]] constexpr QByteArrayView name() const override {
    return "Generic Wayland Compositor";
  }
};

class HyprSpecs : public ICompositorSpecs {
public:
  ~HyprSpecs() override = default;

  [[nodiscard]] constexpr QByteArrayView name() const override {
    return "Hyprland";
  }
};

class CompositorData {
public:
  explicit CompositorData(CompositorSupport compositor);
  ~CompositorData();

  [[nodiscard]] CompositorSupport current() const;
  [[nodiscard]] ICompositorSpecs *specs() const;

  [[nodiscard]] constexpr Compositor::Enum
                     supportFor(CompositorFeatureSupport feature) const;
  [[nodiscard]] bool hasSupportFor(CompositorFeatureSupport feature) const;

private:
  CompositorSupport                 m_activeCompositor;
  std::unique_ptr<ICompositorSpecs> m_specs = nullptr;
};
} // namespace ns::wayland
