#include "setup.h"
// RenderStats_UnguardedPartition: contiguous array of 1..12 zeroed 0x12C-byte MaterialRecords in [edx, arg1) (B13F86..B13FB9) with valid String {len, char*} keys at +0x124/+0x128 for stricmp/swap (B13FE0..B14270) and 8-byte output pair at ecx (B13F8D, B14280..B14288)
SETUP(0xB13F80) {
    static const char* const names[] = {"", "hull", "Hull", "deck", "mast", "sail"};
    const u32 n = 1 + random(12), stride = 0x12C, arr = empty(n * stride);
    for (u32 i = 0; i < n; ++i) string(arr + i * stride + 0x124, names[random(6)]);
    c.ecx = empty(8);
    c.edx = arr;
    arg(1) = arr + n * stride;
}
