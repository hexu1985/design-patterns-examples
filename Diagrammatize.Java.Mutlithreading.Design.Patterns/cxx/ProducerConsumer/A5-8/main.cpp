#include "Table.hpp"
#include "MakerThread.hpp"
#include "EaterThread.hpp"
#include "LazyThread.hpp"

int main() {
    Table table(3);  // 创建一个能放置 3 个蛋糕的桌子

    MakerThread maker1("MakerThread-1", table, 31415);
    MakerThread maker2("MakerThread-2", table, 92653);
    MakerThread maker3("MakerThread-3", table, 58979);
    EaterThread eater1("EaterThread-1", table, 32384);
    EaterThread eater2("EaterThread-2", table, 62643);
    EaterThread eater3("EaterThread-3", table, 38327);
    LazyThread lazy1("LazyThread-1", table);
    LazyThread lazy2("LazyThread-2", table);
    LazyThread lazy3("LazyThread-3", table);
    LazyThread lazy4("LazyThread-4", table);
    LazyThread lazy5("LazyThread-5", table);
    LazyThread lazy6("LazyThread-6", table);
    LazyThread lazy7("LazyThread-7", table);

    maker1.start();
    maker2.start();
    maker3.start();
    eater1.start();
    eater2.start();
    eater3.start();
    lazy1.start();
    lazy2.start();
    lazy3.start();
    lazy4.start();
    lazy5.start();
    lazy6.start();
    lazy7.start();

    return 0;
}
