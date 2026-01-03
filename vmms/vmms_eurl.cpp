#include <iostream>
#include <fstream>
#include <string>
#include "mmu.h"
#include "tool.h"

using std::cin;
using std::cout;
using std::cerr;
using std::endl;

int hexToDec[128];
uchar buffer[128];

PageTable pt;
FrameTable ft;
PhysicalMemory mem;
SwapSpace Swap;

uint32_t HASH = 0;

void hash_int(uint32_t x) {
    // FNV-1a 变种（允许初始为 0）
    HASH ^= x;
    HASH *= 16777619u;
}

int main() {
    mem.resetMemory();
    Swap.resetSwap();
    mem.open();
    Swap.open();
    MMU mmu(pt, ft, mem, Swap);

#ifdef USE_OPT
    OPT_init(fin);
	fin.seekg(0, std::ios::begin);
#endif // USE_OPT
    /*
    vis[0 ~ 2.5e7] => 0x00 ~ 0x017d7839;
    prime[0..1.6e6] => 0x017d7840 ~ 0x01df2039;
    int i => 0x01df2040; r1
    int dex => 0x01df2044; r2
    int j => 0x01df2048; r3
    ll p => 0x01df204c; r4
    ll p => 0x01df2054; r5
    */
    const int N = 2.5e7;
    size_t r1, r2, r3, r4, r5;
    // vis[0] = vis[1] = true;
    buffer[0] = '\1';
    mmu.write(0x0, 1, buffer);
    mmu.write(0x1, 1, buffer);
    // int i = 2;
    r1 = 2;
    intToChar(r1);
    mmu.write(0x01df2040, 4, buffer);
    // int dex = 0;
    r2 = 0;
    intToChar(r2);
    mmu.write(0x01df2044, 4, buffer);
    while (true) {
        // if (i >= N) break;
        mmu.read(0x01df2040, 4, buffer);
        r1 = charToInt();
        if (r1 >= N)
            break;
        // if (!vis[i])
        cleanBuffer(4);
        mmu.read(0x00 + r1, 1, buffer);
        if (!charToInt()) {
            // prime[dex++] = i;
            // r2 = dex;
            mmu.read(0x01df2044, 4, buffer);
            r2 = charToInt();
            // prime[r2] = i;
            intToChar(r1);
            mmu.write(0x017d7840 + r2 * 4, 4, buffer);
            // dex++
            ++r2;
            mmu.read(0x01df2044, 4, buffer);
            intToChar(charToInt() + 1);
            mmu.write(0x01df2044, 4, buffer);
        }
        // int j = 0;
        cleanBuffer(4);
        mmu.write(0x01df2048, 4, buffer);
        r3 = charToInt();
        while (true) {
            // if (j >= N) break;
            mmu.read(0x01df2048, 4, buffer);
            r3 = charToInt();
            if (r3 >= r2)
                break;
            // p = prime[j]
            cleanBuffer(8);
            mmu.read(0x017d7840 + r3 * 4, 4, buffer);
            mmu.write(0x01df204c, 8, buffer);
            r4 = charToLL();
            // long long v = 1LL * i * p;
            r5 = r4 * r1;
            // if (v >= N) break;
            if (r5 >= N) break;
            // vis[v] = true;
            buffer[0] = '\1';
            mmu.write(0x00 + r5, 1, buffer);
            // if (i % p == 0) break;
            if (r1 % r4 == 0) break;
            // ++j
            mmu.read(0x01df2048, 4, buffer);
            intToChar(charToInt() + 1);
            mmu.write(0x01df2048, 4, buffer);
        }
        // ++i;
        mmu.read(0x01df2040, 4, buffer);
        intToChar(charToInt() + 1);
        mmu.write(0x01df2040, 4, buffer);
    }
    // cerr << dex << endl;
    mmu.read(0x01df2044, 4, buffer);
    r2 = charToInt();
    cerr << r2 << endl;
    for (int i = 0; i < r2; ++i) {
        mmu.read(0x017d7840 + i * 4, 4, buffer);
        hash_int(charToInt());
    }
    cerr << HASH << endl;
    cerr << "Running victim algorithm: ";
#ifdef USE_CLOCK
    cerr << "clock\n";
#endif // USE_CLOCK
#ifdef USE_FIFO
    cerr << "FIFO\n";
#endif // USE_FIFO
#ifdef USE_OPT
    cerr << "optimize\n";
#endif // USE_OPT

	cerr << "Read Count: " << mmu.writeCnt << "\n"
         << "Write Count: " << mmu.readCnt << "\n"
         << "Hit Count: " << mmu.hitCnt << "\n"
         << "Miss Count: " << mmu.missCnt << "\n"
         << "Hit Rate : " << (double)mmu.hitCnt / (mmu.hitCnt + mmu.missCnt) * 100 << "%\n"
		 << "SwapIn Count: " << mmu.swapInCnt << "\n"
         << "SwapOut Count: " << mmu.swapOutCnt << "\n"
         << "SwapSkipped Count: " << mmu.swapSkippedCnt << "\n"
		 << "SwapOut Rate : " << ((mmu.swapOutCnt + mmu.swapSkippedCnt) == 0 ? 0.0 : (double)mmu.swapOutCnt / (mmu.swapOutCnt + mmu.swapSkippedCnt) * 100) << "%" << endl;
    return 0;
}
