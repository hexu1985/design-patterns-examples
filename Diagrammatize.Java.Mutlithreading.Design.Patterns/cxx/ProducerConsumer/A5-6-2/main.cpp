#include "Table.hpp"
#include "MakerThread.hpp"
#include "EaterThread.hpp"
#include <iostream>
#include <memory>
#include <thread>
#include <chrono>

int main() {
    Table table(3);  // 创建一个能放置 3 个蛋糕的桌子

    std::vector<std::shared_ptr<Thread>> threads = {
        std::make_shared<MakerThread>("MakerThread-1", table, 31415),
        std::make_shared<MakerThread>("MakerThread-2", table, 92653),
        std::make_shared<MakerThread>("MakerThread-3", table, 58979),
        std::make_shared<EaterThread>("EaterThread-1", table, 32384),
        std::make_shared<EaterThread>("EaterThread-2", table, 62643),
        std::make_shared<EaterThread>("EaterThread-3", table, 38327)};

    // 启动线程
    for (int i = 0; i < threads.size(); i++) {
        threads[i]->start();
    }

    // 休眠约10秒
    std::this_thread::sleep_for(std::chrono::seconds(10));

    std::cout << "***** interrupt *****" << std::endl;

    // 中断
    for (int i = 0; i < threads.size(); i++) {
        threads[i]->interrupt();
    }

    table.wakeup_all();

    return 0;
}
