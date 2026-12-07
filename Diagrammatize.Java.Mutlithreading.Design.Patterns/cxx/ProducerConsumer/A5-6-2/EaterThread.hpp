#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <iostream>

#include "Table.hpp"
#include "Thread.hpp"
#include "current_thread.hpp"

class EaterThread : public Thread {
public:
    EaterThread(const std::string& name, Table& table, long seed)
        : Thread(name), table_(table), random_(seed) {}

    ~EaterThread() {
    }

    void run() override {
        while (!current_thread::interrupted()) {
            std::string cake = table_.take();
            // Java: Thread.sleep(random.nextInt(1000));
            int ms = random_() % 1000;  // 或 std::uniform_int_distribution
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        }
    }

private:
    Table& table_;
    std::mt19937 random_;
};
