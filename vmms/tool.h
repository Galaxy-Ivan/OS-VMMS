#pragma once

#include <utility>
#include <random>
#include "Vector.h"
#include "defs.h"

extern uchar buffer[128];
extern int hexToDec[128];
extern Vector<char> opV;
extern Vector<uint> addressV;
extern Vector<int> lenV;
extern int fst;

bool readIn(char& op, uint& address, int& len);
void intToChar(uint x);
uint charToInt();
void LLToChar(uint64 x);
uint64 charToLL();
void cleanBuffer(int x);

template <typename T>
void reverse(T begin, T end);

template<typename T>
inline void reverse(T begin, T end) {
    while (begin != end && begin != --end) {
        std::swap(*begin, *end);
        ++begin;
    }
}

class RandomGenerator {
private:
    std::mt19937 mt; // 核心引擎 (Mersenne Twister 19937)

public:
    // 构造函数：默认使用随机设备初始化 (真随机种子)
    RandomGenerator() {
        std::random_device rd;
        mt.seed(rd());
    }

    // 构造函数：允许初始化时直接指定固定种子
    RandomGenerator(unsigned int seed) {
        mt.seed(seed);
    }

    // 功能 1: setSeed (重置种子)
    void setSeed(unsigned int seed) {
        mt.seed(seed);
    }

    // 功能 2: rnd() - 返回一个原始的 32 位随机无符号整数
    uint32_t rnd() {
        return mt();
    }

    // 功能 2 扩展: rnd(min, max) - 返回 [min, max] 闭区间内的整数
    int rnd(int min, int max) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(mt);
    }

    // 功能 2 扩展: rndDouble() - 返回 [0.0, 1.0) 范围内的浮点数
    double rndDouble() {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(mt);
    }
};
extern RandomGenerator rnd;