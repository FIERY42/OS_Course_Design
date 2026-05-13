#include <iostream>
#include <string>
#include "fs.h"

using namespace std;

void show_menu()
{
    cout << "\n============================================" << endl;
    cout << "   操作系统课程设计：文件系统管理模拟" << endl;
    cout << "============================================" << endl;
    cout << "1. 创建新文件 (Create)" << endl;
    cout << "2. 列出目录下所有文件 (LS)" << endl;
    cout << "3. 写入文件 (Write)" << endl;
    cout << "4. 读取文件内容 (Read)" << endl;
    cout << "5. 删除文件 (Delete)" << endl;
    cout << "6. 查看磁盘状态 (Disk Space)" << endl;
    cout << "7. 格式化磁盘 (Format)" << endl;
    cout << "0. 退出程序" << endl;
    cout << "============================================" << endl;
    cout << "请输入您的选择 (0-7): ";
}

int main()
{
    FileSystem fs;
    int choice;
    string filename, content;

    while (true)
    {
        show_menu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            cout << "请输入新文件名: ";
            cin >> filename;
            fs.create_file(filename);
            break;
        case 2:
            fs.list_files();
            break;
        case 3:
            cout << "请输入要写入的文件名: ";
            cin >> filename;
            cout << "请输入要写入的内容(连续字符串,不能有空格): ";
            cin >> content;
            fs.write_file(filename, content);
            break;
        case 4:
            cout << "请输入要读取的文件名: ";
            cin >> filename;
            fs.read_file(filename);
            break;
        case 5:
            cout << "请输入要删除的文件名: ";
            cin >> filename;
            fs.delete_file(filename);
            break;
        case 6:
            fs.show_disk_status();
            break;
        case 7:
            fs.format();
            break;
        case 0:
            cout << "成功退出文件系统模拟程序。再见！" << endl;
            return 0;
        default:
            cout << "无效的选择，请重新输入！" << endl;
            break;
        }
    }
    return 0;
}
