#include "mmu.h"

MMU::MMU(PageTable& pt, FrameTable& ft, PhysicalMemory& mem, SwapSpace& swap)
    : page_table(pt), frame_table(ft), memory(mem), swap(swap){
}

uint MMU::translate(uint va, bool write) {
	// std::cerr << "translating " << va << (write ? " for write\n" : " for read\n") << std::endl;
	PTE* pte = page_table.lookup(va);
	if (!pte || !pte->valid) {
		// std::cerr << "page fault at va " << va << std::endl;
		missCnt++;
		handle_page_fault(va);
		pte = page_table.lookup(va);
	}
	else {
		hitCnt++;
		// std::cerr << "page hit at va " << va << std::endl;
	}

	pte->referenced = true; // 标记为被引用过，该更新其实已经废弃，被 CLOCK 下的独立结构接管
	if (write == WRITE) {
		pte->dirty = true;
		// 只要写过就脏了，需要回写，否则可以直接丢
	}

	uint frame = pte->frame;
#ifdef USE_CLOCK
	frame_table.select_victim_clock_upgrade(frame, write);
#endif // USE_CLOCK
	uint offset = va & ((1 << 12) - 1); // 取 va 低 12 位作为偏移
	uint pa = frame * PAGE_SIZE + offset;
	return pa;
}

bool MMU::read(uint va, int len, uchar* buffer) {
	++readCnt;
	bool flag = true;
	for (int i = 0; i < len;) {
		uint pa = translate(va, READ);
		uint frame = pa >> 12;
		for (; i < len && (pa >> 12) == frame; ++i, ++pa, ++va) { // 如果 frame 不变，则只需修改偏移，无需重新查表
#ifdef USE_OPT
			frame_table.OPT_step();
#endif // USE_OPT
			flag &= memory.read_uchar(frame, pa & ((1 << 12) - 1), buffer[i]);
		}
	}
	return flag;
}

bool MMU::write(uint va, int len, const uchar* buffer) {
	++writeCnt;
	bool flag = true;
	for (int i = 0; i < len;) {
		uint pa = translate(va, WRITE);
		uint frame = pa >> 12;
		for (; i < len && (pa >> 12) == frame; ++i, ++pa, ++va) { // 如果 frame 不变，则只需修改偏移，无需重新查表
#ifdef USE_OPT
			frame_table.OPT_step();
#endif // USE_OPT
			flag &= memory.write_uchar(frame, pa & ((1 << 12) - 1), buffer[i]);
		}
	}
	return flag;
}

void MMU::handle_page_fault(uint va) {
	PTE* pte = page_table.create_pte(va);
	uint vpn = (va >> 12);
	int frame = -1;
	uchar buffer[PAGE_SIZE];
	if (frame_table.has_free_frame()) {
		frame = frame_table.alloc_frame(vpn, pte);
	}
	else {
		// 内存满了，需要找一个受害者
		frame = frame_table.select_victim();
		FrameDesc& victim_desc = frame_table[frame];
		PTE* victim_pte = victim_desc.pte;
		if (victim_pte->dirty) {
			memory.read_page(frame, buffer);
			swap.write_page(victim_desc.vpn, buffer);
			swapOutCnt++;
		}
		else
			swapSkippedCnt++;
		victim_pte->valid = false;
		frame_table.free_frame(frame);
		frame = frame_table.alloc_frame(vpn, pte);
	}
	swap.read_page(vpn, buffer);
	memory.write_page(frame, buffer);
	swapInCnt++;

	pte->frame = frame;
	pte->valid = true;
	pte->dirty = false;
	pte->referenced = false;
	// pte->vpn 在 create_pte 时已创建，而 handle 拿到的是同一个 pte
}