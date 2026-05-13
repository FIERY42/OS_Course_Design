#include "fs.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

FileSystem::FileSystem()
{
    format();
}

void FileSystem::format()
{
    // 所有的 FAT 表项全部置为 FREE
    for (int i = 0; i < TOTAL_BLOCKS; ++i)
    {
        FAT[i] = FAT_FREE;
    }
    // 清空目录
    directory.clear();
    cout << "文件系统格式化完成！" << endl;
}

void FileSystem::create_file(const string &filename)
{
    // 检查重名
    for (const auto &fcb : directory)
    {
        if (fcb.filename == filename)
        {
            cout << "错误：文件 '" << filename << "' 已存在。" << endl;
            return;
        }
    }
    // 创建一个干净的 FCB
    FCB new_file;
    new_file.filename = filename;
    new_file.size = 0;
    new_file.first_block = -1; // 刚创建时没有任何数据块
    directory.push_back(new_file);
    cout << "文件 '" << filename << "' 创建成功。" << endl;
}

void FileSystem::list_files()
{
    cout << "================ 目录列表 ================" << endl;
    if (directory.empty())
    {
        cout << "空目录。" << endl;
    }
    else
    {
        cout << left << setw(15) << "文件名" << setw(12) << "大小(字节)" << "起始地址" << endl;
        for (const auto &fcb : directory)
        {
            cout << left << setw(15) << fcb.filename << setw(12) << fcb.size;
            if (fcb.first_block == -1)
                cout << "无" << endl;
            else
                cout << "块 " << fcb.first_block << endl;
        }
    }
    cout << "==========================================" << endl;
}

void FileSystem::delete_file(const string &filename)
{
    for (auto it = directory.begin(); it != directory.end(); ++it)
    {
        if (it->filename == filename)
        {
            // 归还它占用的所有磁盘块（空闲空间管理机制）
            int curr = it->first_block;
            while (curr != -1 && curr != FAT_EOF)
            {
                int next = FAT[curr];
                FAT[curr] = FAT_FREE; // 将占用标记释放
                curr = next;
            }
            directory.erase(it);
            cout << "文件 '" << filename << "' 删除成功，物理空间已回收。" << endl;
            return;
        }
    }
    cout << "错误：找不到文件 '" << filename << "'。" << endl;
}

void FileSystem::write_file(const string &filename, const string &content)
{
    FCB *target = nullptr;
    // 寻找文件
    for (auto &fcb : directory)
    {
        if (fcb.filename == filename)
        {
            target = &fcb;
            break;
        }
    }
    if (!target)
    {
        cout << "错误：找不到文件 '" << filename << "'。" << endl;
        return;
    }

    // 为了简化，目前的 write 操作为覆盖写，所以要先回收原有的块
    int curr = target->first_block;
    while (curr != -1 && curr != FAT_EOF)
    {
        int next = FAT[curr];
        FAT[curr] = FAT_FREE;
        curr = next;
    }
    target->first_block = -1;
    target->size = 0;

    if (content.empty())
    {
        cout << "内容为空，原文件已被清空。" << endl;
        return;
    }

    int bytes_needed = content.length();
    int blocks_needed = (bytes_needed + BLOCK_SIZE - 1) / BLOCK_SIZE;

    // 空闲空间管理：检查剩余的块数量是不是足够
    int free_count = 0;
    for (int i = 0; i < TOTAL_BLOCKS; ++i)
    {
        if (FAT[i] == FAT_FREE)
            free_count++;
    }
    if (free_count < blocks_needed)
    {
        cout << "错误：磁盘空间不足！需要 " << blocks_needed << " 块，剩余 " << free_count << " 块。" << endl;
        return;
    }

    // 分配物理块
    int prev_block = -1;
    int first_allocated = -1;
    int content_ptr = 0;

    for (int i = 0; i < blocks_needed; ++i)
    {
        // 在FAT表中通过遍历找一个Free块
        int free_idx = -1;
        for (int j = 0; j < TOTAL_BLOCKS; ++j)
        {
            if (FAT[j] == FAT_FREE)
            {
                free_idx = j;
                break;
            }
        }

        if (first_allocated == -1)
            first_allocated = free_idx; // 记录文件的起始块号

        if (prev_block != -1)
        {
            FAT[prev_block] = free_idx; // 串起来 (链式结构)
        }

        FAT[free_idx] = FAT_EOF; // 当前块先设为EOF

        // 切分内容塞进固定大小的磁盘块
        int copy_len = min(BLOCK_SIZE, bytes_needed - content_ptr);
        for (int k = 0; k < copy_len; ++k)
        {
            memory[free_idx][k] = content[content_ptr++];
        }

        prev_block = free_idx;
    }

    target->first_block = first_allocated;
    target->size = bytes_needed;
    cout << "已为 '" << filename << "' 写入 " << bytes_needed << " 字节数据，分配了 " << blocks_needed << " 个物理块。" << endl;
}

void FileSystem::read_file(const string &filename)
{
    FCB *target = nullptr;
    for (auto &fcb : directory)
    {
        if (fcb.filename == filename)
        {
            target = &fcb;
            break;
        }
    }
    if (!target)
    {
        cout << "错误：找不到文件 '" << filename << "'。" << endl;
        return;
    }

    if (target->size == 0 || target->first_block == -1)
    {
        cout << "文件为空。" << endl;
        return;
    }

    cout << "\n--- 文件 [" << filename << "] 读取开始 ---" << endl;
    int curr = target->first_block;
    int bytes_left = target->size;
    // 根据FAT表的指引，顺藤摸瓜跳跃读取
    while (curr != -1 && curr != FAT_EOF && bytes_left > 0)
    {
        int read_len = min(BLOCK_SIZE, bytes_left);
        for (int i = 0; i < read_len; ++i)
        {
            cout << memory[curr][i];
        }
        bytes_left -= read_len;
        curr = FAT[curr]; // 从FAT表拿下一个块号
    }
    cout << "\n--- 读取结束 (共 " << target->size << " 字节) ---" << endl;
}

void FileSystem::show_disk_status()
{
    int free_blocks = 0;
    for (int i = 0; i < TOTAL_BLOCKS; ++i)
    {
        if (FAT[i] == FAT_FREE)
            free_blocks++;
    }
    cout << "========== 磁盘使用状态 ==========" << endl;
    cout << "总块数: " << TOTAL_BLOCKS << " 块 (每块 " << BLOCK_SIZE << " 字节)" << endl;
    cout << "已用块: " << TOTAL_BLOCKS - free_blocks << " 块" << endl;
    cout << "空闲块: " << free_blocks << " 块" << endl;
    cout << "总容量: " << TOTAL_BLOCKS * BLOCK_SIZE << " 字节" << endl;
    cout << "剩余量: " << free_blocks * BLOCK_SIZE << " 字节" << endl;
    cout << "==================================" << endl;
}
