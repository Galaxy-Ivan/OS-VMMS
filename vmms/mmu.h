#ifndef MMU_H
#define MMU_H

#include <cstdio>
#include "iostream"
#include "pagetable.h"
#include "frame.h"
#include "memory.h"
#include "swap.h"
#include "defs.h"

class MMU {
public:
    MMU(PageTable& pt, FrameTable& ft, PhysicalMemory& mem, SwapSpace& swap);

    // access_type: true = write, false = read
	// 将虚拟地址 va 转换为物理地址
    uint translate(uint va, bool write);
    // 按字节的虚拟地址读写接口（用于测试）
    bool read(uint va, int len, uchar* buffer);
    bool write(uint va, int len, const uchar* buffer);
    ll readCnt = 0, writeCnt = 0, hitCnt = 0, missCnt = 0;
	ll swapInCnt = 0, swapOutCnt = 0, swapSkippedCnt = 0;
private:
    PageTable& page_table;
    FrameTable& frame_table;
    PhysicalMemory& memory;
    SwapSpace& swap;

    void handle_page_fault(uint va);
};

#endif
