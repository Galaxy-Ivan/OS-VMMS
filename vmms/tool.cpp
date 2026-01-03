#include "tool.h"
#include <iostream>
#include <random>
#include <ctime>
size_t rndcnt = 0;
bool readIn(char& op, uint& address, int& len) {
#ifdef RNDINPUT
    int v[] = { 1, 4, 8 };
    if (fst) {
        op = opV.back(); opV.pop_back();
        address = addressV.back(); addressV.pop_back();
        len = lenV.back(); lenV.pop_back();
    }
    else {
        op = "RW"[rnd.rnd(0, 1)];
        address = rnd.rnd(0, MEMORY_SIZE - 1) * 8;
        len = v[rnd.rnd(0, 2)];
        opV.push_back(op);
        addressV.push_back(address);
        lenV.push_back(len);
    }
    if (rndcnt++ == 1e7) {
        rndcnt = 0;
        fst = true;
        reverse(opV.begin(), opV.end());
        reverse(addressV.begin(), addressV.end());
        reverse(lenV.begin(), lenV.end());
        return false;
    }
    return true;
#endif // RNDINPUT

    // R 0x0059fd50 4
    char c;
    op = getchar();
    c = getchar();
    c = getchar();
    c = getchar();
    address = 0;
    for (int i = 0; i < 8; ++i) {
        address <<= 4;
        address |= hexToDec[getchar()];
    }
    c = getchar();
    len = 0;
    while ((c = getchar()) != '\n') {
        if (c == EOF)
            return false;
        len *= 10;
        len += c - '0';
    }
    return true;
}

void intToChar(uint x) {
    buffer[0] = x & 255;
    x >>= 8;
    buffer[1] = x & 255;
    x >>= 8;
    buffer[2] = x & 255;
    x >>= 8;
    buffer[3] = x & 255;
}
uint charToInt() {
    uint x = buffer[3];
    x <<= 8;
    x |= buffer[2];
    x <<= 8;
    x |= buffer[1];
    x <<= 8;
    x |= buffer[0];
    return x;
}
void LLToChar(uint64 x) {
    buffer[0] = x & 255;
    x >>= 8;
    buffer[1] = x & 255;
    x >>= 8;
    buffer[2] = x & 255;
    x >>= 8;
    buffer[3] = x & 255;
    x >>= 8;
    buffer[4] = x & 255;
    x >>= 8;
    buffer[5] = x & 255;
    x >>= 8;
    buffer[6] = x & 255;
    x >>= 8;
    buffer[7] = x & 255;
}
uint64 charToLL() {
    uint64 x = buffer[7];
    x <<= 8;
    x |= buffer[6];
    x <<= 8;
    x |= buffer[5];
    x <<= 8;
    x |= buffer[4];
    x <<= 8;
    x |= buffer[3];
    x <<= 8;
    x |= buffer[2];
    x <<= 8;
    x |= buffer[1];
    x <<= 8;
    x |= buffer[0];
    return x;
}
void cleanBuffer(int x) {
    for (int i = 0; i < x; ++i)
        buffer[i] = '\0';
}