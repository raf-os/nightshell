#pragma once

#include <QStringView>
#include <QTextEdit>
#include <QWidget>

class CrashMainWindow : public QWidget {
  Q_OBJECT

public:
  explicit CrashMainWindow(QStringView crashLogPath);

public slots:
  void onQuitButtonPressed();
  void onRelaunchButtonPressed();

private:
  void readCrashLog(QStringView path);

  QTextEdit *m_logTextBox = nullptr;
};
