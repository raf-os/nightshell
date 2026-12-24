#include "nightshellstyle.h"

#include <QAbstractButton>
#include <QMargins>
#include <QPainter>
#include <QStyleOption>

static inline QMargins margin_rect(int width, int height) {
  return QMargins{width, height, width, height};
}

static inline QMargins margin_square(int margin) {
  return QMargins{margin, margin, margin, margin};
}

NightshellStyle::NightshellStyle()
    : m_colors(new ns::configs::ColorsConfig(this)) {
  m_colors->parse();
}

void NightshellStyle::polish(QPalette &pal) {
  using enum QPalette::ColorRole;

  pal.setColor(Window, m_colors->neutral());
  pal.setColor(WindowText, m_colors->neutralContent());
  pal.setColor(Text, m_colors->neutralContent());

  pal.setColor(Button, m_colors->primaryContent());

  pal.setColor(QPalette::Disabled, ButtonText, m_colors->primaryMuted());
  pal.setColor(QPalette::Inactive, ButtonText, m_colors->primary());
  pal.setColor(QPalette::Active, ButtonText, m_colors->primary());

  pal.setColor(Base, m_colors->primaryContent());
  pal.setColor(AlternateBase, m_colors->primaryMuted());

  pal.setColor(Light, m_colors->primary());
  pal.setColor(Midlight, m_colors->primaryMuted());
  pal.setColor(Mid, m_colors->primaryMuted());
  pal.setColor(Dark, m_colors->primaryContent());

  pal.setColor(Highlight, m_colors->secondary());
  pal.setColor(HighlightedText, m_colors->secondaryContent());
}

void NightshellStyle::polish(QWidget *widget) {
  if (qobject_cast<QAbstractButton *>(widget)) {
    widget->setAttribute(Qt::WA_Hover, true);
  }
  QCommonStyle::polish(widget);
}

void NightshellStyle::unpolish(QWidget *widget) {
  if (qobject_cast<QAbstractButton *>(widget)) {
    widget->setAttribute(Qt::WA_Hover, false);
  }
  QCommonStyle::unpolish(widget);
}

void NightshellStyle::drawControl(ControlElement      element,
                                  const QStyleOption *option, QPainter *painter,
                                  const QWidget *widget) const {
  using enum QStyle::ControlElement;

  switch (element) {
  // case CE_PushButtonBevel: {
  //   auto opt = qstyleoption_cast<const QStyleOptionButton *>(option);
  //   QPen pen;
  //   auto padding = margin_square(2);
  //   pen.setStyle(Qt::SolidLine);
  //   pen.setColor(m_colors->primary());
  //   pen.setWidth(2);
  //   painter->save();
  //   painter->setPen(pen);
  //   painter->setBrush(Qt::transparent);
  //   painter->drawRect(opt->rect);
  //   painter->restore();
  //
  //   QStyleOption frameDefaultOption;
  //   frameDefaultOption.initFrom(widget);
  //   frameDefaultOption.rect = opt->rect;
  //   drawPrimitive(PE_FrameDefaultButton, &frameDefaultOption, painter,
  //   widget); drawPrimitive(PE_PanelButtonCommand, &frameDefaultOption,
  //   painter, widget); break;
  // }
  // case CE_PushButtonLabel: {
  //   auto  opt       = qstyleoption_cast<const QStyleOptionButton *>(option);
  //   auto  pm_margin = pixelMetric(PM_ButtonMargin, option, widget);
  //   QRect rect      = subElementRect(SE_PushButtonContents, option, widget)
  //                         .marginsRemoved(margin_square(pm_margin));
  //   if (!opt->icon.isNull()) {
  //     // auto iconSize = pixelMetric(PM_ButtonIconSize, opt, widget);
  //     auto iconRect = rect;
  //     iconRect.setWidth(opt->iconSize.width());
  //     rect.setLeft(iconRect.right());
  //     opt->icon.paint(painter, iconRect);
  //   }
  //   drawItemText(painter, rect, Qt::AlignLeft | Qt::AlignVCenter,
  //                option->palette, opt->state & State_Enabled, opt->text,
  //                QPalette::ButtonText);
  //   break;
  // }
  // case CE_PushButton: {
  //   auto opt = qstyleoption_cast<const QStyleOptionButton *>(option);
  //   painter->setPen(Qt::NoPen);
  //   painter->setBrush(option->palette.button());
  //   painter->drawRect(widget ? widget->rect() : option->rect);
  //   drawControl(CE_PushButtonBevel, opt, painter, widget);
  //   drawControl(CE_PushButtonLabel, opt, painter, widget);
  //   drawPrimitive(PE_FrameFocusRect, opt, painter, widget);
  //   break;
  // }
  default: QCommonStyle::drawControl(element, option, painter, widget); break;
  }
}

void NightshellStyle::drawComplexControl(ComplexControl             control,
                                         const QStyleOptionComplex *option,
                                         QPainter                  *painter,
                                         const QWidget *widget) const {
  QCommonStyle::drawComplexControl(control, option, painter, widget);
}

void NightshellStyle::drawPrimitive(PrimitiveElement    element,
                                    const QStyleOption *option,
                                    QPainter           *painter,
                                    const QWidget      *widget) const {
  switch (element) {
  case PE_FrameFocusRect: {
    auto lineColor = option->palette.color(QPalette::Highlight);
    lineColor.setAlphaF(0.8);
    QPen pen;
    pen.setStyle(Qt::SolidLine);
    pen.setColor(lineColor);
    pen.setWidth(1);
    painter->save();
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    painter->restore();
    break;
  }
  case PE_PanelButtonCommand: {
    QPen pen;
    if (option->state.testFlags(State_Enabled)) {
      pen.setStyle(Qt::SolidLine);
      pen.setColor(option->palette.color(QPalette::Light));
      pen.setWidth(1);
    } else {
      pen.setStyle(Qt::NoPen);
    }
    painter->save();
    painter->setPen(pen);
    if (option->state.testAnyFlags(State_Sunken | State_On | State_MouseOver)) {
      painter->setBrush(option->palette.midlight());
    } else {
      painter->setBrush(option->palette.button());
    }
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    painter->restore();
    break;
  }
  default: QCommonStyle::drawPrimitive(element, option, painter, widget); break;
  }
}

// void NightshellStyle::drawItemText(QPainter *painter, const QRect &rectangle,
//                                    int alignment, const QPalette &palette,
//                                    bool enabled, const QString &text,
//                                    QPalette::ColorRole textRole) const {}
