#include "InterruptedException.hpp"
#include "thread_interrupt.hpp"
#include "Host.hpp"
#include "Thread.hpp"

#include <iostream>

int main() {
    // 执行 Host 繁重处理的线程
    Thread executor([] {
            std::cout << "Host.execute BEGIN" << std::endl;
            try {
                Host::execute(100);
            } catch (const InterruptedException& e) {
                // 等价于 Java 的 e.printStackTrace()
                std::cerr << "Host's thread catch InterruptedException" << std::endl;
            }
            std::cout << "Host.execute END" << std::endl;
            });

    // 启动
    executor.start();

    // 休眠约 15 秒
    std::this_thread::sleep_for(std::chrono::seconds(15));

    // 取消
    std::cout << "***** interrupt *****" << std::endl;
    executor.interrupt();

    executor.join();
    return 0;
}
