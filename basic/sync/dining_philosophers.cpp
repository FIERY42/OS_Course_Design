#include "sync_problems.h"
#include <iostream>
#include <thread>
#include <vector>
#include <unistd.h>
#include <mutex>

using namespace std;

const int NUM_PHILOSOPHERS = 5;
// 5 根筷子，每根筷子都是一个互斥锁
mutex chopsticks[NUM_PHILOSOPHERS];

// 为了防止打印输出时的字符交错，再加一把专门用来打印的锁
mutex cout_mutex;

void log_action(int id, const string &action)
{
    cout_mutex.lock();
    cout << "[哲学家 " << id << "] " << action << endl;
    cout_mutex.unlock();
}

void philosopher(int id)
{
    int left_chopstick = id;
    int right_chopstick = (id + 1) % NUM_PHILOSOPHERS;

    for (int i = 0; i < 2; ++i)
    { // 每个人吃两顿饭
        log_action(id, "正在思考 (Thinking)...");
        sleep(1); // 思考一会儿

        log_action(id, "饿了，准备拿筷子...");

        // 避免死锁的核心策略：规定奇数号先拿左手边，偶数号先拿右手边
        if (id % 2 == 0)
        {
            chopsticks[left_chopstick].lock();
            chopsticks[right_chopstick].lock();
        }
        else
        {
            chopsticks[right_chopstick].lock();
            chopsticks[left_chopstick].lock();
        }

        // ----------- 拿到两根筷子了，开始吃饭 -----------
        log_action(id, "成功拿到两根筷子，开始进餐 (Eating) !!!");
        sleep(1); // 吃饭耗时
        // ---------------------------------------------

        // 放下筷子
        chopsticks[left_chopstick].unlock();
        chopsticks[right_chopstick].unlock();
        log_action(id, "吃饱了，放下双筷。");
    }
}

void run_dining_philosophers()
{
    cout << "\n>>> 开始执行【哲学家进餐问题 (破坏环路避免死锁)】 <<<\n";

    vector<thread> philosophers;
    // 创建 5 个哲学家线程
    for (int i = 0; i < NUM_PHILOSOPHERS; ++i)
    {
        philosophers.push_back(thread(philosopher, i));
    }

    for (auto &p : philosophers)
    {
        p.join();
    }

    cout << ">>> 【哲学家进餐问题】 演示结束 <<<\n";
}
