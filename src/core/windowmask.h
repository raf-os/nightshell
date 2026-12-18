#pragma once

#include <QList>
#include <QObject>
#include <QQmlInfo>
#include <QQmlListProperty>
#include <QQmlParserStatus>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegion>
#include <QtQmlIntegration>
#include <QtTypes>

namespace ns {
class WindowMask;

class WindowMaskAttached : public QObject, public QQmlParserStatus {
  Q_OBJECT
  Q_INTERFACES(QQmlParserStatus)
  QML_ANONYMOUS

  Q_PROPERTY(ns::WindowMask *mask READ mask WRITE setMask NOTIFY maskChanged)

public:
  explicit WindowMaskAttached(QObject *parent = nullptr);

  void classBegin() override {}

  void componentComplete() override;

  [[nodiscard]] WindowMask *mask();
  void                      setMask(WindowMask *mask);

private slots:
  void onMaskDirty();
  void onMaskDestroyed();
  void evalSetMask();

signals:
  void maskChanged();

private:
  QPointer<QQuickWindow> m_window = nullptr;
  WindowMask            *m_mask   = nullptr;
  QRegion                m_region;

  bool m_pendingMaskChange = false;
};

class WindowMask : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_ATTACHED(WindowMaskAttached)

  Q_PROPERTY(ns::WindowMask::Intersection method READ method WRITE setMethod
                 NOTIFY methodChanged)
  Q_PROPERTY(qint32 x READ x WRITE setX NOTIFY xChanged)
  Q_PROPERTY(qint32 y READ y WRITE setY NOTIFY yChanged)
  Q_PROPERTY(qint32 width READ width WRITE setWidth NOTIFY widthChanged)
  Q_PROPERTY(qint32 height READ height WRITE setHeight NOTIFY heightChanged)
  Q_PROPERTY(
      QQmlListProperty<ns::WindowMask> data READ data NOTIFY childrenChanged)
  Q_CLASSINFO("DefaultProperty", "data")

  using qml_data_t = QQmlListProperty<WindowMask>;

public:
  explicit WindowMask(QObject *parent = nullptr);

  static WindowMaskAttached *qmlAttachedProperties(QObject *object) {
    return new WindowMaskAttached(object);
  }

  enum Intersection : quint8 {
    Or,  // unite
    Not, // subtract
    And, // intersect
    Xor  // either one or the other
  };
  Q_ENUM(Intersection)

  [[nodiscard]] QRegion rasterize();
  QRegion               intsersect(const QRegion &lhs, const QRegion &rhs);

  QQmlListProperty<WindowMask> data();
  [[nodiscard]] bool           isEmpty() const;

  [[nodiscard]] Intersection method() const;
  void                       setMethod(Intersection value);

  [[nodiscard]] qint32 x() const;
  void                 setX(qint32 value);

  [[nodiscard]] qint32 y() const;
  void                 setY(qint32 value);

  [[nodiscard]] qint32 width() const;
  void                 setWidth(qint32 value);

  [[nodiscard]] qint32 height() const;
  void                 setHeight(qint32 value);

signals:
  void methodChanged();
  void childrenChanged();
  void xChanged();
  void yChanged();
  void widthChanged();
  void heightChanged();

private slots:
  void onChildDestroyed();
  void markAsDirty();

private:
  Intersection        m_method = Intersection::Or;
  QList<WindowMask *> m_data;

  qint32 m_x{0};
  qint32 m_y{0};
  qint32 m_width{0};
  qint32 m_height{0};

  static void        dataAppend(qml_data_t *property, WindowMask *value);
  static WindowMask *dataAt(qml_data_t *property, qsizetype index);
  static void        dataClear(qml_data_t *property);
  static qsizetype   dataCount(qml_data_t *property);
  static void        dataRemoveLast(qml_data_t *property);
  static void        dataReplace(qml_data_t *property, qsizetype index,
                                 WindowMask *value);

  void attachChildMask(WindowMask *mask);
};
} // namespace ns
