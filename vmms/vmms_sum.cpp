#include <iostream>
#include <fstream>
#include <string>
#include "mmu.h"
#include "tool.h"

using std::cin;
using std::cout;
using std::cerr;
using std::endl;

uchar buffer[128];
int hexToDec[128];

PageTable pt;
FrameTable ft;
PhysicalMemory mem;
SwapSpace Swap;

int main() {
    mem.resetMemory();
    Swap.resetSwap();
    mem.open();
    Swap.open();
    MMU mmu(pt, ft, mem, Swap);

    /*
    vis[0 ~ 2.5e7] => 0x00 ~ 0x017d7839;
    prime[0..1.6e6] => 0x017d7840 ~ 0x01df2039;
    int i => 0x01df2040; r1
    int dex => 0x01df2044; r2
    int j => 0x01df2048; r3
    ll p => 0x01df204c; r4
    ll p => 0x01df2054; r5
    */
    int sum = 0;
    for (int i = 0; i < 100; ++i) {
        intToChar(i + 1);
        mmu.write(i * 4, 4, buffer);
    }
    for (int i = 0; i < 100; ++i) {
        mmu.read(i * 4, 4, buffer);
        sum += charToInt();
    }
    cerr << sum << endl;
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
