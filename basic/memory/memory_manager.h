#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <vector>

// 用于动态分区分配的请求结构体
struct MemRequest
{
    int pid;  // 进程ID
    int size; // 请求的内存大小
};

// 内存分区块结构体
struct Partition
{
    int pid; // 占用该分区的进程ID，-1表示空闲
    int start_address; // 起始地址
    int size;          // 分区大小
    bool is_free;      // 是否空闲
};

class MemoryManager
{
public:
    // FIFO (先进先出) 页面置换算法
    void fifo(const std::vector<int> &pages, int capacity);

    // LRU (最近最久未使用) 页面置换算法
    void lru(const std::vector<int> &pages, int capacity);

    // FF (首次适应) 动态分区分配算法
    void first_fit(int total_capacity, const std::vector<MemRequest> &requests);
    // BF (最佳适应) 动态分区分配算法
    void best_fit(int total_capacity, const std::vector<MemRequest> &requests);

private:
    // 辅助函数：用来打印每一步内存里装了哪些页面
    void print_step(int current_page, const std::vector<int> &frames, bool is_fault);
};

#endif
