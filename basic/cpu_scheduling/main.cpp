#include "scheduler.h"
#include <iostream>

using namespace std;

int main()
{
    cout << "操作系统课程设计：处理机调度模拟" << endl;

    vector<Process> processes;
    int n;
    cout << "请输入进程数量 (输入 0 代表使用内置默认的测试数据): ";
    cin >> n;

    if (n == 0)
    {
        // 使用内置测试数据
        processes = {
            {1, 0, 4, 4, 0, 0, 0, false, 2},
            {2, 1, 3, 3, 0, 0, 0, false, 1},
            {3, 2, 5, 5, 0, 0, 0, false, 3},
            {4, 3, 2, 2, 0, 0, 0, false, 4}};
    }
    else
    {
        // 动态输入进程参数
        for (int i = 0; i < n; i++)
        {
            Process p;
            p.id = i + 1;
            cout << "请输入进程 P" << p.id << " 的 [到达时间] [服务时间] [优先级(数字越小越高)]: ";
            cin >> p.arrival_time >> p.burst_time >> p.priority;
            p.remaining_time = p.burst_time; // 剩余时间初始等于服务时间
            p.completion_time = 0;
            p.turnaround_time = 0;
            p.waiting_time = 0;
            p.is_completed = false;
            processes.push_back(p);
        }
    }

    // 将原始进程列表复制几份，分别给不同的算法使用
    vector<Process> processes_fcfs = processes;
    vector<Process> processes_sjf = processes;
    vector<Process> processes_rr = processes;
    vector<Process> processes_ps = processes;

    Scheduler scheduler;

    // 运行 FCFS
    scheduler.fcfs(processes_fcfs);
    scheduler.print_results(processes_fcfs, "先来先服务 (FCFS)");

    // 运行 SJF
    scheduler.sjf(processes_sjf);
    scheduler.print_results(processes_sjf, "短作业优先 (SJF)");

    // 运行 时间片轮转 (RR)
    int time_quantum = 2;
    if (n != 0)
    {
        cout << "\n请输入时间片轮转(RR)的时间片大小: ";
        cin >> time_quantum;
    }
    scheduler.rr(processes_rr, time_quantum);
    scheduler.print_results(processes_rr, "时间片轮转 (RR, 时间片=" + to_string(time_quantum) + ")");

    // 运行 优先级调度
    scheduler.priority_scheduling(processes_ps);
    scheduler.print_results(processes_ps, "优先级调度 (数字越小优先级越高)");

    return 0;
}
