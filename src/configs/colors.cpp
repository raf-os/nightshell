#include "colors.h"

#include <optional>
#include <utility>

#include <QByteArrayView>
#include <QMetaObject>
#include <QMetaProperty>
#include <QScopedPropertyUpdateGroup>
#include <toml++/toml.hpp>

#include "ns_configs_debug.h"

using namespace std::string_view_literals;

namespace ns::configs {
static constexpr std::string_view DEFAULT_THEME =
    R"([metadata]
name = "Default"
version = "1.0"
[colors]
neutral = "#000000"
neutralContent = "#eedee0"
primary = "#f7223c"
primaryMuted = "#781b2f"
primaryContent = "#1c1724"
secondary = "#1ee8e4"
secondaryContent = "#022a29"
accent = "#fdcf22"
accentContent = "#111605")";

ColorsConfig::ColorsConfig(QObject *parent) : QObject(parent) {}

ColorThemeMetadata ColorsConfig::metadata() const { return m_metadata; }

void ColorsConfig::parse() { parseDefault(); }

void ColorsConfig::parseFromData(std::string_view data) {
  try {
    auto result = toml::parse(data);
    parseFromResult(&result);
  } catch (const toml::parse_error &err) {
    qCWarning(NS_LOG_CONFIGS)
        << "Error parsing colors TOML:" << err.description();
    return;
  }
}

void ColorsConfig::parseFromFile(std::string_view file) {
  try {
    auto result = toml::parse_file(file);
    parseFromResult(&result);
  } catch (const toml::parse_error &err) {
    qCWarning(NS_LOG_CONFIGS)
        << "Error parsing colors TOML file" << file << ":\n"
        << err.description();
    return;
  }
}

void ColorsConfig::parseDefault() { parseFromData(DEFAULT_THEME); }

void ColorsConfig::parseFromResult(void *result) {
  auto res = static_cast<toml::parse_result *>(result);

  auto *meta = this->metaObject();

  auto colTableIt  = res->find("colors"sv);
  auto metaTableIt = res->find("metadata"sv);
  if (colTableIt == res->end() || !colTableIt->second.is_table()) {
    qCWarning(NS_LOG_CONFIGS)
        << "Unable to parse: TOML does not contain the 'color' table.";
    return;
  }
  if (metaTableIt == res->end() || !metaTableIt->second.is_table()) {
    qCWarning(NS_LOG_CONFIGS)
        << "Unable to parse: TOML does not contain the 'metadata' table.";
    return;
  }

  auto colTable     = colTableIt->second.as_table();
  auto metadataType = QMetaType::fromType<ColorThemeMetadata>();

  auto metaTable = metaTableIt->second.as_table();

  auto             nit      = metaTable->find("name"sv);
  auto             vit      = metaTable->find("version"sv);
  std::string_view mversion = "n/a"sv;

  if (nit == metaTable->end()) {
    qCWarning(NS_LOG_CONFIGS)
        << "Color config lacks a 'name' field in its metadata.";
    return;
  }

  QScopedPropertyUpdateGroup group;

  ColorThemeMetadata themeMetadata;
  auto               mname = nit->second.value_or("n/a"sv);
  themeMetadata.name =
      QString::fromUtf8(mname.data(), static_cast<qsizetype>(mname.size()));

  if (vit != metaTable->end()) {
    mversion = vit->second.value_or("n/a"sv);
  }
  themeMetadata.version = QString::fromUtf8(
      mversion.data(), static_cast<qsizetype>(mversion.size()));

  m_metadata = std::move(themeMetadata);
  emit metadataChanged();

  for (auto i = meta->propertyOffset(); i < meta->propertyCount(); i++) {
    auto prop = meta->property(i);
    if (!prop.isReadable() || !prop.isWritable()) continue;

    if (prop.typeId() != QMetaType::QColor) {
      continue;
    }

    std::string_view name{prop.name()};

    auto it = colTable->find(name);

    if (it == colTable->end()) {
      prop.write(this, QColor());
      continue;
    }

    auto v = it->second.value<std::string>();
    if (!v.has_value()) {
      qCWarning(NS_LOG_CONFIGS)
          << "Invalid color data for property" << prop.name();
      prop.write(this, QColor());
      continue;
    }

    QColor col = QString::fromStdString(v.value());
    if (!col.isValid()) {
      qCWarning(NS_LOG_CONFIGS)
          << "Invalid color data for property" << prop.name();
      prop.write(this, QColor());
      continue;
    }

    prop.write(this, col);
  }

  emit loaded();
}

} // namespace ns::configs
