#include <array>
// #include <csignal>
#include <type_traits>
#include <utility>

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QString>
#include <QStringView>
#include <QUrl>
#include <QtGlobal>
#include <QtLogging>
#include <unistd.h>

#include "buildinfo.h"
#include "colors.h"
#include "compositor_support.h"
#include "config.h"
#include "crash_handler.h"
#include "dbusimage.h"
#include "gamemode.h"
#include "icon_provider.h"
#include "instance_info.h"
#include "keyboard_layout_serializer.h"
#include "paths.h"
#include "shell_global.h"
#include "statusnotifierhost.h"
#include "statusnotifierwatcher.h"
#include "systeminfo.h"
#include "systemtime.h"
#include "toplevel_manager.h"
#include "workspace_manager.h"

#ifdef ENABLE_HYPRLAND_SUPPORT
#include "hyprland.h"
#endif

namespace {
constexpr std::array<char, 63> digits63{
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"};

template <typename T>
  requires std::is_integral_v<T>
QString toBase62(T number) {
  // 62 + null terminator
  QString result;

  while (number > 0) {
    result.append(digits63.at(number % 62));
    number /= 62;
  }

  return result;
}
} // namespace

int main(int argc, char *argv[]) {
  if (ns::crash::check_is_crash()) {
    return 0;
  }

  // clang-format off
  qSetMessagePattern(
    "%{if-debug}\033[1;34m[DEBUG]\033[0m%{endif}"
    "%{if-info}\033[1;32m [INFO]\033[0m%{endif}"
    "%{if-warning}\033[1;33m [WARN]\033[0m%{endif}"
    "%{if-critical}\033[1;31m[CRITICAL]\033[0m%{endif}"
    "%{if-fatal}\033[1;31m[FATAL]%{endif}"
    " %{if-category}%{category}: %{endif}"
    "%{message}\033[0m"
  );
  // clang-format on

  ns::crash::init_crash_handler();

  QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
  QGuiApplication::setApplicationName("nightshell");

  QGuiApplication       app(argc, argv);
  QQmlApplicationEngine engine;

  auto        now = QDateTime::currentDateTime();
  const pid_t pid = getpid();

  auto inst       = InstanceInfo::current();
  inst.instanceId = toBase62(pid) + toBase62(now.currentSecsSinceEpoch());
  inst.pid        = pid;
  inst.launchTime = std::move(now);

  ns::crash::store_instance_info(inst);

  qInfo() << "Instance ID:" << inst.instanceId;

  // Uncomment to test crash handler
  // raise(SIGSEGV);

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      [] { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  engine.addImageProvider(
      QString(ns::iconprovider::PROVIDER_PREFIX_STR),
      new ns::iconprovider::IconProvider(NS_DEFAULT_DATADIR "/icons"));

  engine.addImageProvider(QString(ns::dbusprovider::PROVIDER_PREFIX_STR),
                          new ns::dbusprovider::DBusPixmapProvider());

  ns::utils::Paths pathsSingleton{};
  engine.setExternalSingletonInstance("ns.plugins.Utils", "Paths",
                                      &pathsSingleton);

  auto *configSingleton = new ns::configs::Config();
  engine.setExternalSingletonInstance("ns.plugins.Configs", "Config",
                                      configSingleton);

  ns::wayland::CompositorData compositorData{
      ns::wayland::CompositorSupport::Hyprland};

  ns::utils::SystemInfo systemInfoSingleton{};
  engine.setExternalSingletonInstance("ns.plugins.Utils", "SystemInfo",
                                      &systemInfoSingleton);

  ns::wayland::workspaces::WorkspaceManager workspaceManager{
      &compositorData, &app};
  workspaceManager.startup();

  ns::wayland::toplevels::ToplevelManager toplevelManager{
      &compositorData, &app};
  toplevelManager.startup();

  ns::ShellGlobal shellGlobalSingleton{
      {.compositorData   = &compositorData,
       .workspaceManager = &workspaceManager,
       .toplevelManager  = &toplevelManager},
      QString(ns::iconprovider::PROVIDER_PREFIX_STR),
      &app,
      nullptr
  };
  engine.setExternalSingletonInstance("ns.plugins.Core", "ShellGlobal",
                                      &shellGlobalSingleton);

  ns::utils::KeyboardLayoutXMLSerializer keyboardLayoutXMLSerializer{
      nullptr, &app};

  ns::services::Gamemode gamemodeService{&app};
  engine.setExternalSingletonInstance("ns.plugins.Services", "Gamemode",
                                      &gamemodeService);

  ns::utils::SystemTime systemTimeService{&app};
  engine.setExternalSingletonInstance("ns.plugins.Services", "SystemTime",
                                      &systemTimeService);

  auto colorsService = new ns::configs::ColorsConfig;
  colorsService->parse();
  engine.setExternalSingletonInstance("ns.plugins.Configs", "Colors",
                                      colorsService);

#ifdef ENABLE_HYPRLAND_SUPPORT
  auto hyprlandSingleton = new ns::wayland::hyprland::Hyprland(
      {.shellGlobal                 = &shellGlobalSingleton,
       .keyboardLayoutXMLSerializer = &keyboardLayoutXMLSerializer,
       .gamemodeService             = &gamemodeService},
      &app);

  engine.setExternalSingletonInstance("ns.plugins.Wayland.Hyprland", "Hyprland",
                                      hyprlandSingleton);
#endif

  auto statusWatcher = new ns::systemtray::StatusNotifierWatcher();
  auto statusHost    = new ns::systemtray::StatusNotifierHost();
  statusWatcher->setStatusNotifierHost(statusHost);

  engine.loadFromModule("ns", "Main");

  return app.exec();
}
