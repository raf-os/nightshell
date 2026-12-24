#pragma once

#include <QGroupBox>
#include <QMainWindow>
#include <QObject>
#include <QProgressBar>
#include <QTabWidget>
#include <QTextBrowser>
#include <QToolBox>
#include <QWidget>

class WindowContent : public QWidget {
  Q_OBJECT

public:
  explicit WindowContent(QWidget *parent = nullptr);

protected:
  void mousePressEvent(QMouseEvent *event) override;

private:
  static QGroupBox  *createButtonGroupbox();
  static QGroupBox  *createInputGroupbox();
  static QTabWidget *createItemViewTabWidget();
  QToolBox          *createTextToolBox();
  QProgressBar      *createProgressBar();

  QTextBrowser *m_systemInfoTextBrowser{};
  QProgressBar *m_progressBar;
};

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow();

protected:
  void mousePressEvent(QMouseEvent *event) override;
};
