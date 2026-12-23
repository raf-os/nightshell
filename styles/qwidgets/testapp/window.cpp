#include "window.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QGroupBox>
#include <QIcon>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QMenuBar>
#include <QMouseEvent>
#include <QProgressBar>
#include <QRadioButton>
#include <QStatusBar>

class SeparatorLine : public QFrame {
public:
  enum Orientation { Horizontal, Vertical };

  explicit SeparatorLine(Orientation orientation, QWidget *parent = nullptr)
      : QFrame(parent) {
    switch (orientation) {
    case Horizontal: setFrameShape(QFrame::HLine); break;
    case Vertical:   setFrameShape(QFrame::VLine); break;
    default:         setFrameShape(QFrame::HLine); break;
    }
    setLineWidth(2);
    setFrameShadow(QFrame::Sunken);
  }
};

class CheckboxButtons : public QGroupBox {
public:
  explicit CheckboxButtons(QWidget *parent = nullptr) : QGroupBox(parent) {
    this->setTitle("Checkbox buttons");

    auto  layout    = new QVBoxLayout(this);
    auto *checkbox1 = new QCheckBox("Checkbox", this);
    auto *checkbox2 = new QCheckBox("Disabled checkbox", this);
    checkbox2->setEnabled(false);
    layout->addWidget(checkbox1);
    layout->addWidget(checkbox2);

    this->setLayout(layout);
  }
};

class RadioButtons : public QGroupBox {
public:
  explicit RadioButtons(QWidget *parent = nullptr) : QGroupBox(parent) {
    this->setTitle("Radio buttons");

    auto layout = new QVBoxLayout(this);

    auto  radioGroup = new QButtonGroup(this);
    auto *radio1     = new QRadioButton("Radio button", this);
    auto *radio2     = new QRadioButton("Second radio button", this);
    radioGroup->addButton(radio1);
    radioGroup->addButton(radio2);

    layout->addWidget(radio1);
    layout->addWidget(radio2);
    this->setLayout(layout);
  };
};

MainWindow::MainWindow() {
  auto *content = new WindowContent();

  auto *menubar = new QMenuBar(this);

  auto *testmenu = new QMenu("File", this);
  testmenu->addAction("First");
  testmenu->addAction("Second");
  testmenu->addSeparator();
  testmenu->addAction(QIcon::fromTheme(QIcon::ThemeIcon::WindowClose), "Quit");

  menubar->addMenu(testmenu);

  setMenuBar(menubar);
  setCentralWidget(content);

  statusBar()->showMessage("Test bar");
}

void MainWindow::mousePressEvent(QMouseEvent *event) { event->accept(); }

WindowContent::WindowContent(QWidget *parent) : QWidget(parent) {
  auto *mainLayout = new QHBoxLayout(this);

  auto *groupbox = new QGroupBox(this);
  groupbox->setTitle("Test");

  auto cboxwrapper = new QWidget(this);
  auto cboxlayout  = new QHBoxLayout;

  auto cboxlabel = new QLabel("Combobox", this);

  auto *combobox = new QComboBox(this);
  combobox->addItem("item 1");
  combobox->addItem("item 2");

  cboxlayout->addWidget(cboxlabel);
  cboxlayout->addWidget(combobox);

  cboxwrapper->setLayout(cboxlayout);

  auto *lineedit = new QLineEdit(this);
  lineedit->setPlaceholderText("Line edit");

  auto *progressbar = new QProgressBar(this);
  progressbar->setMaximum(100);
  progressbar->setValue(69);

  auto *glayout = new QVBoxLayout;
  glayout->addWidget(cboxwrapper);
  glayout->addWidget(lineedit);
  glayout->addWidget(progressbar);
  glayout->addStretch(1);

  groupbox->setLayout(glayout);

  auto colwrapper   = new QWidget(this);
  auto radiobuttons = new RadioButtons(this);
  auto cboxgroup    = new CheckboxButtons(this);

  auto layout2 = new QVBoxLayout;
  layout2->addWidget(radiobuttons);
  layout2->addSpacing(8);
  layout2->addWidget(cboxgroup);
  colwrapper->setLayout(layout2);

  mainLayout->addWidget(groupbox);
  mainLayout->addWidget(colwrapper);

  // setFixedSize(sizeHint());
}

void WindowContent::mousePressEvent(QMouseEvent *event) { event->accept(); }
