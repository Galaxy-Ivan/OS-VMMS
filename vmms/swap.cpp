#include "swap.h"

SwapSpace::SwapSpace() {}

SwapSpace::~SwapSpace() {
    close();
}

void SwapSpace::close() {
    if (fp) {
        fclose(fp);
        fp = nullptr;
    }
}

void SwapSpace::resetSwap()
{
    system("del disk.bin");
    freopen("disk.bin", "wb", stdout);
    // Íù disk.bin ÖÐÐ´Èë 32 MB µÄ 0
    for (int i = 0; i < 32 * 1024 * 1024; ++i) {
        putchar(0);
    }
    fclose(stdout);
}

bool SwapSpace::open(const char* path) {
    if (fp) {
        close();
    }
    fp = fopen(path, "rb+");
    return fp != nullptr;
}

bool SwapSpace::valid_vpn(uint vpn) const {
    return vpn < SWAP_PAGE_CNT;
}

size_t SwapSpace::swap_offset(uint vpn) const {
    return vpn * PAGE_SIZE;
}

bool SwapSpace::read_page(uint vpn, uchar* buffer) {
    if (!fp || !valid_vpn(vpn)) {
        return false;
    }
    size_t addr = swap_offset(vpn);
    fseek(fp, addr, SEEK_SET);
    for (size_t i = 0; i < PAGE_SIZE; ++i) {
        buffer[i] = fgetc(fp);
    }
    return true;
}

bool SwapSpace::write_page(uint vpn, const uchar* buffer) {
    if (!fp || !valid_vpn(vpn)) {
        return false;
    }
    size_t addr = swap_offset(vpn);
    fseek(fp, addr, SEEK_SET);
    for (size_t i = 0; i < PAGE_SIZE; ++i) {
        fputc(buffer[i], fp);
    }
    return true;
}