#include "nightshellstyle.h"

#include <QAbstractButton>
#include <QMargins>
#include <QPainter>
#include <QStyleOption>

static constexpr int BUTTON_ICON_SPACING          = 8;
static constexpr int BUTTON_INDICATOR_WIDTH       = 16;
static constexpr int TOOLBUTTON_INDICATOR_SPACING = 4;

static inline QMargins margin_rect(int width, int height) {
  return QMargins{width, height, width, height};
}

static inline QMargins margin_square(int margin) {
  return QMargins{margin, margin, margin, margin};
}

static QColor mergedColors(const QColor &colorA, const QColor &colorB,
                           int factor = 50) {
  constexpr const int maxFactor = 100;
  QColor              tmp       = colorA;
  tmp.setRed((tmp.red() * factor) / maxFactor +
             (colorB.red() * (maxFactor - factor)) / maxFactor);
  tmp.setGreen((tmp.green() * factor) / maxFactor +
               (colorB.green() * (maxFactor - factor)) / maxFactor);
  tmp.setBlue((tmp.blue() * factor) / maxFactor +
              (colorB.blue() * (maxFactor - factor)) / maxFactor);
  return tmp;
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

  pal.setColor(QPalette::Disabled, Light, m_colors->primaryMuted());
  pal.setColor(QPalette::Inactive, Light, m_colors->primary());
  pal.setColor(QPalette::Active, Light, m_colors->primary());

  pal.setColor(Midlight, m_colors->primaryMuted());
  pal.setColor(Mid, m_colors->primaryContent().darker(125));
  pal.setColor(Dark, m_colors->primaryContent().darker(150));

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
  case CE_PushButtonLabel: {
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      QRect rect = subElementRect(SE_PushButtonContents, option, widget);

      if (btn->state.testAnyFlags(State_On)) {
        auto hshift = pixelMetric(PM_ButtonShiftHorizontal, option, widget);
        auto vshift = pixelMetric(PM_ButtonShiftVertical, option, widget);
        rect.translate(hshift, vshift);
      }

      if (!btn->icon.isNull()) {
        // auto iconSize = pixelMetric(PM_ButtonIconSize, opt, widget);
        auto iconRect = rect;
        iconRect.setWidth(btn->iconSize.width());
        rect.setLeft(iconRect.right() + BUTTON_ICON_SPACING);
        btn->icon.paint(painter, iconRect);
      }
      drawItemText(painter, rect, Qt::AlignLeft | Qt::AlignVCenter,
                   option->palette, btn->state & State_Enabled, btn->text,
                   QPalette::ButtonText);
    }
    break;
  }
  case CE_PushButton: {
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      drawControl(CE_PushButtonBevel, btn, painter, widget);

      if (btn->state.testFlags(State_HasFocus | State_KeyboardFocusChange) &&
          !btn->state.testFlags(State_Sunken))
      {
        QStyleOption focusRectOpt = *option;
        focusRectOpt.rect =
            subElementRect(SE_PushButtonFocusRect, option, widget);
        drawPrimitive(PE_FrameFocusRect, &focusRectOpt, painter, widget);
      }

      QStyleOptionButton subopt = *btn;
      subopt.rect = subElementRect(SE_PushButtonContents, btn, widget);
      drawControl(CE_PushButtonLabel, &subopt, painter, widget);
    }
    break;
  }
  case CE_CheckBox: {
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      auto indicatorRect = subElementRect(SE_CheckBoxIndicator, btn, widget);
      QStyleOptionButton indicatorOpt = *btn;
      indicatorOpt.rect               = indicatorRect;
      drawPrimitive(PE_IndicatorCheckBox, &indicatorOpt, painter, widget);

      auto labelRect    = subElementRect(SE_CheckBoxContents, btn, widget);
      auto labelSpacing = pixelMetric(PM_CheckBoxLabelSpacing, option, widget);
      labelRect.setLeft(indicatorRect.right() + labelSpacing);
      QStyleOptionButton checkBoxOption = *btn;
      checkBoxOption.rect               = labelRect;
      drawControl(CE_CheckBoxLabel, &checkBoxOption, painter, widget);

      if (btn->state.testFlags(State_HasFocus | State_KeyboardFocusChange)) {
        drawPrimitive(PE_FrameFocusRect, btn, painter, widget);
      }
    }
    break;
  }
  case CE_RadioButton:
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      auto indicatorRect = subElementRect(SE_RadioButtonIndicator, btn, widget);
      QStyleOptionButton indicatorOpt = *btn;
      indicatorOpt.rect               = indicatorRect;

      drawPrimitive(PE_IndicatorRadioButton, &indicatorOpt, painter, widget);

      auto contentRect = btn->rect;
      contentRect.setLeft(indicatorRect.right() +
                          pixelMetric(PM_RadioButtonLabelSpacing, btn, widget));
      QStyleOptionButton contentOpt = *btn;
      contentOpt.rect               = contentRect;

      drawControl(CE_RadioButtonLabel, &contentOpt, painter, widget);

      if (btn->state.testFlags(State_HasFocus | State_KeyboardFocusChange)) {
        drawPrimitive(PE_FrameFocusRect, btn, painter, widget);
      }
    }
    break;

  default: QCommonStyle::drawControl(element, option, painter, widget); break;
  }
}

void NightshellStyle::drawComplexControl(ComplexControl             control,
                                         const QStyleOptionComplex *option,
                                         QPainter                  *painter,
                                         const QWidget *widget) const {
  switch (control) {
  case CC_ToolButton:
    if (auto *btn = qstyleoption_cast<const QStyleOptionToolButton *>(option)) {
      auto toolbuttonRect =
          subControlRect(CC_ToolButton, btn, SC_ToolButton, widget);
      auto toolbuttonMenuRect =
          subControlRect(CC_ToolButton, btn, SC_ToolButtonMenu, widget);

      auto panelButtonOpt = *btn;
      panelButtonOpt.rect = toolbuttonRect;

      drawPrimitive(PE_PanelButtonTool, &panelButtonOpt, painter, widget);

      if (btn->state.testFlags(State_HasFocus)) {
        drawPrimitive(PE_FrameFocusRect, &panelButtonOpt, painter, widget);
      }

      drawControl(CE_ToolButtonLabel, &panelButtonOpt, painter, widget);

      if (btn->features.testAnyFlags(QStyleOptionToolButton::HasMenu)) {
        auto menuOpt = *btn;
        menuOpt.rect = toolbuttonMenuRect;

        drawPrimitive(PE_IndicatorButtonDropDown, &menuOpt, painter, widget);
        drawPrimitive(PE_IndicatorArrowDown, &menuOpt, painter, widget);
      }
    }
    break;

  case CC_ComboBox:
    if (auto *cbox = qstyleoption_cast<const QStyleOptionComboBox *>(option)) {
      auto frameRect =
          subControlRect(CC_ComboBox, cbox, SC_ComboBoxFrame, widget);
      auto arrowRect =
          subControlRect(CC_ComboBox, cbox, SC_ComboBoxArrow, widget);
      auto editFieldRect =
          subControlRect(CC_ComboBox, cbox, SC_ComboBoxEditField, widget);
      auto listBoxPopupRect =
          subControlRect(CC_ComboBox, cbox, SC_ComboBoxListBoxPopup, widget);

      painter->setPen(cbox->palette.light().color());
      if (cbox->state.testFlags(State_On)) {
        painter->setBrush(cbox->palette.dark());
      } else {
        painter->setBrush(cbox->palette.button());
      }
      painter->drawRect(frameRect.adjusted(0, 0, -1, -1));

      QStyleOptionComboBox editFieldOpt = *cbox;
      editFieldOpt.rect                 = editFieldRect;
      drawControl(CE_ComboBoxLabel, &editFieldOpt, painter, widget);

      QStyleOptionComboBox arrowOpt = *cbox;
      arrowOpt.rect                 = arrowRect;
      drawPrimitive(PE_IndicatorArrowDown, &arrowOpt, painter, widget);
    }
    break;

  case CC_SpinBox:
    if (auto *sbox = qstyleoption_cast<const QStyleOptionSpinBox *>(option)) {
      auto optCopy = *sbox;
      auto frameRect =
          subControlRect(CC_SpinBox, sbox, SC_SpinBoxFrame, widget);
      auto editFieldRect =
          subControlRect(CC_SpinBox, sbox, SC_SpinBoxEditField, widget);

      painter->setPen(option->palette.light().color());
      painter->setBrush(option->palette.button());
      painter->drawRect(frameRect.adjusted(0, 0, -1, -1));

      if (sbox->subControls.testFlags(SC_SpinBoxUp)) {
        auto spinUpRect =
            subControlRect(CC_SpinBox, sbox, SC_SpinBoxUp, widget);
        optCopy.rect = spinUpRect;
        drawPrimitive(PE_PanelButtonBevel, &optCopy, painter, widget);
        drawPrimitive(PE_IndicatorSpinUp, &optCopy, painter, widget);
      }

      if (sbox->subControls.testFlags(SC_SpinBoxDown)) {
        auto spinDownRect =
            subControlRect(CC_SpinBox, sbox, SC_SpinBoxDown, widget);
        optCopy.rect = spinDownRect;
        drawPrimitive(PE_PanelButtonBevel, &optCopy, painter, widget);
        drawPrimitive(PE_IndicatorSpinDown, &optCopy, painter, widget);
      }
    }
    break;
  default:
    QCommonStyle::drawComplexControl(control, option, painter, widget);
    break;
  }
}

void NightshellStyle::drawPrimitive(PrimitiveElement    element,
                                    const QStyleOption *option,
                                    QPainter           *painter,
                                    const QWidget      *widget) const {
  switch (element) {
  case PE_FrameFocusRect: {
    QPen pen;
    pen.setStyle(Qt::SolidLine);
    pen.setJoinStyle(Qt::MiterJoin);
    pen.setBrush(option->palette.highlight());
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

    QColor borderColor =
        option->state.testFlags(State_HasFocus | State_KeyboardFocusChange)
            ? option->palette.highlight().color()
            : option->palette.light().color();
    QColor innerColor =
        option->state.testFlags(State_HasFocus | State_KeyboardFocusChange)
            ? option->palette.highlightedText().color()
            : option->palette.button().color();

    if (option->state.testFlags(State_Enabled)) {
      pen.setStyle(Qt::SolidLine);
      if (option->state.testFlags(State_On | State_Sunken)) {
        borderColor = borderColor.darker();
      }
      pen.setWidth(1);
      pen.setColor(borderColor);
    } else {
      pen.setStyle(Qt::NoPen);
    }
    painter->setPen(pen);
    if (option->state.testAnyFlags(State_Sunken)) {
      innerColor = innerColor.darker(150);
    } else if (option->state.testAnyFlags(State_MouseOver | State_On)) {
      innerColor = mergedColors(borderColor, innerColor, 25);
    } else {
      //
    }
    painter->setBrush(innerColor);
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    if (option->state.testFlags(State_On)) {}
    break;
  }
  case PE_IndicatorCheckBox: {
    const auto &elementRect = option->rect;

    QPen borderPen;
    borderPen.setStyle(Qt::SolidLine);
    borderPen.setBrush(option->palette.light());
    borderPen.setWidth(1);

    painter->setBrush(Qt::NoBrush);
    painter->setPen(borderPen);
    painter->drawRect(elementRect.adjusted(0, 0, -1, -1));
    auto indicatorRect = elementRect.marginsRemoved(margin_square(2));
    painter->fillRect(indicatorRect, option->palette.midlight());

    if (option->state.testAnyFlags(State_On | State_NoChange)) {
      QPen checkmarkPen;
      checkmarkPen.setColor(option->palette.light().color());
      checkmarkPen.setWidth(2);
      checkmarkPen.setStyle(Qt::SolidLine);
      checkmarkPen.setJoinStyle(Qt::MiterJoin);
      checkmarkPen.setCapStyle(Qt::SquareCap);
      painter->setPen(checkmarkPen);
      painter->setBrush(Qt::NoBrush);

      if (option->state.testFlags(State_On)) {
        const std::array<QPointF, 3> points = {
            QPointF(indicatorRect.width() * 0.2, indicatorRect.height() * 0.5),
            QPointF(indicatorRect.width() * 0.5, indicatorRect.height() * 0.8),
            QPointF(indicatorRect.width() * 0.8, indicatorRect.height() * 0.2),
        };
        painter->save();
        painter->translate(indicatorRect.x(), indicatorRect.y());
        painter->drawPolyline(points.data(), points.size());
        painter->restore();
      } else if (option->state.testFlags(State_NoChange)) {
        painter->save();
        painter->translate(
            QPointF(indicatorRect.x(),
                    indicatorRect.y() + indicatorRect.height() * 0.5));
        painter->drawLine(QPointF(2, 0), QPointF(indicatorRect.width() - 2, 0));
        painter->restore();
      }
    }
    break;
  }
  case PE_IndicatorRadioButton:
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      auto btnRect = btn->rect.adjusted(0, 0, -1, -1);
      painter->setPen(btn->palette.light().color());
      painter->setBrush(Qt::NoBrush);
      painter->drawEllipse(btnRect);

      if (btn->state.testFlags(State_On)) {
        painter->setPen(btn->palette.light().color());
        painter->setBrush(btn->palette.light());
        painter->drawEllipse(btnRect.marginsRemoved(margin_square(4)));
      }
    }
    break;
  case PE_PanelButtonTool:
    painter->setPen(option->palette.light().color());
    if (option->state.testFlags(State_Sunken)) {
      painter->setBrush(option->palette.dark());
    } else {
      painter->setBrush(option->palette.button());
    }
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    break;
  case PE_IndicatorButtonDropDown: {
    painter->setPen(option->palette.light().color());
    painter->setBrush(option->palette.button());
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    break;
  }
  case PE_IndicatorArrowDown: {
    constexpr int arrowSize = 7;
    auto          rect      = QRect(0, 0, arrowSize, arrowSize);
    rect.moveCenter(option->rect.center());

    painter->setPen(Qt::NoPen);
    painter->setBrush(option->palette.light());
    painter->save();
    painter->translate(rect.x(), rect.y());
    const std::array<QPointF, 3> points{
        {QPointF(0, 0), QPointF(rect.width(), 0),
         QPointF(rect.width() * 0.5, rect.height())}
    };
    painter->drawPolygon(points.data(), points.size());
    painter->restore();
    break;
  }
  case PE_PanelButtonBevel: {
    painter->setPen(option->palette.light().color());
    painter->setBrush(option->palette.button());
    painter->drawRect(option->rect.adjusted(0, 0, -1, -1));
    break;
  }
  default: QCommonStyle::drawPrimitive(element, option, painter, widget); break;
  }
}

int NightshellStyle::pixelMetric(PixelMetric metric, const QStyleOption *option,
                                 const QWidget *widget) const {
  switch (metric) {
  case PM_ButtonDefaultIndicator:
  case PM_ButtonShiftHorizontal:
  case PM_ButtonShiftVertical:    return 0;
  case PM_MenuButtonIndicator:    return BUTTON_INDICATOR_WIDTH;
  case PM_SpinBoxFrameWidth:      return 1;
  default: return QCommonStyle::pixelMetric(metric, option, widget);
  }
}

QRect NightshellStyle::subControlRect(ComplexControl             control,
                                      const QStyleOptionComplex *option,
                                      SubControl                 subControl,
                                      const QWidget             *widget) const {
  switch (control) {
  case CC_ToolButton:
    if (auto *tbopt = qstyleoption_cast<const QStyleOptionToolButton *>(option))
    {
      auto pm   = pixelMetric(PM_MenuButtonIndicator, tbopt, widget);
      auto rect = tbopt->rect;

      switch (subControl) {
      case SC_ToolButton: {
        rect.adjust(0, 0, -pm - TOOLBUTTON_INDICATOR_SPACING, 0);
        return tbopt->features.testFlags(QStyleOptionToolButton::HasMenu)
                 ? rect
                 : tbopt->rect;
      }
      case SC_ToolButtonMenu: {
        rect.setLeft(tbopt->rect.right() - pm);
        return rect;
      }
      default: break;
      }
    }
    break;

  case CC_SpinBox:
    if (auto *sbox = qstyleoption_cast<const QStyleOptionSpinBox *>(option)) {
      int   frameWidth = pixelMetric(PM_SpinBoxFrameWidth, sbox, widget);
      QRect frameRect  = sbox->rect;

      QRect buttonsRect;

      if (sbox->buttonSymbols != QAbstractSpinBox::NoButtons) {
        buttonsRect = sbox->rect;
        buttonsRect.setLeft(sbox->rect.right() -
                            std::max(16, sbox->rect.height() / 2));
        frameRect.setRight(buttonsRect.left());
      }

      switch (subControl) {
      case SC_SpinBoxUp:
        if (sbox->buttonSymbols == QAbstractSpinBox::NoButtons) return QRect();
        return buttonsRect.adjusted(0, 0, 0, -buttonsRect.height() / 2);
      case SC_SpinBoxDown:
        if (sbox->buttonSymbols == QAbstractSpinBox::NoButtons) return QRect();
        return buttonsRect.adjusted(0, buttonsRect.height() / 2, 0, 0);
      case SC_SpinBoxEditField:
        return frameRect.marginsRemoved(
            margin_rect(frameWidth + 6, frameWidth + 4));

      case SC_SpinBoxFrame: return frameRect;

      default: break;
      }
    }
    break;

  default: break;
  }

  return QCommonStyle::subControlRect(control, option, subControl, widget);
}

QRect NightshellStyle::subElementRect(SubElement          element,
                                      const QStyleOption *option,
                                      const QWidget      *widget) const {
  switch (element) {
  case SE_PushButtonFocusRect: {
    return option->rect;
  }
  default: return QCommonStyle::subElementRect(element, option, widget);
  }
}

QSize NightshellStyle::sizeFromContents(ContentsType        type,
                                        const QStyleOption *option,
                                        const QSize        &size,
                                        const QWidget      *widget) const {
  QSize newSize = QCommonStyle::sizeFromContents(type, option, size, widget);
  switch (type) {
  case CT_PushButton:
    if (auto *btn = qstyleoption_cast<const QStyleOptionButton *>(option)) {
      const int horizontalMargin = pixelMetric(PM_ButtonMargin, btn);
      newSize += QSize(horizontalMargin, 4);
      if (!btn->text.isEmpty() && newSize.width() < 80) {
        newSize.setWidth(80);
      }
      if (!btn->icon.isNull()) {
        newSize += QSize(BUTTON_ICON_SPACING, 0);

        if (btn->iconSize.height() > 16) {
          newSize -= QSize(0, 2);
        }
      }
    }
    break;

  case CT_ToolButton:
    if (auto *tbtn = qstyleoption_cast<const QStyleOptionToolButton *>(option))
    {
      const int horizontalMargin = pixelMetric(PM_ButtonMargin, tbtn);
      newSize += QSize(horizontalMargin, 4);
      if (!tbtn->icon.isNull()) {
        newSize += QSize(BUTTON_ICON_SPACING, 0);
      }

      if (tbtn->features.testFlags(QStyleOptionToolButton::HasMenu)) {
        newSize += QSize(pixelMetric(PM_MenuButtonIndicator, tbtn) + 4, 0);
      }
    }
    break;

  case CT_ComboBox:
    if (auto *cbox = qstyleoption_cast<const QStyleOptionComboBox *>(option)) {
      const int horizontalMargin = pixelMetric(PM_ButtonMargin, cbox);
      newSize += QSize(horizontalMargin, 4);
    }
    break;

  case CT_SpinBox:
    if (auto *sbox = qstyleoption_cast<const QStyleOptionSpinBox *>(option)) {
      const int horizontalMargin = pixelMetric(PM_ButtonMargin, sbox);
      newSize += QSize(horizontalMargin, 4);
    }
    break;

  default: break;
  }
  return newSize;
}

// void NightshellStyle::drawItemText(QPainter *painter, const QRect
// &rectangle,
//                                    int alignment, const QPalette &palette,
//                                    bool enabled, const QString &text,
//                                    QPalette::ColorRole textRole) const {}
