#include "memory_manager.h"
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    cout << "操作系统课程设计：内存管理 - 页面置换算法" << endl;
    cout << "==========================================" << endl;

    // 这是教材中经典的页面访问序列
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};

    // 设置物理内存块的数量 (也就是我们的“容量”或者“内存槽位数”)
    int capacity = 3;

    cout << "物理内存块数量 (Capacity): " << capacity << endl;
    cout << "页面访问序列: ";
    for (int p : pages)
        cout << p << " ";
    cout << "\n";

    MemoryManager manager;

    // 运行 FIFO
    manager.fifo(pages, capacity);

    // 运行 LRU
    manager.lru(pages, capacity);

    // ================= 新增：动态分区分配 (首次适应 FF) =================
    cout << "\n\n操作系统课程设计：内存管理 - 动态分区分配" << endl;
    cout << "==========================================" << endl;

    // 设定一块总容量为 100 KB 的连续内存
    int total_memory = 100;

    // 我们用一个序列来模拟一系列的分配和回收操作。
    // size > 0 表示：进程请求分配大小为 size 的内存
    // size == 0 表示：该进程执行完毕，请求系统回收它的内存
    vector<MemRequest> reqs = {
        {1, 20}, // P1 请求 20KB
        {2, 30}, // P2 请求 30KB
        {3, 10}, // P3 请求 10KB
        {2, 0},  // P2 归还内存 (回收30KB)
        {4, 15}, // P4 请求 15KB，来看看它是填到P2流出的洞里还是后面
        {1, 0},  // P1 归还 20KB
        {5, 40}  // P5 请求 40KB，测验是否存在足够的连续空间
    };

    manager.first_fit(total_memory, reqs);
    manager.best_fit(total_memory, reqs);

    return 0;
}
