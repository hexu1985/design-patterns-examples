#pragma once

#include "thread_name.hpp"
#include "Table.hpp"

class ThreadBase {
protected:
    std::string name_;
    Table& table_;
    std::thread thread_;
    std::atomic<bool> stop_requested_{false};
    
private:
    void routine() {
        current_thread::set_thread_name(name_);
        try {
            this->run();
        } catch (const InterruptedException&) {
        }
    }

public:
    ThreadBase(const std::string& name, Table& table): name_(name), table_(table) {
    }

    virtual ~ThreadBase() {
        join();
    }
    
    virtual void run() = 0;
    
    void interrupt() {
        stop_requested_ = true;
        table_.interrupt();
    } 
    
    void start() {
        thread_ = std::thread([this]() { this->routine(); });
    }

    void join() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }
};


