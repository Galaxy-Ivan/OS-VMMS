#ifndef FRAME_H
#define FRAME_H

#include "defs.h"
#include "pagetable.h"
#include "List.h"
#include "Vector.h"

struct FrameDesc {
    bool occupied;
    uint vpn;
	PTE* pte;
	// 默认构造函数，可以用来给数组元素初始化
    FrameDesc() : occupied(false), vpn(0), pte(nullptr) {}
};

class FrameTable {
public:
    FrameTable();
    ~FrameTable();
    // 查找空闲 frame
    bool has_free_frame() const;
    int  alloc_frame(uint vpn, PTE* pte);

    // 释放 frame（用于淘汰）
    void free_frame(uint frame_id);

    int select_victim_clock(); // 实现 Clock 页面置换算法
	int select_victim_fifo();  // 实现 FIFO 页面置换算法
	int select_victim_opt();   // 实现 OPT 
    void select_victim_clock_upgrade(size_t frame_id, bool write);
	// select_victim 的接口，以切换多个算法
    int select_victim();

	// 为 FrameTable 提供下标访问的功能
    FrameDesc& operator[](size_t frame_id);

#ifdef USE_OPT
    void OPT_step();
#endif // USE_OPT

private:
    FrameDesc *frames;
    size_t clock_hand;
    List allocable_list;

#ifdef USE_FIFO
    int* fifo_queue = nullptr;
    int fifo_front = 0;
#endif // USE_FIFO

#ifdef USE_CLOCK
    List *list[4];
#endif // USE_CLOCK

#ifdef USE_OPT
    Vector<size_t>* opt_stack;
    ll opt_time;
    void OPT_init();
	void OPT_destroy();
#endif // USE_OPT
};

#endif
