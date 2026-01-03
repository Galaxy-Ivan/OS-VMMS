#include <iostream>
#include <fstream>
#include <string>
#include "mmu.h"
#include "tool.h"

using std::cin;
using std::cout;
using std::cerr;
using std::endl;

static bool init = [] {
	for (int i = 0; i <= 9; ++i) hexToDec[i + '0'] = i;
	for (int i = 10; i <= 15; ++i) hexToDec[i + 'a' - 10] = i;
	for (int i = 10; i <= 15; ++i) hexToDec[i + 'A' - 10] = i;
	return true;
}();

uchar buffer[128];
int hexToDec[128];
Vector<char> opV;
Vector<uint> addressV;
Vector<int> lenV;
int fst = false;
PageTable pt;
FrameTable ft;
PhysicalMemory mem;
SwapSpace Swap;
RandomGenerator rnd;

int main() {
	freopen(filePath, "r", stdin);

	mem.resetMemory();
	Swap.resetSwap();
	mem.open();
	Swap.open();
	MMU mmu(pt, ft, mem, Swap);

	char op;
	uint address = 0;
	int len = 0;

	clock_t startTime = clock();
	ll total = 1e7, lastCall = (1 << 16), cnt = 0; // rnd
	//ll total = 970'741'867, lastCall = (1 << 20), cnt = 0; // eurl
	//ll total = 638'506'725, lastCall = (1 << 20), cnt = 0; // map<vector>

	while (readIn(op, address, len)) {
		if (++cnt >= lastCall) { // 没什么用的神秘代码和神秘常数，只是进度条
			lastCall += (1LL << 16);
			int sec = (clock() - startTime) / CLOCKS_PER_SEC;
			int leftSec = sec / (1.0 * cnt / total) * (1 - (1.0 * cnt / total));
			cerr << 100.0 * cnt / total << "% Time Pass: " << sec / 60 << "min " << sec % 60
				 << " sec; Expect left time:" << leftSec / 60 << " min " << leftSec % 60 << " sec" << endl;
		}
		if (op == 'R') {
			mmu.read(address, len, buffer);
		}
		else if (op == 'W') {
			mmu.write(address, len, buffer);
		}
		else {
			cerr << "Unknown operation: " << op << endl;
		}
	}
	freopen("CON", "r", stdin);
	cerr << "Total " << cnt << " lines\n";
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
