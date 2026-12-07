#pragma once

#include <string>
#include <thread>
#include <memory>
#include <atomic>
#include <functional>

#include "ThreadInfo.hpp"
#include "InterruptedException.hpp"
#include "current_thread.hpp"

class Thread {
private:
    void routine() {
        current_thread::set_thread_info(thread_info_);
        try {
            this->run();
        } catch (const InterruptedException&) {
        }
    }

public:
    Thread(const std::string& name): thread_info_(std::make_shared<ThreadInfo>()) {
        thread_info_->name = name;
    }

    virtual ~Thread() {
        interrupt();
        if (thread_.joinable()) {
            join();
        }
    }
    
    virtual void run() = 0;
    
    void interrupt() {
        thread_info_->stop_requested.store(true);
    } 
    
    void start() {
        thread_ = std::thread([this]() { this->routine(); });
    }

    void join() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }

private:
    std::thread thread_;
    std::shared_ptr<ThreadInfo> thread_info_;
};

