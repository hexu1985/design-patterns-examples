#pragma once

#include <string>
#include <chrono>
#include <iostream>
#include <thread>
#include <atomic>

#include "Table.hpp"

class ClearThread {
private:
    std::string name_;
    Table& table_;
    std::thread thread_;

    void run() {
        current_thread::set_thread_name(name_);
        try {
            while (true) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                std::cout << "===== " << getName() << " clears =====" << std::endl;
                table_.clear();
            }
        } catch (const std::exception& e) {
            // 对应 Java 的 InterruptedException 处理（C++ 里 sleep_for 不会抛中断异常）
        }
    }

public:
    ClearThread(std::string name, Table& table)
        : name_(std::move(name)), table_(table) {}

    // 启动线程（对应 Java 的 start()）
    void start() {
        thread_ = std::thread(&ClearThread::run, this);
    }

    // 线程名（对应 getName()）
    const std::string& getName() const { return name_; }

    ~ClearThread() {
        thread_.join();
    }
};
