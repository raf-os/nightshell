#include "window.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QCommandLinkButton>
#include <QDial>
#include <QFileSystemModel>
#include <QFrame>
#include <QIcon>
#include <QLabel>
#include <QLayout>
#include <QLibraryInfo>
#include <QLineEdit>
#include <QListView>
#include <QMenuBar>
#include <QMetaObject>
#include <QMouseEvent>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollBar>
#include <QSlider>
#include <QSpinBox>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QStatusBar>
#include <QStringLiteral>
#include <QStringView>
#include <QTableWidget>
#include <QTextEdit>
#include <QToolButton>
#include <QTreeView>

using namespace Qt::StringLiterals;

static inline QString getClassName(const QObject *o) {
  return QString::fromUtf8(o->metaObject()->className());
}

static inline void setClassNameToolTip(QWidget *w) {
  w->setToolTip(getClassName(w));
}

template <typename Widget>
Widget *createWidget(QAnyStringView name, QWidget *parent = nullptr) {
  auto *w = new Widget(parent);
  w->setObjectName(name);
  setClassNameToolTip(w);
  return w;
}

template <typename Widget, typename Parameter>
  requires std::derived_from<Widget, QWidget>
Widget *createWidget1(const Parameter &parameter, QAnyStringView name,
                      QWidget *parent = nullptr) {
  // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
  auto *w = new Widget(parameter, parent);
  w->setObjectName(name);
  setClassNameToolTip(w);
  return w;
}

MainWindow::MainWindow() {
  auto *content = new WindowContent();

  auto *menubar = new QMenuBar(this);

  auto *testmenu = new QMenu("File", this);
  testmenu->setStatusTip("File");
  auto *firstAction = testmenu->addAction("First");
  firstAction->setStatusTip("Does absolutely nothing");
  auto *secondAction = testmenu->addAction("Second");
  secondAction->setStatusTip("Also does absolutely nothing");

  auto *nestedMenu = new QMenu("Nested", testmenu);
  nestedMenu->addAction("Nested first");
  nestedMenu->addAction("Nested second");

  testmenu->addMenu(nestedMenu);

  testmenu->addSeparator();
  auto *quitAction = testmenu->addAction(
      QIcon::fromTheme(QIcon::ThemeIcon::WindowClose), "Quit");
  quitAction->setStatusTip("Actually does something");

  QObject::connect(quitAction, &QAction::triggered, this, [this](bool checked) {
    Q_UNUSED(checked)

    QApplication::exit();
  });

  menubar->addMenu(testmenu);
  auto *editAction = menubar->addAction("Edit");

  setMenuBar(menubar);
  setCentralWidget(content);

  statusBar()->setSizeGripEnabled(false);
  statusBar()->showMessage("Test bar");

  setFixedSize(sizeHint());
}

void MainWindow::mousePressEvent(QMouseEvent *event) { event->accept(); }

WindowContent::WindowContent(QWidget *parent)
    : QWidget(parent), m_progressBar(createProgressBar()) {
  auto buttonGroupBox = createButtonGroupbox();
  auto inputGroupBox  = createInputGroupbox();
  auto itemViewWidget = createItemViewTabWidget();
  auto textToolBox    = createTextToolBox();

  auto *mainLayout = new QGridLayout(this);
  mainLayout->addWidget(buttonGroupBox, 0, 0);
  mainLayout->addWidget(inputGroupBox, 0, 1);
  mainLayout->addWidget(itemViewWidget, 1, 0);
  mainLayout->addWidget(textToolBox, 1, 1);
  mainLayout->addWidget(m_progressBar, 2, 0, 1, 2);

  setFixedSize(sizeHint());
}

void WindowContent::mousePressEvent(QMouseEvent *event) { event->accept(); }

QGroupBox *WindowContent::createButtonGroupbox() {
  auto *group = createWidget1<QGroupBox>("Buttons", "buttonsGroup");

  auto *defaultPushButton =
      createWidget1<QPushButton>("Default push button", "defaultPushButton");
  defaultPushButton->setDefault(true);
  defaultPushButton->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::Phone));

  auto *togglePushButton =
      createWidget1<QPushButton>("Toggle push button", "togglePushButton");
  togglePushButton->setCheckable(true);
  togglePushButton->setChecked(true);

  auto *flatPushButton =
      createWidget1<QPushButton>("Flat Push Button", "flatPushButton");
  flatPushButton->setFlat(true);

  auto *disabledPushButton =
      createWidget1<QPushButton>("Disabled Push Button", "disabledPushButton");
  disabledPushButton->setEnabled(false);

  auto *toolButton = createWidget<QToolButton>("menuButton");
  toolButton->setText("Tool button");
  auto *menuToolButton = createWidget<QToolButton>("menuButton");
  menuToolButton->setText("Menu button");
  menuToolButton->setPopupMode(QToolButton::InstantPopup);
  auto *toolMenu = new QMenu(menuToolButton);
  toolMenu->addAction("Option");
  toolMenu->addSeparator();
  auto *action = toolMenu->addAction("Checkable Option");
  action->setCheckable(true);
  menuToolButton->setMenu(toolMenu);
  auto *toolLayout = new QHBoxLayout;
  toolLayout->addWidget(toolButton);
  toolLayout->addWidget(menuToolButton);

  auto *commandLinkButton = createWidget1<QCommandLinkButton>(
      "Command Link Button", "commandLinkButton");
  commandLinkButton->setDescription("Description");

  auto *buttonLayout = new QVBoxLayout;
  buttonLayout->addWidget(defaultPushButton);
  buttonLayout->addWidget(togglePushButton);
  buttonLayout->addWidget(flatPushButton);
  buttonLayout->addWidget(disabledPushButton);
  buttonLayout->addLayout(toolLayout);
  buttonLayout->addWidget(commandLinkButton);
  buttonLayout->addStretch(1);

  auto *radioButton1 =
      createWidget1<QRadioButton>("Radio button 1", "radioButton1");
  auto *radioButton2 =
      createWidget1<QRadioButton>("Radio button 2", "radioButton2");
  auto *radioButton3 =
      createWidget1<QRadioButton>("Radio button 3", "radioButton3");
  radioButton1->setChecked(true);

  auto *checkBox = createWidget1<QCheckBox>("Tri-state check box", "checkBox");
  checkBox->setTristate(true);
  checkBox->setCheckState(Qt::PartiallyChecked);

  auto *checkableLayout = new QVBoxLayout;
  checkableLayout->addWidget(radioButton1);
  checkableLayout->addWidget(radioButton2);
  checkableLayout->addWidget(radioButton3);
  checkableLayout->addWidget(checkBox);
  checkableLayout->addStretch(1);

  auto *mainLayout = new QHBoxLayout(group);
  mainLayout->addLayout(buttonLayout);
  mainLayout->addSpacing(8);
  mainLayout->addLayout(checkableLayout);
  mainLayout->addStretch();

  return group;
}

QGroupBox *WindowContent::createInputGroupbox() {
  auto *group = createWidget1<QGroupBox>("Input Widgets", "inputWidgetsGroup");

  auto *lineEdit = createWidget1<QLineEdit>("hunter2", "lineEditPassword");
  lineEdit->setClearButtonEnabled(true);
  lineEdit->setEchoMode(QLineEdit::Password);

  auto *revealButton = createWidget<QPushButton>("revealPasswordButton");
  revealButton->setText("Show");
  revealButton->setCheckable(true);

  QObject::connect(revealButton, &QPushButton::toggled,
                   [lineEdit](bool checked) {
                     if (checked) {
                       lineEdit->setEchoMode(QLineEdit::Normal);
                     } else {
                       lineEdit->setEchoMode(QLineEdit::Password);
                     }
                   });

  auto *spinBox = createWidget<QSpinBox>("spinBox", group);
  spinBox->setValue(69);

  auto *combobox = createWidget<QComboBox>("comboBox", group);
  combobox->addItem("Item 1");
  combobox->addItem("Item 2");

  auto *slider = createWidget<QSlider>("slider", group);
  slider->setOrientation(Qt::Horizontal);
  slider->setValue(69);

  auto *scrollBar = createWidget<QScrollBar>("scrollBar", group);
  scrollBar->setOrientation(Qt::Horizontal);
  scrollBar->setValue(42);

  auto *dial = createWidget<QDial>("dial", group);
  dial->setValue(10);
  dial->setNotchesVisible(true);

  auto *mainLayout = new QGridLayout(group);
  mainLayout->addWidget(lineEdit, 0, 0);
  mainLayout->addWidget(revealButton, 0, 1);
  mainLayout->addWidget(spinBox, 1, 0, 1, 2);
  mainLayout->addWidget(combobox, 2, 0, 1, 2);
  mainLayout->addWidget(slider, 3, 0);
  mainLayout->addWidget(scrollBar, 4, 0);
  mainLayout->addWidget(dial, 3, 1, 2, 1);
  mainLayout->setRowStretch(5, 1);

  return group;
}

static QWidget *embedIntoHBoxLayout(QWidget *w, int margin = 5) {
  auto *result = new QWidget;
  auto *layout = new QHBoxLayout(result);
  layout->setContentsMargins(margin, margin, margin, margin);
  layout->addWidget(w);
  return result;
}

QTabWidget *WindowContent::createItemViewTabWidget() {
  auto *result = createWidget<QTabWidget>("bottomLeftTabWidget");

  auto *treeView        = createWidget<QTreeView>("treeView");
  auto *fileSystemModel = new QFileSystemModel(treeView);
  fileSystemModel->setRootPath(QDir::rootPath());
  treeView->setModel(fileSystemModel);

  auto *tableWidget = createWidget<QTableWidget>("tableWidget");
  tableWidget->setRowCount(10);
  tableWidget->setColumnCount(10);

  auto *listModel = new QStandardItemModel(0, 1, result);
  listModel->appendRow(new QStandardItem(
      QIcon(":/qt-project.org/styles/commonstyle/images/diropen-128.png"_L1),
      tr("Directory")));
  listModel->appendRow(new QStandardItem(
      QIcon(":/qt-project.org/styles/commonstyle/images/computer-32.png"_L1),
      tr("Computer")));

  auto *listView = createWidget<QListView>("listView");
  listView->setModel(listModel);

  auto *iconModeListView = createWidget<QListView>("iconModeListView");
  iconModeListView->setViewMode(QListView::IconMode);
  iconModeListView->setModel(listModel);

  result->addTab(embedIntoHBoxLayout(treeView), tr("&Tree View"));
  result->addTab(embedIntoHBoxLayout(tableWidget), tr("T&able"));
  result->addTab(embedIntoHBoxLayout(listView), tr("&List"));
  result->addTab(embedIntoHBoxLayout(iconModeListView), tr("&Icon Mode List"));
  return result;
}

QToolBox *WindowContent::createTextToolBox() {
  auto *result = createWidget<QToolBox>("toolBox");

  const QString plainText = "One day you were walking around\n"
                            "Walking around the wrong side of town\n"
                            "You see a bulldozer\n"
                            "You say \"hmm I stick my dick in it\"";

  // Create centered/italic HTML rich text
  QString richText = "<html><head/><body><i>"_L1;
  for (const auto &line : QStringView{plainText}.split(u'\n'))
    richText += "<center>"_L1 + line + "</center>"_L1;
  richText += "</i></body></html>"_L1;

  auto *textEdit = createWidget1<QTextEdit>(richText, "textEdit");
  auto *plainTextEdit =
      createWidget1<QPlainTextEdit>(plainText, "plainTextEdit");

  m_systemInfoTextBrowser = createWidget<QTextBrowser>("systemInfoTextBrowser");
  QString     systemInfo;
  QTextStream str(&systemInfo);

  str << "<html><head /><body><h3>Qt build</h3><p>" << QLibraryInfo::build()
      << "</p><h3>Operating system</h3><p>";
  auto sysName = QSysInfo::prettyProductName();
  if (sysName == "Arch Linux"_L1) {
    str << "I use arch btw";
  } else {
    str << sysName;
  }
  str << "</p></body></html>";
  m_systemInfoTextBrowser->setHtml(systemInfo);

  result->addItem(embedIntoHBoxLayout(textEdit), tr("Text Edit"));
  result->addItem(embedIntoHBoxLayout(plainTextEdit), tr("Plain Text Edit"));
  result->addItem(embedIntoHBoxLayout(m_systemInfoTextBrowser),
                  tr("Text Browser"));
  return result;
}

QProgressBar *WindowContent::createProgressBar() {
  auto *bar = createWidget<QProgressBar>("progressBar");
  bar->setValue(69);

  return bar;
}
