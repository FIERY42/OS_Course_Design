#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>

// 进程控制块 (PCB)
struct Process
{
    int id;              // 进程 ID
    int arrival_time;    // 到达时间
    int burst_time;      // 运行时间/服务时间
    int remaining_time;  // 剩余时间
    int completion_time; // 完成时间
    int turnaround_time; // 周转时间
    double waiting_time; // 等待时间
    bool is_completed;   // 是否完成
    int priority;        // 优先级 (数字越小，优先级越高)
};

class Scheduler
{
public:
    void fcfs(std::vector<Process> &processes);
    void sjf(std::vector<Process> &processes);
    void rr(std::vector<Process> &processes, int time_quantum);
    void priority_scheduling(std::vector<Process> &processes);
    void print_results(const std::vector<Process> &processes, const std::string &algorithm_name);
};

#endif
