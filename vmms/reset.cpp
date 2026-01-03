#include <iostream>
#include "reset.h"

using std::cin;
using std::cout;
using std::endl;

/*
 * reset.cpp
 * -------------
 * 初始化虚拟内存 memory.bin 和虚拟硬盘 disk.bin 文件
 *
 * memory.bin : 4MB, 表示物理内存 (1024 frames)
 * disk.bin   : 32MB, 表示交换空间
 *
 * 初始化所有字节为 0
 */

void reset() {
    system("del memory.bin");
    system("del disk.bin");
    freopen("memory.bin", "wb", stdout);
    // 往 memory.bin 中写入 4 MB 的 0
    for (int i = 0; i < 4 * 1024 * 1024; ++i) {
        putchar(0);
    }
    fclose(stdout);

    freopen("disk.bin", "wb", stdout);
    // 往 disk.bin 中写入 32 MB 的 0
    for (int i = 0; i < 32 * 1024 * 1024; ++i) {
        putchar(0);
    }
    fclose(stdout);
}