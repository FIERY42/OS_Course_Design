#include "scheduler.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <queue> // 引入队列，给时间片轮转使用

using namespace std;

// 按到达时间排序
bool compareArrivalTime(const Process &p1, const Process &p2)
{
    return p1.arrival_time < p2.arrival_time;
}

void Scheduler::fcfs(vector<Process> &processes)
{
    if (processes.empty())
        return;

    sort(processes.begin(), processes.end(), compareArrivalTime);

    int current_time = 0;
    for (auto &p : processes)
    {
        if (current_time < p.arrival_time)
        {
            current_time = p.arrival_time;
        }

        current_time += p.burst_time;
        p.completion_time = current_time;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;
        p.is_completed = true;
    }
}

void Scheduler::sjf(vector<Process> &processes)
{
    if (processes.empty())
        return;

    int current_time = 0;
    int completed_count = 0;
    int n = processes.size();

    while (completed_count < n)
    {
        int idx = -1;
        int min_burst = 999999;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival_time <= current_time && !processes[i].is_completed)
            {
                if (processes[i].burst_time < min_burst)
                {
                    min_burst = processes[i].burst_time;
                    idx = i;
                }
                // 如果运行时间相同，先到的先执行
                if (processes[i].burst_time == min_burst)
                {
                    if (processes[i].arrival_time < processes[idx].arrival_time)
                    {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1)
        {
            current_time += processes[idx].burst_time;
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time = processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            processes[idx].is_completed = true;
            completed_count++;
        }
        else
        {
            current_time++;
        }
    }
}

void Scheduler::rr(std::vector<Process> &processes, int time_quantum)
{
    if (processes.empty())
        return;

    // 先按到达时间排序，以便我们知道刚开始最先来的是谁
    sort(processes.begin(), processes.end(), compareArrivalTime);

    int current_time = processes[0].arrival_time; // 时间拨到第一个进程到达的时刻
    int completed_count = 0;                      // 记录完成的进程数量
    int n = processes.size();

    std::queue<int> ready_queue;          // 就绪队列，里面存的是进程在数组中的索引(排队号)
    std::vector<bool> in_queue(n, false); // 记录每个进程是不是已经在排队了

    // 第一个进程到达，排在队首
    ready_queue.push(0);
    in_queue[0] = true;

    while (completed_count < n)
    {
        // 如果大家都没来（队列空了），但是还有没做完的，那就让时间往前走
        if (ready_queue.empty())
        {
            current_time++;
            for (int i = 0; i < n; i++)
            {
                if (!in_queue[i] && processes[i].arrival_time <= current_time)
                {
                    ready_queue.push(i);
                    in_queue[i] = true;
                }
            }
            continue;
        }

        // 叫号：从队首拿出一个进程
        int idx = ready_queue.front();
        ready_queue.pop();

        // 它在这个回合能执行多久？最多只能执行一个时间片(time_quantum)，或者它自己剩下的时间
        int run_time = min(time_quantum, processes[idx].remaining_time);

        processes[idx].remaining_time -= run_time; // 扣除执行掉的时间
        current_time += run_time;                  // 全局时间往前走

        // 在执行期间，可能有新的人（其他进程）到达了，赶紧让他们去队伍后面排队
        for (int i = 0; i < n; i++)
        {
            if (i != idx && !in_queue[i] && processes[i].arrival_time <= current_time)
            {
                ready_queue.push(i);
                in_queue[i] = true;
            }
        }

        // 看看刚才那个被“叫号”的进程做完了吗？
        if (processes[idx].remaining_time <= 0)
        {
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time = processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            processes[idx].is_completed = true;
            completed_count++; // 做完的人数+1
        }
        else
        {
            // 还没做完！按照规则，被赶去队伍最末尾重新排队
            ready_queue.push(idx);
        }
    }
}

void Scheduler::priority_scheduling(std::vector<Process> &processes)
{
    if (processes.empty())
        return;

    int current_time = 0;
    int completed_count = 0;
    int n = processes.size();

    // 只要还有人没做完，就一直选
    while (completed_count < n)
    {
        int idx = -1;
        int highest_priority = 999999; // 数字越小，代表VIP等级越高（也就是优先级更高）

        for (int i = 0; i < n; i++)
        {
            // 在所有已经到达、且没做完的进程里挑
            if (processes[i].arrival_time <= current_time && !processes[i].is_completed)
            {
                if (processes[i].priority < highest_priority)
                {
                    highest_priority = processes[i].priority;
                    idx = i;
                }
                // 如果优先级一模一样，那谁先来的就让谁先执行
                else if (processes[i].priority == highest_priority)
                {
                    if (processes[i].arrival_time < processes[idx].arrival_time)
                    {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) // 挑到了人
        {
            current_time += processes[idx].burst_time; // 让他一口气做完 (非抢占式)
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time = processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            processes[idx].is_completed = true;
            completed_count++;
        }
        else
        {
            // 如果当下这一秒，没有任何人到达，就让时间推移1秒
            current_time++;
        }
    }
}

void Scheduler::print_results(const vector<Process> &processes, const string &algorithm_name)
{
    cout << "\n--- " << algorithm_name << " 调度结果 ---" << endl;
    cout << "PID\t到达\t服务\t完成\t周转\t带权周转" << endl;

    double total_turnaround = 0;
    double total_weighted_turnaround = 0;

    for (const auto &p : processes)
    {
        double weighted_turnaround = (double)p.turnaround_time / p.burst_time;
        total_turnaround += p.turnaround_time;
        total_weighted_turnaround += weighted_turnaround;

        cout << p.id << "\t"
             << p.arrival_time << "\t"
             << p.burst_time << "\t"
             << p.completion_time << "\t"
             << p.turnaround_time << "\t"
             << fixed << setprecision(2) << weighted_turnaround << endl;
    }

    cout << "平均周转时间: " << total_turnaround / processes.size() << endl;
    cout << "平均带权周转时间: " << total_weighted_turnaround / processes.size() << endl;
}
