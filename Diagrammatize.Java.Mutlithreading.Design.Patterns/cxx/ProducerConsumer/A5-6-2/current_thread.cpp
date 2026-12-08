#include "current_thread.hpp"

namespace current_thread {

std::shared_ptr<ThreadInfo>& get_thread_info_ref() {
    static thread_local std::shared_ptr<ThreadInfo> thread_info;
    return thread_info;
}

void set_thread_info(std::shared_ptr<ThreadInfo> thread_info) {
    auto& thread_info_ref = get_thread_info_ref();
    thread_info_ref = thread_info;
}

void interrupt() {
    std::shared_ptr<ThreadInfo> thread_info = get_thread_info_ref();
    if (thread_info == nullptr) {
        return;
    }
    thread_info->stop_requested.store(true);
}

bool interrupted() {
    std::shared_ptr<ThreadInfo> thread_info = get_thread_info_ref();
    if (thread_info == nullptr) {
        return false;
    }
    return thread_info->stop_requested.load();
}

const std::string& get_thread_name() {
    std::shared_ptr<ThreadInfo> thread_info = get_thread_info_ref();
    if (thread_info == nullptr) {
        static const std::string none;
        return none;
    }
    return thread_info->name;
}

}   // namespace current_thread

