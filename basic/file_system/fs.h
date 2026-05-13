#ifndef FS_H
#define FS_H

#include <iostream>
#include <vector>
#include <string>

// 模拟磁盘块大小 和 总块数
const int BLOCK_SIZE = 64; // 每个块 64 字节
const int TOTAL_BLOCKS = 256;
const int FAT_FREE = -1;
const int FAT_EOF = -2;

// FCB：文件控制块 (File Control Block)
struct FCB
{
    std::string filename; // 文件名
    int size;             // 文件实际大小（字节）
    int first_block;      // 文件内容的起始物理块号，-1代表空文件
};

class FileSystem
{
private:
    int FAT[TOTAL_BLOCKS];                 // FAT：文件分配表，用于空间分配和链接
    char memory[TOTAL_BLOCKS][BLOCK_SIZE]; // 真实的模拟磁盘空间
    std::vector<FCB> directory;            // 目录表：存放系统里所有的文件FCB

public:
    FileSystem();
    void format();
    void create_file(const std::string &filename);
    void delete_file(const std::string &filename);
    void write_file(const std::string &filename, const std::string &content);
    void read_file(const std::string &filename);
    void list_files();
    void show_disk_status();
};

#endif
