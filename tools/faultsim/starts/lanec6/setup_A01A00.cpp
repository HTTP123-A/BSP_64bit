#include "setup.h"
// fill_n of 0x14-byte records: small count in edx (A01A00/A01A36), valid dst array in ecx (or null when n==1 for A01A10), 0x14-byte src in arg(1) (A01A04)
SETUP(0xA01A00) {
    const u32 n = random(10);
    c.edx = n;
    c.ecx = (n == 1 && random(4) == 0) ? 0u : object(0x14 * (n + 1));
    arg(1) = object(0x14);
}
