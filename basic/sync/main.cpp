#include "sync_problems.h"
#include <iostream>

using namespace std;

int main()
{
    int choice;
    do
    {
        cout << "\n============================================\n";
        cout << "   操作系统课程设计：进程同步与并发控制实验\n";
        cout << "============================================\n";
        cout << "1. 运行: 生产者-消费者问题\n";
        cout << "2. 运行: 读者-写者问题 (读者优先)\n";
        cout << "3. 运行: 哲学家进餐问题 (避免死锁)\n";
        cout << "0. 退出程序\n";
        cout << "请输入您的选择 (0-3): ";

        if (!(cin >> choice))
        {
            break;
        }

        switch (choice)
        {
        case 1:
            run_producer_consumer();
            break;
        case 2:
            run_reader_writer();
            break;
        case 3:
            run_dining_philosophers();
            break;
        case 0:
            cout << "退出同步实验。\n";
            break;
        default:
            cout << "无效的选择，请重新输入！\n";
        }
    } while (choice != 0);

    return 0;
}
