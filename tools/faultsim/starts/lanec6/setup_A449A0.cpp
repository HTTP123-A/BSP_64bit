#include "setup.h"
// std::_Push_heap on 0x50-byte records: array in ecx, hole in edx, top in arg(1) (A449CA), key +0x48 (A449E0/A449EB), empty Strings +0x08 (A44A15/A44A89/A44AA2)
SETUP(0xA449A0) {
    const u32 n = 1 + random(15);
    const u32 arr = object(n * 0x50);
    for (u32 i = 0; i < n; ++i) {
        set(arr + i * 0x50 + 0x08, 0u);
        set(arr + i * 0x50 + 0x0C, 0u);
        set(arr + i * 0x50 + 0x48, (int)random(30) - 10);
    }
    const u32 top = random(3) ? 0u : random(n);
    const u32 hole = top + random(n - top);
    c.ecx = arr;
    c.edx = hole;
    arg(1) = top;
    for (u32 i = 2; i <= 21; ++i) arg(i) = random(0x10000);
    arg(4) = 0;
    arg(5) = 0;
    arg(20) = (u32)((int)random(30) - 10);
}
