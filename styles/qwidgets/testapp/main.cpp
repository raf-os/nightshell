#include <QApplication>
#include <QStyleFactory>

#include "nightshellstyle.h"
#include "window.h"

int main(int argc, char **argv) {
  QApplication::setStyle(new NightshellStyle);
  QApplication app{argc, argv};

  auto mainWindow = new MainWindow;
  mainWindow->show();

  return app.exec();
}
