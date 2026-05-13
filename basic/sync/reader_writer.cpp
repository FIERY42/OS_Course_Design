#include "sync_problems.h"
#include <iostream>
#include <thread>
#include <vector>
#include <unistd.h>
#include <semaphore.h>
#include <mutex>

using namespace std;

// 共享数据
int shared_data = 0;
int read_count = 0; // 当前有多少个读者正在读取

// 同步机制
mutex r_mutex; // 互斥锁：专门用来保护 read_count 这个变量不被并发写错
sem_t rw_sem;  // 信号量：用来保证“读-写”互斥、“写-写”互斥

void reader(int id)
{
    for (int i = 0; i < 2; ++i)
    {
        sleep(1);

        // 读者准备进入
        r_mutex.lock();
        read_count++;
        if (read_count == 1)
        {
            // 如果我是第一个进来的读者，我就负责把写入权限锁住，防止别人写
            sem_wait(&rw_sem);
        }
        r_mutex.unlock();

        // ----------------- 真正的读取操作开始 -----------------
        cout << "[读者 " << id << "] 正在读取数据: " << shared_data
             << " (当前共 " << read_count << " 个读者)" << endl;
        usleep(500000); // 读取耗时 0.5秒
        // ----------------- 真正的读取操作结束 -----------------

        // 读者准备离开
        r_mutex.lock();
        read_count--;
        if (read_count == 0)
        {
            // 如果我是最后一个走的读者，我就负责把写入权限还回去，允许别人写
            sem_post(&rw_sem);
        }
        r_mutex.unlock();
    }
}

void writer(int id)
{
    for (int i = 0; i < 2; ++i)
    {
        sleep(2);

        // 写者进入前，必须拿到读写信号量 (rw_sem), 这保证了绝对的互斥
        sem_wait(&rw_sem);

        // ----------------- 真正的写入操作开始 -----------------
        shared_data += 10;
        cout << "  [写者 " << id << "] 修改了数据 => " << shared_data << endl;
        usleep(500000); // 写入耗时
        // ----------------- 真正的写入操作结束 -----------------

        sem_post(&rw_sem);
    }
}

void run_reader_writer()
{
    cout << "\n>>> 开始执行【读者-写者问题 (读者优先)】 <<<\n";

    // 初始化读写互斥信号量，初始设为 1
    sem_init(&rw_sem, 0, 1);
    shared_data = 0;
    read_count = 0;

    vector<thread> readers;
    vector<thread> writers;

    // 创建 3 个读者 和 2 个写者
    for (int i = 1; i <= 3; ++i)
        readers.push_back(thread(reader, i));
    for (int i = 1; i <= 2; ++i)
        writers.push_back(thread(writer, i));

    for (auto &r : readers)
        r.join();
    for (auto &w : writers)
        w.join();

    sem_destroy(&rw_sem);
    cout << ">>> 【读者-写者问题】 演示结束 <<<\n";
}
