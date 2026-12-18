#include <QApplication>
#include <QCommandLineParser>
#include <QList>
#include <QString>
#include <QStringView>
#include <QtEnvironmentVariables>
#include <print>

#include "mainwindow.h"

int main(int argc, char **argv) {
  QApplication app(argc, argv);

  QCommandLineParser parser;

  QCommandLineOption crashDumpLocationOption(QStringList() << "l" << "loc", "",
                                             "path");
  parser.addOption(crashDumpLocationOption);

  parser.process(app);

  if (!parser.isSet(crashDumpLocationOption)) {
    std::println("This program is not meant to be launched manually.");
    return 1;
  }

  QStringView crashFilePath = parser.value(crashDumpLocationOption);

  CrashMainWindow mainWindow{crashFilePath};
  mainWindow.show();

  return app.exec();
}
