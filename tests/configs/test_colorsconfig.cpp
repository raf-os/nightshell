#include <string_view>

#include <QTest>
#include <QtGui/QColor>

#include "colors.h"

static constexpr std::string_view data_malformed = R"([metadata]]
name = "Test"
version = "invalid"

[colors]
neutral = "#000000")";

static constexpr std::string_view data_invalid = R"([metadata]
name = "Test"

[colors]
primary = "rainbow")";

class ConfigsTest : public QObject {
  Q_OBJECT

private slots:

  void parseDefault() {
    ns::configs::ColorsConfig config;

    config.parse();

    QVERIFY(config.neutral() == QColor("#000000"));
    QVERIFY(config.neutralContent() == QColor("#eedee0"));
    QVERIFY(config.primary() == QColor("#f7223c"));
    QVERIFY(config.secondary() == QColor("#1ee8e4"));

    auto meta = config.metadata();

    QVERIFY(meta.name == "Default");
    QVERIFY(meta.version == "1.0");
  }

  void parseFile() {
    ns::configs::ColorsConfig config;
    std::string_view          f = TEST_DATA_DIR "/colors.toml";
    config.parseFromFile(f);

    auto meta = config.metadata();

    QVERIFY(meta.name == "Test");
    QVERIFY(meta.version == "0.1");

    QVERIFY(config.neutral() == QColor("#000000"));
    QVERIFY(config.neutralContent() == QColor("#eedee0"));
    QVERIFY(config.primary() == QColor("#f7223c"));
    QVERIFY(config.secondary() == QColor("#1ee8e4"));
  }

  void parseMalformed() {
    ns::configs::ColorsConfig config;
    config.parseFromData(data_malformed);

    auto meta = config.metadata();

    QVERIFY(meta.name != "Test");
    QVERIFY(meta.version != "invalid");
  }

  void parseInvalid() {
    ns::configs::ColorsConfig config;
    config.parseFromData(data_invalid);

    auto meta = config.metadata();

    QVERIFY(meta.name == "Test");
    QVERIFY(meta.version == "n/a");

    QVERIFY(config.primary() == QColor());
  }
};

QTEST_MAIN(ConfigsTest)
#include "test_colorsconfig.moc"
