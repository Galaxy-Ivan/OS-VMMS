#ifndef PAGETABLE_H
#define PAGETABLE_H

#include <cstdint>
#include "defs.h"

struct PTE {
    bool valid;
    bool dirty;
    bool referenced;
    uint frame;
    uint vpn;

    PTE() {
        valid = false;
        dirty = false;
        referenced = false;
        frame = 0;
        vpn = 0;
    }
};

struct PDE {
    bool valid;
    PTE* page_table;

    PDE() : valid(false), page_table(nullptr) {}
};

class PageTable {
public:
    PageTable() {}; // PDE 已经自动构造
    ~PageTable();

    // 查找 PTE（不处理缺页）
    PTE* lookup(uint va);

    // 创建页表项（缺页时使用它）
    PTE* create_pte(uint va);

private:
    PDE page_directory[PDE_COUNT];

    uint pde_index(uint va) const;
    uint pte_index(uint va) const;
    uint vpn(uint va) const;
};

#endif
