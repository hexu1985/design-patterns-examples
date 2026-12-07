#pragma once

#include <atomic>

struct ThreadInfo {
    std::atomic<bool> stop_requested{false};
};


