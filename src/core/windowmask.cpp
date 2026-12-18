#include "windowmask.h"

namespace ns {
WindowMask::WindowMask(QObject *parent) : QObject(parent) {}

QQmlListProperty<WindowMask> WindowMask::data() {
  // clang-format off
  return QQmlListProperty<WindowMask>(this, &m_data,
    &WindowMask::dataAppend,
    &WindowMask::dataCount,
    &WindowMask::dataAt,
    &WindowMask::dataClear,
    &WindowMask::dataReplace,
    &WindowMask::dataRemoveLast
  );
  // clang-format on
}

bool WindowMask::isEmpty() const {
  return m_x == 0 && m_y == 0 && m_width == 0 && m_height == 0;
}

WindowMask::Intersection WindowMask::method() const { return m_method; }

void WindowMask::setMethod(WindowMask::Intersection value) {
  if (m_method == value) return;

  m_method = value;
  markAsDirty();
}

qint32 WindowMask::x() const { return m_x; }

void WindowMask::setX(qint32 value) {
  if (value == m_x) return;

  m_x = value;
  emit xChanged();
  markAsDirty();
}

qint32 WindowMask::y() const { return m_y; }

void WindowMask::setY(qint32 value) {
  if (value == m_y) return;

  m_y = value;
  emit yChanged();
  markAsDirty();
}

qint32 WindowMask::width() const { return m_width; }

void WindowMask::setWidth(qint32 value) {
  if (value == m_width) return;

  m_width = value;
  emit widthChanged();
  markAsDirty();
}

qint32 WindowMask::height() const { return m_height; }

void WindowMask::setHeight(qint32 value) {
  if (value == m_height) return;

  m_height = value;
  emit heightChanged();
  markAsDirty();
}

void WindowMask::onChildDestroyed() {
  auto amount = m_data.removeAll(static_cast<WindowMask *>(sender()));
  if (amount > 0) {
    markAsDirty();
  }
}

QRegion WindowMask::rasterize() {
  QRegion region{m_x, m_y, m_width, m_height, QRegion::Rectangle};

  for (const auto &child : m_data) {
    auto childRegion = child->rasterize();
    region           = child->intsersect(region, childRegion);
  }

  return region;
}

QRegion WindowMask::intsersect(const QRegion &lhs, const QRegion &rhs) {
  switch (m_method) {
  case Intersection::Or:  return lhs.united(rhs); break;
  case Intersection::Not: return lhs.subtracted(rhs); break;
  case Intersection::And: return lhs.intersected(rhs); break;
  case Intersection::Xor: return lhs.xored(rhs); break;
  default:                return {};
  }
}

void WindowMask::attachChildMask(WindowMask *mask) {
  if (!mask) return;

  QObject::connect(mask, &QObject::destroyed, this,
                   &WindowMask::onChildDestroyed);
  QObject::connect(mask, &WindowMask::childrenChanged, this,
                   &WindowMask::markAsDirty);

  m_data.append(mask);
  markAsDirty();
}

void WindowMask::dataAppend(qml_data_t *property, WindowMask *value) {
  auto *self = static_cast<WindowMask *>(property->object);
  self->attachChildMask(value);
}

WindowMask *WindowMask::dataAt(qml_data_t *property, qsizetype index) {
  return static_cast<QList<WindowMask *> *>(property->data)->at(index);
}

void WindowMask::dataClear(qml_data_t *property) {
  auto *self = static_cast<WindowMask *>(property->object);

  for (auto *mask : self->m_data) {
    QObject::disconnect(mask, nullptr, self, nullptr);
  }

  self->m_data.clear();
  self->markAsDirty();
}

void WindowMask::dataReplace(qml_data_t *property, qsizetype index,
                             WindowMask *value) {
  auto *self = static_cast<WindowMask *>(property->object);

  auto *old = self->m_data.at(index);
  if (old) {
    QObject::disconnect(old, nullptr, self, nullptr);
  }

  self->m_data.replace(index, value);
  self->markAsDirty();
}

void WindowMask::dataRemoveLast(qml_data_t *property) {
  auto *self = static_cast<WindowMask *>(property->object);

  auto *last = self->m_data.last();
  if (last) {
    QObject::disconnect(last, nullptr, self, nullptr);
  }

  self->m_data.removeLast();
  self->markAsDirty();
}

qsizetype WindowMask::dataCount(qml_data_t *property) {
  return static_cast<QList<WindowMask *> *>(property->data)->size();
}

void WindowMask::markAsDirty() { emit childrenChanged(); }

WindowMaskAttached::WindowMaskAttached(QObject *parent) : QObject(parent) {}

void WindowMaskAttached::componentComplete() {
  auto pWin = qobject_cast<QQuickWindow *>(parent());
  if (!pWin) {
    qmlWarning(this) << "Item is not attached to a QQuickWindow!";
    return;
  }

  m_window = pWin;

  if (m_window) {
    QObject::connect(m_window, &QQuickWindow::visibleChanged, this,
                     [this](bool /*unused*/) { evalSetMask(); });
    QObject::connect(m_window, &QQuickWindow::frameSwapped, this,
                     &WindowMaskAttached::evalSetMask);
  }

  if (m_mask) onMaskDirty();
}

WindowMask *WindowMaskAttached::mask() { return m_mask; }

void WindowMaskAttached::setMask(WindowMask *mask) {
  if (m_mask == mask) return;

  if (m_mask) {
    QObject::disconnect(m_mask, nullptr, this, nullptr);
  }

  m_mask = mask;

  if (m_mask) {
    QObject::connect(m_mask, &QObject::destroyed, this,
                     &WindowMaskAttached::onMaskDestroyed);
    QObject::connect(m_mask, &WindowMask::childrenChanged, this,
                     &WindowMaskAttached::onMaskDirty);
  }

  if (m_window) onMaskDirty();
  emit maskChanged();
}

void WindowMaskAttached::onMaskDirty() {
  m_region            = m_mask->rasterize();
  m_pendingMaskChange = true;
  evalSetMask();
}

void WindowMaskAttached::onMaskDestroyed() {
  m_mask              = nullptr;
  m_region            = QRegion();
  m_pendingMaskChange = true;
  evalSetMask();
  emit maskChanged();
}

void WindowMaskAttached::evalSetMask() {
  if (!m_pendingMaskChange) return;

  if (!m_mask || !m_window || !m_window->isVisible() || !m_window->isExposed())
    return;

  m_pendingMaskChange = false;

  auto finalRegion = m_mask->intsersect(
      {0, 0, m_window->width(), m_window->height(), QRegion::Rectangle},
      m_region);

  // An empty mask is treated as an opaque surface, so it must be forced to be
  // transparent
  m_window->setFlag(Qt::WindowTransparentForInput, finalRegion.isEmpty());
  m_window->setMask(finalRegion);
}

} // namespace ns
