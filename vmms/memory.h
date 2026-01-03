#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <cstdio>

#include "defs.h"

class PhysicalMemory {
   public:
    PhysicalMemory();
    ~PhysicalMemory();

    void resetMemory();
    bool open(const char* path = "memory.bin");
    void close();

    // 读 / 写单字节（物理地址）
    bool read_uchar(uint frame, uint offset, uchar& value);
    bool write_uchar(uint frame, uint offset, uchar value);

    // 读 / 写整页
    bool read_page(uint frame, uchar* buffer);
    bool write_page(uint frame, const uchar* buffer);

   private:
    FILE* fp;

    bool valid_address(uint frame, uint offset) const;
    size_t physical_address(uint frame, uint offset) const;
};

#endif
