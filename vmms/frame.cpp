#include <queue>
#include "frame.h"
#include "tool.h"

FrameTable::FrameTable() : allocable_list(FRAME_COUNT) {
	frames = new FrameDesc[FRAME_COUNT];
	clock_hand = 0;
    for (int i = 0; i < FRAME_COUNT; ++i)
        allocable_list.push_back(i);
#ifdef USE_FIFO
	fifo_queue = new int[FRAME_COUNT];
#endif // USE_FIFO
#ifdef USE_CLOCK
    for (int i = 0; i < 4; ++i)
        list[i] = new List(FRAME_COUNT);
#endif // USE_CLOCK
#ifdef USE_OPT
    OPT_init();
    rewind(stdin);
#endif // USE_OPT
}

FrameTable::~FrameTable() {
	delete[] frames;
    frames = nullptr;
#ifdef USE_FIFO
	delete[] fifo_queue;
    fifo_queue = nullptr;
#endif // USE_FIFO
#ifdef USE_CLOCK
    for (int i = 0; i < 4; ++i)
        delete list[i];
#endif // USE_CLOCK
#ifdef USE_OPT
	OPT_destroy();
#endif // USE_OPT
}

bool FrameTable::has_free_frame() const {
    /*
	// TODO: 此处暂时使用遍历来检查是否有没被使用的 frame，将来可以改成一个计数器
	for (int i = 0; i < FRAME_COUNT; ++i) {
		if (!frames[i].occupied)
			return true;
	}
    */
	return !allocable_list.empty();
}

int FrameTable::alloc_frame(uint vpn, PTE* pte) {
    if (allocable_list.empty())
        return -1;
    int alloc = allocable_list.front();
    allocable_list.pop_front(); // 消费
    frames[alloc].occupied = true;
    frames[alloc].pte = pte;
    frames[alloc].vpn = vpn;

#ifdef USE_CLOCK
    list[0]->push_back(alloc); // no reference, no write
#endif // USE_CLOCK
#ifdef USE_FIFO
    fifo_queue[fifo_front] = alloc;
    fifo_front = (fifo_front + 1) % FRAME_COUNT;
#endif // USE_FIFO
    return alloc;
}

void FrameTable::free_frame(uint frame_id) {
	if (frame_id >= FRAME_COUNT)
		return;
	frames[frame_id] = FrameDesc();
    allocable_list.push_back(frame_id); // 生产
}

int FrameTable::select_victim() {
#ifdef USE_CLOCK
    return select_victim_clock();
#endif
#ifdef USE_FIFO
    return select_victim_fifo();
#endif
#ifdef USE_OPT
    return select_victim_opt();
#endif
}

FrameDesc& FrameTable::operator [](size_t frame_id) {
    return frames[frame_id];
}


#ifdef USE_CLOCK

// 初代 CLOCK
/*
int FrameTable::select_victim_clock() {
    size_t scanned = 0;
    size_t total = FRAME_COUNT;

    // 第一轮：找 R0 D0
    while (scanned < total) {
        FrameDesc& f = frames[clock_hand];
        if (f.occupied) {
            PTE* pte = static_cast<PTE*>(f.pte);
            if (!pte->referenced && !pte->dirty) {
                int victim = static_cast<int>(clock_hand);
                clock_hand = (clock_hand + 1) % total;
                return victim;
            }
            // 二次机会
            pte->referenced = false;
        }
        clock_hand = (clock_hand + 1) % total;
        scanned++;
    }

    scanned = 0;

    // 第二轮：找 R0 D1
    while (scanned < total) {
        FrameDesc& f = frames[clock_hand];
        if (f.occupied) {
            PTE* pte = static_cast<PTE*>(f.pte);
            if (!pte->referenced && pte->dirty) {
                int victim = static_cast<int>(clock_hand);
                clock_hand = (clock_hand + 1) % total;
                return victim;
            }
            pte->referenced = false;
        }
        clock_hand = (clock_hand + 1) % total;
        scanned++;
    }

    // 不会到这里
    return -1;
}
*/

// 引用位 CLOCK
/*
int FrameTable::select_victim_clock() {
    int start = clock_hand;

    // 第一步：寻找 (0, 0)
    for (int i = 0; i < FRAME_COUNT; ++i) {
        int idx = (start + i) % FRAME_COUNT;
        PTE* pte = frames[idx].pte;
        if (!pte->referenced && !pte->dirty) {
            clock_hand = (idx + 1) % FRAME_COUNT;
            return idx;
        }
    }

    // 第二步：寻找 (0, 1)，同时将经过的 pte->referenced 置为 0
    for (int i = 0; i < FRAME_COUNT; ++i) {
        int idx = (start + i) % FRAME_COUNT;
        PTE* pte = frames[idx].pte;
        if (!pte->referenced && pte->dirty) {
            clock_hand = (idx + 1) % FRAME_COUNT;
            return idx;
        }
        pte->referenced = false;
    }

    // 第三步：重复第一步 (此时之前的 (1, 0) 变成了 (0, 0))
    for (int i = 0; i < FRAME_COUNT; ++i) {
        int idx = (start + i) % FRAME_COUNT;
        PTE* pte = frames[idx].pte;
        if (!pte->referenced && !pte->dirty) {
            clock_hand = (idx + 1) % FRAME_COUNT;
            return idx;
        }
    }

    // 第四步：重复第二步 (此时之前的 (1, 1) 变成了 (0, 1))
    for (int i = 0; i < FRAME_COUNT; ++i) {
        int idx = (start + i) % FRAME_COUNT;
        PTE* pte = frames[idx].pte;
        if (!pte->referenced && pte->dirty) {
            clock_hand = (idx + 1) % FRAME_COUNT;
            return idx;
        }
    }

    return clock_hand; // 大保底
}
*/

// 分类双向循环链表 CLOCK
void FrameTable::select_victim_clock_upgrade(size_t frame_id, bool write) {
    for (int from = 0; from < 4; ++from) {
        // 有可能转移去同一个链表，刚好被踢去最后面，也就是更新访问时间
        if (list[from]->isContain(frame_id)) {
            list[from]->erase(frame_id);
            // 0 1 2 3 按二进制位，高位表示 R, 低位表示 D
            int to = ((write == WRITE) ? 3 : (from | 2));
            list[to]->push_back(frame_id);
            return;
        }
    }
}

int FrameTable::select_victim_clock() {
    // List 0 (0,0)：未访问、干净。—— 最高优先级淘汰
    // List 1 (0,1)：未访问、脏页。
    // List 2 (1,0)：已访问、干净。
    // List 3 (1,1)：已访问、脏页。
    while (true) {
        if (!list[0]->empty()) {
            int kill = list[0]->front();
            list[0]->pop_front();
            return kill;
        }
        if (!list[1]->empty()) {
            int kill = list[1]->front();
            list[1]->pop_front();
            return kill;
        }
        std::swap(list[0], list[2]); // O(1) 的 reference 位降级
        std::swap(list[1], list[3]);
        // never run here twice
    }
}

#endif // USE_CLOCK

#ifdef USE_FIFO
int FrameTable::select_victim_fifo() {
    return fifo_front;
}
#endif // USE_FIFO

#ifdef USE_OPT

int FrameTable::select_victim_opt() {
    // 选择最远的那个块换出
    uint farestId = -1;
    size_t farest = 0;
    // 经测试，O(PDE_COUNT) 的遍历，速度快于维护红黑树
    for (int i = 0; i < PDE_COUNT; ++i) {
        if (frames[i].occupied) { // 其实不用判，它一定会有，不然不至于找受害者
            int vpn = frames[i].vpn;
            while (opt_stack[vpn].back() < opt_time)
                opt_stack[vpn].pop_back();
            if (opt_stack[vpn].back() > farest) {
                farest = opt_stack[vpn].back();
                farestId = i;
            }
        }
    }
    return farestId;
}

void FrameTable::OPT_init() {
    opt_time = 0;
    opt_stack = new Vector<size_t>[SWAP_PAGE_CNT];
    char op;
    uint address = 0;
    int len = 0;
    ll lst = -1;
    clock_t startTime = clock();
    ll total = 970'741'867, lastCall = (1 << 25), cnt = 0; // eurl
    freopen(filePath, "r", stdin);
#ifdef RNDINPUT
    extern RandomGenerator rnd;
    rnd.setSeed(randSeed);
#endif // RNDINPUT
	while (readIn(op, address, len)) {
        if (++cnt >= lastCall) { // 没什么用的神秘代码和神秘常数，只是进度条
            lastCall += (1LL << 25);
            int sec = (clock() - startTime) / CLOCKS_PER_SEC;
            std::cerr << "OPT init:" << 100.0 * cnt / total << "% Time Pass: " << sec / 60 << "min " << sec % 60 << "sec" << std::endl;
        }
        for (uint add = address; add < address + len; ++add) {
            uint vpn = add >> 12;
            if (opt_stack[vpn].empty() || opt_stack[vpn].back() != lst) {
                lst = opt_time;
                opt_stack[vpn].push_back(opt_time);
            }
            ++opt_time;
        }
    }
    opt_time = 0;
    for (int i = 0; i < SWAP_PAGE_CNT; ++i) {
        opt_stack[i].push_back(1e18);
        reverse(opt_stack[i].begin(), opt_stack[i].end());
    }
}

void FrameTable::OPT_destroy() {
    delete[] opt_stack;
}

void FrameTable::OPT_step() {
    ++opt_time;
}

#endif // USE_OPT