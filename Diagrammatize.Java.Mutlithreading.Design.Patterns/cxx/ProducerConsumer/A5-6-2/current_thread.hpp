#pragma once

#include "ThreadInfo.hpp"
#include <memory>

namespace current_thread {

void set_thread_info(std::shared_ptr<ThreadInfo> thread_info);

void interrupt();

bool interrupted();

const std::string& get_thread_name();

}   // namespace current_thread
