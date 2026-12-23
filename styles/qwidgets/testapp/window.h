#pragma once

#include <QMainWindow>
#include <QObject>
#include <QWidget>

class WindowContent : public QWidget {
  Q_OBJECT

public:
  explicit WindowContent(QWidget *parent = nullptr);

protected:
  void mousePressEvent(QMouseEvent *event) override;
};

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow();

protected:
  void mousePressEvent(QMouseEvent *event) override;
};
