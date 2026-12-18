#include "gamemode.h"

namespace ns::services {
Gamemode::Gamemode(QObject *parent) : QObject(parent) {}

QBindable<bool> Gamemode::bindableActive() { return &b_active; }

void Gamemode::toggleActive() { b_active = !b_active.value(); }

} // namespace ns::services
