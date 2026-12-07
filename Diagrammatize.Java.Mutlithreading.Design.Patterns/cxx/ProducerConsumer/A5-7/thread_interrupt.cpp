#include "thread_interrupt.hpp"

#include <atomic>

namespace current_thread {

std::atomic<bool>& get_thread_interrupt_flag_ref() {
    static thread_local std::atomic<bool> thread_interrupt_flag{false};
    return thread_interrupt_flag;
}

void interrupt() {
    auto& thread_interrupt_flag = get_thread_interrupt_flag_ref();
    thread_interrupt_flag.store(true);
}

bool interrupted() {
    auto& thread_interrupt_flag = get_thread_interrupt_flag_ref();
    return thread_interrupt_flag.load();
}

}   // namespace current_thread

