#pragma once

#include <atomic>
#include <string>

struct ThreadInfo {
    std::atomic<bool> stop_requested{false};
    std::string name;
};


