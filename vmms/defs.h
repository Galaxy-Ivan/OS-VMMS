#ifndef DEF_H
#define DEF_H

#include <cstddef>
#include <cstdio>
#include <stdlib.h>
#include "reset.h"

constexpr size_t PAGE_SIZE = 4096;
constexpr size_t FRAME_COUNT = 1024;
constexpr size_t MEMORY_SIZE = PAGE_SIZE * FRAME_COUNT;
constexpr size_t SWAP_PAGE_CNT = 8192;
constexpr size_t SWAP_SIZE = PAGE_SIZE * SWAP_PAGE_CNT;
constexpr size_t PDE_COUNT = 1024;
constexpr size_t PTE_COUNT = 1024;
constexpr char filePath[] = "D:\\mem\\operator_eurl.log";

constexpr int randSeed = 998244353;
#define READ 0
#define WRITE 1
#define USE_CLOCK
#define RNDINPUT

using uint = unsigned int;
using uchar = unsigned char;
using ll = long long;
using uint64 = unsigned long long;

namespace DBG {
	void exit(const char* str);
	void say(const char* str);
};

#endif