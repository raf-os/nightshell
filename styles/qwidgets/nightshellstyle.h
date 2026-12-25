#pragma once

#include <QCommonStyle>

#include "colors.h"

class NightshellStyle : public QCommonStyle {
  Q_OBJECT

public:
  explicit NightshellStyle();
  ~NightshellStyle() override = default;

  void polish(QPalette &pal) override;
  void polish(QWidget *widget) override;

  void unpolish(QWidget *widget) override;

  void drawControl(ControlElement element, const QStyleOption *option,
                   QPainter      *painter,
                   const QWidget *widget = nullptr) const override;
  void drawComplexControl(ComplexControl             control,
                          const QStyleOptionComplex *option, QPainter *painter,
                          const QWidget *widget = nullptr) const override;
  void drawPrimitive(PrimitiveElement element, const QStyleOption *option,
                     QPainter      *painter,
                     const QWidget *widget = nullptr) const override;

  int   pixelMetric(PixelMetric metric, const QStyleOption *option = nullptr,
                    const QWidget *widget = nullptr) const override;
  QRect subControlRect(ComplexControl             control,
                       const QStyleOptionComplex *option, SubControl subControl,
                       const QWidget *widget = nullptr) const override;
  QRect subElementRect(SubElement element, const QStyleOption *option,
                       const QWidget *widget = nullptr) const override;
  QSize sizeFromContents(ContentsType type, const QStyleOption *option,
                         const QSize   &size,
                         const QWidget *widget) const override;
  // void
  // drawItemText(QPainter *painter, const QRect &rectangle, int alignment,
  //              const QPalette &palette, bool enabled, const QString &text,
  //              QPalette::ColorRole textRole = QPalette::NoRole) const
  //              override;

private:
  ns::configs::ColorsConfig *m_colors = nullptr;
};
