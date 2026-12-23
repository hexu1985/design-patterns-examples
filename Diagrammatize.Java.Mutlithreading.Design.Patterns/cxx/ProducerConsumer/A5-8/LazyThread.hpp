#include <string>
#include <thread>
#include <chrono>
#include <iostream>

#include "Table.hpp"

class LazyThread {
public:
    LazyThread(const std::string& name, Table& table)
        : name_(name), table_(table) {}

    ~LazyThread() {
        join();
    }

    // 启动线程
    void start() {
        thread_ = std::thread(&LazyThread::run, this);
    }

    // 等待线程结束
    void join() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }

    void run() {
        current_thread::set_thread_name(name_);
        try {
            while (true) {
                table_.wait();
                std::cout << name_ << " is notified!" << std::endl;
            }
        } catch (...) {
            // 对应 Java 的 InterruptedException 处理（此处为空）
        }
    }

private:
    std::string name_;
    Table& table_;
    std::thread thread_;
};
