#pragma once

#include "thread_interrupt.hpp"
#include "InterruptedException.hpp"
#include <iostream>
#include <chrono>

class Host {
public:
    static void execute(int count) {
        for (int i = 0; i < count; i++) {
            if (current_thread::interrupted()) {
                throw InterruptedException();
            }
            doHeavyJob();
        }
    }

private:
    static void doHeavyJob() {
        std::cout << "doHeavyJob BEGIN" << std::endl;
        auto start = std::chrono::system_clock::now();
        while (std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::system_clock::now() - start).count() < 10000) {
            // busy loop
        }
        std::cout << "doHeavyJob END" << std::endl;
    }
};

