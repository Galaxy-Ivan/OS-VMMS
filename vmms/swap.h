#ifndef SWAP_H
#define SWAP_H

#include <cstdint>
#include <cstdio>

#include "defs.h"

class SwapSpace {
   public:
    SwapSpace();
    ~SwapSpace();

    void resetSwap();
    bool open(const char* path = "disk.bin");
    void close();

    // 按虚拟页号读 / 写整页
    bool read_page(uint vpn, uchar* buffer);
    bool write_page(uint vpn, const uchar* buffer);

   private:
    FILE* fp;

    bool valid_vpn(uint vpn) const;
    size_t swap_offset(uint vpn) const;
};

#endif
