#include "memory_manager.h"
#include <iostream>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <iomanip>

using namespace std;

void MemoryManager::print_step(int current_page, const vector<int> &frames, bool is_fault)
{
    cout << "访问页面 " << current_page << " :\t[ ";
    for (int frame : frames)
    {
        cout << frame << " ";
    }
    // 为了格式对齐，如果内存框没装满，补点空格
    for (size_t i = frames.size(); i < 4; ++i)
        cout << "- "; // 假设最多容量暂设几个，这里只做简单对齐

    cout << "]\t" << (is_fault ? " -> 发生缺页 (Fault)" : " -> 命中 (Hit)") << endl;
}

void MemoryManager::fifo(const vector<int> &pages, int capacity)
{
    unordered_set<int> in_memory; // 用于快速查找某个页面是否在内存中
    queue<int> page_queue;        // 记录谁最先放进来的 (排队)
    vector<int> frames;           // 只是为了打印显示当前内存长啥样

    int faults = 0; // 缺页次数

    cout << "\n===== FIFO (先进先出) 页面置换 =====" << endl;
    for (int page : pages)
    {
        // 条件1: 页面不在内存里 (发生缺页！)
        if (in_memory.find(page) == in_memory.end())
        {
            faults++;

            // 如果内存满了，需要把最老的一个踢出去
            if (in_memory.size() == (size_t)capacity)
            {
                int oldest = page_queue.front();
                page_queue.pop();
                in_memory.erase(oldest); // 从内存集合里删掉

                // 从显示列表里找到那个老页面，替换成新页面
                auto it = find(frames.begin(), frames.end(), oldest);
                if (it != frames.end())
                {
                    *it = page;
                }
            }
            else
            {
                // 内存还没满，直接加进来
                frames.push_back(page);
            }
            // 新来的页面进队列、进内存集合
            in_memory.insert(page);
            page_queue.push(page);

            print_step(page, frames, true);
        }
        else
        {
            // 条件2: 页面已经在内存里了 (命中！)
            // FIFO 只要命中了，也不改变它先来后到的顺序
            print_step(page, frames, false);
        }
    }

    double fault_rate = (double)faults / pages.size() * 100.0;
    cout << "----------------------------------" << endl;
    cout << "总访问次数: " << pages.size() << endl;
    cout << "缺页次数: " << faults << endl;
    cout << "缺页率: " << fixed << setprecision(2) << fault_rate << "%" << endl;
}

void MemoryManager::lru(const vector<int> &pages, int capacity)
{
    vector<int> frames; // 记录当前内存里面的页面
    int faults = 0;

    cout << "\n===== LRU (最近最久未使用) 页面置换 =====" << endl;
    for (int page : pages)
    {
        auto it = find(frames.begin(), frames.end(), page);

        // 条件1: 没找到，发生缺页！
        if (it == frames.end())
        {
            faults++;
            // 内存满了，踢掉“最近最久未使用”的
            // 在我们的模拟中，frames 的第0个元素就是最久没用的，
            // 每次新来或用到，我们就把它放到 vector 的最后面。
            if (frames.size() == (size_t)capacity)
            {
                frames.erase(frames.begin()); // 踢掉最前面的
            }
            frames.push_back(page); // 新来的放最后面
            print_step(page, frames, true);
        }
        else
        {
            // 条件2: 找到了，命中！
            // LRU 的核心: 只要被访问了，它就不再是“久未使用”的了，要挪到最后面更新状态
            frames.erase(it);
            frames.push_back(page);
            print_step(page, frames, false);
        }
    }

    double fault_rate = (double)faults / pages.size() * 100.0;
    cout << "----------------------------------" << endl;
    cout << "总访问次数: " << pages.size() << endl;
    cout << "缺页次数: " << faults << endl;
    cout << "缺页率: " << fixed << setprecision(2) << fault_rate << "%" << endl;
}

void MemoryManager::first_fit(int total_capacity, const vector<MemRequest> &requests)
{
    // 初始状态下，整个内存是一个巨大的空闲分区
    vector<Partition> partitions = {{-1, 0, total_capacity, true}};

    cout << "\n===== FF (首次适应) 动态分区分配 =====" << endl;
    cout << "初始内存容量: " << total_capacity << " KB" << endl;

    for (const auto &req : requests)
    {
        if (req.size > 0)
        {
            // 分配内存
            cout << "\n-> 请求分配 " << req.size << " KB 给进程 P" << req.pid << endl;
            bool allocated = false;

            // 首次适应(First Fit)的核心：从头遍历，找到第一个放得下的空闲分区
            for (auto it = partitions.begin(); it != partitions.end(); ++it)
            {
                if (it->is_free && it->size >= req.size)
                {
                    if (it->size > req.size)
                    {
                        // 这个空闲分区比请求的还要大，需要切分（劈开）
                        Partition new_part = {-1, it->start_address + req.size, it->size - req.size, true};
                        it->pid = req.pid;
                        it->size = req.size;
                        it->is_free = false;
                        // 把剩下的那一半空闲分区插到后面
                        partitions.insert(it + 1, new_part);
                    }
                    else
                    {
                        // 大小刚好合适，直接占用
                        it->pid = req.pid;
                        it->is_free = false;
                    }
                    allocated = true;
                    break; // 找到了就立刻停止遍历，这就是“首次”适应的意思
                }
            }
            if (!allocated)
            {
                cout << "   [失败] 找不到连续且足够大的空闲分区！" << endl;
            }
        }
        else
        {
            // 回收内存
            cout << "\n-> 回收进程 P" << req.pid << " 的内存" << endl;
            for (auto it = partitions.begin(); it != partitions.end(); ++it)
            {
                if (!it->is_free && it->pid == req.pid)
                {
                    it->is_free = true;
                    it->pid = -1;
                    break;
                }
            }

            // 合并相邻的空闲碎片 (极为关键的一步)
            for (auto it = partitions.begin(); it != partitions.end() - 1;)
            {
                if (it->is_free && (it + 1)->is_free)
                {
                    it->size += (it + 1)->size;
                    partitions.erase(it + 1);
                }
                else
                {
                    ++it;
                }
            }
        }

        // 打印当前内存全貌
        cout << "   当前内存图景: ";
        for (const auto &p : partitions)
        {
            if (p.is_free)
                cout << "[空闲: " << p.size << "KB] ";
            else
                cout << "[P" << p.pid << ": " << p.size << "KB] ";
        }
        cout << endl;
    }
}

void MemoryManager::best_fit(int total_capacity, const vector<MemRequest>& requests) {
    // 初始状态下，整个内存是一个巨大的空闲分区
    vector<Partition> partitions = {{-1, 0, total_capacity, true}};

    cout << "\n===== BF (最佳适应) 动态分区分配 =====" << endl;
    cout << "初始内存容量: " << total_capacity << " KB" << endl;

    for (const auto& req : requests) {
        if (req.size > 0) {
            // 分配内存
            cout << "\n-> 请求分配 " << req.size << " KB 给进程 P" << req.pid << endl;
            bool allocated = false;
            
            auto best_it = partitions.end();
            int min_size_diff = 9999999;
            
            // 最佳适应(Best Fit)的核心：遍历所有空闲分区，找到大小大于等于需求，且相差最小的那个！
            for (auto it = partitions.begin(); it != partitions.end(); ++it) {
                if (it->is_free && it->size >= req.size) {
                    int diff = it->size - req.size;
                    if (diff < min_size_diff) {
                        min_size_diff = diff;
                        best_it = it;
                    }
                }
            }
            
            if (best_it != partitions.end()) {
                if (best_it->size > req.size) {
                    // 这个空闲分区比请求的大，需要切分（劈开）
                    // 注意这里的下标操作因为可能会导致迭代器失效，需要小心处理
                    Partition new_part = {-1, best_it->start_address + req.size, best_it->size - req.size, true};
                    best_it->pid = req.pid;
                    best_it->size = req.size;
                    best_it->is_free = false;
                    partitions.insert(best_it + 1, new_part);
                } else {
                    // 大小刚好合适，直接占用
                    best_it->pid = req.pid;
                    best_it->is_free = false;
                }
                allocated = true;
            }
            
            if (!allocated) {
                cout << "   [失败] 找不到连续且足够大的空闲分区！(引发内存碎片问题)" << endl;
            }
        } else {
            // 回收内存 (req.size == 0)
            cout << "\n-> 回收进程 P" << req.pid << " 的内存" << endl;
            for (auto it = partitions.begin(); it != partitions.end(); ++it) {
                if (!it->is_free && it->pid == req.pid) {
                    it->is_free = true;
                    it->pid = -1;
                    break;
                }
            }
            
            // 回收完毕后，尝试“合并”相邻的空闲碎片
            for (auto it = partitions.begin(); it != partitions.end() - 1; ) {
                if (it->is_free && (it + 1)->is_free) {
                    it->size += (it + 1)->size; // 把后面那一块的大小加过来
                    partitions.erase(it + 1);   // 删掉原本后面那块
                } else {
                    ++it;
                }
            }
        }
        
        // 打印当前内存全貌
        cout << "   当前内存图景: ";
        for (const auto& p : partitions) {
            if (p.is_free) cout << "[空闲: " << p.size << "KB] ";
            else cout << "[P" << p.pid << ": " << p.size << "KB] ";
        }
        cout << endl;
    }
}
