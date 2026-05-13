# 操作系统课程设计
## 仓库结构

- `basic/`: 基础部分
  - `cpu_scheduling/`: 处理机调度模拟 (FCFS, SJF, RR等)
  - `memory/`: 内存管理模拟 (FIFO, LRU等)
  - `sync/`: 进程同步与并发控制 (生产者-消费者等)
  - `file_system/`: 文件系统模拟
- `advanced/`: 自由扩展提升部分
  - （该项目大模型api使用的是智谱清言 GLM-4-Flash，该模型截至2026.5.13完全免费，如果该api key无法使用，请自行在/home/fiery/OS_Course_Design/advanced/ai_shell.py文件中API_KEY处填入可用api）

## 开发环境

- 操作系统：Linux (Ubuntu on WSL2)
- 语言：C/C++ (使用 g++)
- 构建工具：Make
