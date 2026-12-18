#include "mainwindow.h"

#include <QApplication>
#include <QByteArray>
#include <QFile>
#include <QFont>
#include <QFontInfo>
#include <QHBoxLayout>
#include <QIODevice>
#include <QLabel>
#include <QPushButton>
#include <QSize>
#include <QTextEdit>
#include <QVBoxLayout>

CrashMainWindow::CrashMainWindow(QStringView crashLogPath)
    : QWidget(nullptr, Qt::Window) {
  auto *mainLayout = new QVBoxLayout(this);

  auto textHeight = QFontInfo(QFont()).pixelSize();

  mainLayout->addWidget(new QLabel("Nightshell has crashed.", this));

  mainLayout->addSpacing(textHeight);

  m_logTextBox = new QTextEdit(this); // NOLINT
  m_logTextBox->setReadOnly(true);
  m_logTextBox->setMinimumSize(QSize(720, 320));
  // m_logTextBox->setText("<i>No crash data available</i>");

  mainLayout->addWidget(m_logTextBox);

  auto *buttonsWrapper = new QWidget(this);
  buttonsWrapper->setMinimumWidth(720);
  auto *buttonsLayout = new QHBoxLayout(buttonsWrapper);
  buttonsLayout->setContentsMargins(0, 0, 0, 0);

  auto *reportButton = new QPushButton("Open Report Page", buttonsWrapper);
  reportButton->setEnabled(false);
  buttonsLayout->addWidget(reportButton);

  auto *relaunchButton = new QPushButton("Relaunch Nightshell", buttonsWrapper);
  buttonsLayout->addWidget(relaunchButton);

  auto *quitButton = new QPushButton("Quit", buttonsWrapper);
  QObject::connect(quitButton, &QPushButton::clicked, this,
                   &CrashMainWindow::onQuitButtonPressed);
  buttonsLayout->addWidget(quitButton);

  mainLayout->addWidget(buttonsWrapper);

  mainLayout->addStretch();

  setFixedSize(sizeHint());
  setWindowTitle("Nightshell crash report");

  readCrashLog(crashLogPath);
}

void CrashMainWindow::onQuitButtonPressed() { QApplication::quit(); }

void CrashMainWindow::onRelaunchButtonPressed() {}

void CrashMainWindow::readCrashLog(QStringView path) {
  if (path.isEmpty()) return;

  QFile file{path.toString()};

  if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    m_logTextBox->setText("*No crash data available.*");
    return;
  }

  auto data = file.readAll();
  m_logTextBox->setText(data);
}
