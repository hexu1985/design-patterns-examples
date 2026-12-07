#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <iostream>

#include "Table.hpp"
#include "ThreadBase.hpp"

class EaterThread : public ThreadBase {
public:
    EaterThread(const std::string& name, Table& table, long seed)
        : ThreadBase(name, table), random_(seed) {}

    ~EaterThread() {
    }

    void run() override {
        while (!stop_requested_) {
            std::string cake = table_.take();
            // Java: Thread.sleep(random.nextInt(1000));
            int ms = random_() % 1000;  // 或 std::uniform_int_distribution
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        }
    }

private:
    std::mt19937 random_;
};
