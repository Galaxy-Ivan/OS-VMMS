#include "pagetable.h"

PageTable::~PageTable() {
	for (int i = 0; i < PDE_COUNT; ++i) {
		if (page_directory[i].valid && page_directory[i].page_table) {
			delete page_directory[i].page_table;
			page_directory[i].page_table = nullptr;
			page_directory[i].valid = false;
			// 后面这两句是不必要的，反正都析构了，爱咋咋地
		}
	}
}


// 31          22 21         12 11           0
// +-------------+-------------+-------------+
// |   PDE idx   |   PTE idx   |   Offset    |
// +-------------+-------------+-------------+
//     10 bits       10 bits       12 bits

uint PageTable::pde_index(uint va) const {
	return (va >> 22) & ((1 << 10) - 1);
}

uint PageTable::pte_index(uint va) const {
	return (va >> 12) & ((1 << 10) - 1);
}

uint PageTable::vpn(uint va) const {
	return va >> 12;
}

PTE* PageTable::lookup(uint va) {
	if (!page_directory[pde_index(va)].valid)
		return nullptr;
	PTE* pte = page_directory[pde_index(va)].page_table;
	if (!pte[pte_index(va)].valid)
		return nullptr;
	return pte + pte_index(va);
}

PTE* PageTable::create_pte(uint va) {
	if (!page_directory[pde_index(va)].valid) {
		page_directory[pde_index(va)].page_table = new PTE[PTE_COUNT];
		page_directory[pde_index(va)].valid = true;
	}
	PTE* pte = page_directory[pde_index(va)].page_table;
	if (!pte[pte_index(va)].valid) {
		pte[pte_index(va)].valid = true;
		pte[pte_index(va)].vpn = vpn(va);
	}
	else {
		DBG::exit("an already valid PTE created");
	}
	return pte + pte_index(va);
}