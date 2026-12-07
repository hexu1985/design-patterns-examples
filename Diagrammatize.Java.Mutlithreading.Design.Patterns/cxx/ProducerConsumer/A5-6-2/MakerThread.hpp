#pragma once

#include <string>
#include <random>
#include <chrono>
#include <mutex>
#include <iostream>

#include "Table.hpp"
#include "Thread.hpp"
#include "current_thread.hpp"

class MakerThread : public Thread {
public:
    MakerThread(const std::string& name, Table& table, long seed)
        : Thread(name), table_(table), random_(seed) {}

    ~MakerThread() {
    }

    void run() override {
        std::uniform_int_distribution<int> dist(0, 999);
        while (!current_thread::interrupted()) {
            // Java: Thread.sleep(random.nextInt(1000));
            std::this_thread::sleep_for(
                    std::chrono::milliseconds(dist(random_)));

            std::string cake =
                "[ Cake No." + std::to_string(nextId()) +
                " by " + current_thread::get_thread_name() + " ]";
            table_.put(cake);
        }
    }

private:
    // 对应 Java 的 private static synchronized int nextId()
    static int nextId() {
        std::lock_guard<std::mutex> lock(id_mutex_);
        return id_++;
    }

    Table& table_;
    std::mt19937 random_;

    static int id_;                 // 蛋糕的流水号（所有糕点师共用）
    static std::mutex id_mutex_;    // 保护 id_ 的锁
};
