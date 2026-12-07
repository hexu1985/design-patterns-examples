#pragma once

#include "ThreadInfo.hpp"
#include <memory>

namespace current_thread {

void set_thread_info(std::shared_ptr<ThreadInfo> thread_info);

void interrupt();

bool interrupted();

}   // namespace current_thread
