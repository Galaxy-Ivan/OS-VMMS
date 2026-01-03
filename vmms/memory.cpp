#include "memory.h"

PhysicalMemory::PhysicalMemory() : fp(nullptr) {}

PhysicalMemory::~PhysicalMemory() {
    close();
}

void PhysicalMemory::resetMemory()
{
    system("del memory.bin");
    freopen("memory.bin", "wb", stdout);

    // 往 memory.bin 中写入 4 MB 的 0
    for (int i = 0; i < 4 * 1024 * 1024; ++i) {
        putchar(0);
    }
    fclose(stdout);
}

bool PhysicalMemory::valid_address(uint frame, uint offset) const {
    if (frame >= FRAME_COUNT)
        return false;
    if (offset >= PAGE_SIZE)
        return false;
    return true;  // 0-index，访问的页面必须合法
}

size_t PhysicalMemory::physical_address(uint frame, uint offset) const {
    // 此处默认 farme 和 offset 都合法，做一个类似于二维数组向一维数组的压维
    return PAGE_SIZE * frame + offset;
}

bool PhysicalMemory::open(const char* path) {
    if (fp) {  // 如果上一个没关，给它先关上
        close();
    }
    fp = fopen(path, "rb+");
    return fp != nullptr;
}

void PhysicalMemory::close() {
    if (fp) {  // 只有打开过才关它
        fclose(fp);
        fp = nullptr;
    }
}

bool PhysicalMemory::read_uchar(uint frame, uint offset, uchar& value) {
#ifdef RNDINPUT
    return true;
#endif // RNDINPUT

    if (!valid_address(frame, offset) || !fp)
        return false;                               // 如果地址无效，或者还没打开文件，return false
    size_t addr = physical_address(frame, offset);  // 计算物理地址
    fseek(fp, addr, SEEK_SET);                      // 定位到该地址
    value = (uchar)fgetc(fp);                       // 读取一个字节
    return true;
}

bool PhysicalMemory::write_uchar(uint frame, uint offset, uchar value) {
#ifdef RNDINPUT
    return true;
#endif // RNDINPUT
    if (!valid_address(frame, offset) || !fp)
        return false;  // 同上
    size_t addr = physical_address(frame, offset);
    fseek(fp, addr, SEEK_SET);
    fputc(value, fp);  // 写入一个字节
    return true;
}

bool PhysicalMemory::read_page(uint frame, uchar* buffer) {
#ifdef RNDINPUT
    return true;
#endif // RNDINPUT
    // 等价于 return frame < FRAME_COUNT;
    if (!valid_address(frame, 0) || !fp)
        return false;
    size_t addr = physical_address(frame, 0);
    fseek(fp, addr, SEEK_SET);
    //for (size_t i = 0; i < PAGE_SIZE; ++i) {  // 读取一整页的信息
    //    buffer[i] = fgetc(fp);
    //}
    //return true;
    return fread(buffer, 1, PAGE_SIZE, fp) == PAGE_SIZE; // 1231 代码审查，fgetc 4096 次系统调用效率极低，建议改为 fread (By Claude Opus 4.5 Thinking)
}

bool PhysicalMemory::write_page(uint frame, const uchar* buffer) {
#ifdef RNDINPUT
    return true;
#endif // RNDINPUT
    // 等价于 return frame < FRAME_COUNT;
    if (!valid_address(frame, 0) || !fp)
        return false;
    size_t addr = physical_address(frame, 0);
    fseek(fp, addr, SEEK_SET);
    //for (size_t i = 0; i < PAGE_SIZE; ++i) {  // 写入一整页的信息
    //    fputc(buffer[i], fp);
    //}
    //return true;
    return fwrite(buffer, 1, PAGE_SIZE, fp) == PAGE_SIZE; // 1231 代码审查
}
