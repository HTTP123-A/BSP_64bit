#include "setup.h"
// valid SEH epilogue frame with [ebp+4] kept at entry return address, [ebp-0x24] null or empty heap block, and 0x55a3a0 answered (6A78E8..6A7921)
SETUP(0x6A78E8) {
    const u32 bp = c.esp - 4;
    c.ebp = bp;
    c.esp = bp - 0x38;
    const u32 buf = random(4) ? empty(0x40) : 0u;
    set(bp - 0x38, random(1000));
    set(bp - 0x34, random(1000));
    set(bp - 0x30, random(1000));
    set(bp - 0x28, 0u);
    set(bp - 0x24, buf);
    set(bp - 0x20, buf);
    set(bp - 0x0C, 0u);
    set(bp - 0x04, 0u);
    set(bp, 0u);
    set(bp + 0x10, buf);
    answer(0x55a3a0, 0);
}
