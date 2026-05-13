#include "sync_problems.h"
#include <iostream>
#include <thread>
#include <vector>
#include <unistd.h>    // for sleep()
#include <semaphore.h> // POSIX 信号量
#include <mutex>

using namespace std;

// 缓冲区大小
const int BUFFER_SIZE = 5;
int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

// 同步机制
sem_t empty_sem; // 记录缓冲区中有多少个空位
sem_t full_sem;  // 记录缓冲区中有多少个产品
mutex p_mutex;   // 互斥锁，保证对缓冲区的操作是互斥的

void producer(int id)
{
    for (int i = 0; i < 3; ++i)
    {             // 每个生产者生产 3 个物品
        sleep(1); // 模拟生产耗时

        sem_wait(&empty_sem); // 等待空位 (empty--)
        p_mutex.lock();       // 锁定缓冲区 (加锁)

        // 放入产品
        buffer[in] = 100 * id + i;
        cout << "[生产者 " << id << "] 生产了数据: " << buffer[in] << " 放在位置 " << in << endl;
        in = (in + 1) % BUFFER_SIZE;

        p_mutex.unlock();    // 解锁缓冲区
        sem_post(&full_sem); // 增加产品数量信号 (full++)
    }
}

void consumer(int id)
{
    for (int i = 0; i < 3; ++i)
    {             // 每个消费者消费 3 个物品
        sleep(2); // 模拟消费耗时（消费得比生产慢点）

        sem_wait(&full_sem); // 等待产品 (full--)
        p_mutex.lock();      // 锁定缓冲区

        // 取出产品
        int data = buffer[out];
        cout << "  [消费者 " << id << "] 消费了数据: " << data << " 拿走自位置 " << out << endl;
        out = (out + 1) % BUFFER_SIZE;

        p_mutex.unlock();     // 解锁缓冲区
        sem_post(&empty_sem); // 增加空位信号 (empty++)
    }
}

void run_producer_consumer()
{
    cout << "\n>>> 开始执行【生产者-消费者问题】 (按 Ctrl+C 可提前强制退出) <<<\n";

    // 初始化信号量
    // 参数2: 0 表示属于同一进程的线程间共享
    // 参数3: 初始值
    sem_init(&empty_sem, 0, BUFFER_SIZE); // 初始时有 BUFFER_SIZE 个空位
    sem_init(&full_sem, 0, 0);            // 初始时有 0 个产品

    vector<thread> producers;
    vector<thread> consumers;

    // 创建 3 个生产者和 3 个消费者
    for (int i = 1; i <= 3; ++i)
    {
        producers.push_back(thread(producer, i));
        consumers.push_back(thread(consumer, i));
    }

    // 等待所有线程执行完毕
    for (auto &p : producers)
        p.join();
    for (auto &c : consumers)
        c.join();

    // 销毁信号量
    sem_destroy(&empty_sem);
    sem_destroy(&full_sem);

    cout << ">>> 【生产者-消费者问题】 演示结束 <<<\n";
}
