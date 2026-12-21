#pragma once

#include <string_view>

#include <QByteArray>
#include <QObject>
#include <QProperty>
#include <QtGui/QColor>

namespace ns::configs {
struct ColorThemeMetadata {
  Q_GADGET

  Q_PROPERTY(QString name MEMBER name CONSTANT)

public:
  QString name{"Default"};
  QString version{"1.0"};
};

class ColorsConfig : public QObject {
  Q_OBJECT

  Q_PROPERTY(ns::configs::ColorThemeMetadata metadata READ metadata NOTIFY
                 metadataChanged)

#define DEF_COLOR(Name)                                                        \
  Q_PROPERTY(                                                                  \
      QColor Name READ default WRITE default NOTIFY Name##Changed BINDABLE     \
                                                    bindable_##Name)           \
public:                                                                        \
  [[nodiscard]] QBindable<QColor> bindable_##Name() { return &b_##Name; }      \
  [[nodiscard]] QColor            Name() const { return b_##Name.value(); }    \
  Q_SIGNAL void                   Name##Changed();                             \
                                                                               \
private:                                                                       \
  Q_OBJECT_BINDABLE_PROPERTY(ColorsConfig, QColor, b_##Name,                   \
                             &ColorsConfig::Name##Changed)

  DEF_COLOR(neutral)
  DEF_COLOR(neutralContent)

  DEF_COLOR(primary)
  DEF_COLOR(primaryMuted)
  DEF_COLOR(primaryContent)

  DEF_COLOR(secondary)
  DEF_COLOR(secondaryContent)

  DEF_COLOR(accent)
  DEF_COLOR(accentContent)

#undef DEF_COLOR

public:
  explicit ColorsConfig(QObject *parent = nullptr);

  [[nodiscard]] ColorThemeMetadata metadata() const;

  void parse();
  void parseFromData(std::string_view data);
  void parseFromFile(std::string_view file);

signals:
  void metadataChanged();
  void loaded();

private:
  ColorThemeMetadata m_metadata;

  void parseDefault();
  void parseFromResult(void *result);
};
} // namespace ns::configs
