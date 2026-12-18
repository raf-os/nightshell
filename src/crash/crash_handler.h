#pragma once

#include "instance_info.h"

namespace ns::crash {
void store_instance_info(const InstanceInfo &info);
void init_crash_handler();
bool check_is_crash();
} // namespace ns::crash
