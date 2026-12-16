#include "setup.h"
// valid MSVC vector<bool> src/dst containers (+0 bit count, +8 first, +C last) and checked bit iterators with srcStart<=srcEnd<=srcBits and len<=dstEnd<=dstBits (4916B0-491849)
SETUP(0x4916A0) {
    const u32 srcBuf = object(0x20);
    for (u32 i = 0; i < 4; ++i) set(srcBuf + i * 4, (random(0x10000) << 16) | random(0x10000));
    const u32 srcBits = 1 + random(96);
    const u32 srcCont = empty(0x10);
    set(srcCont + 0, srcBits);
    set(srcCont + 8, srcBuf);
    set(srcCont + 0xC, srcBuf + ((srcBits + 31) / 32) * 4);
    u32 srcStart = random(srcBits + 1), srcEnd = random(srcBits + 1);
    if (srcStart > srcEnd) { const u32 t = srcStart; srcStart = srcEnd; srcEnd = t; }
    const u32 len = srcEnd - srcStart;
    u32 dstBuf, dstCont, dstEnd;
    if (random(3) == 0) {
        dstBuf = srcBuf; dstCont = srcCont; dstEnd = srcEnd + random(srcBits - srcEnd + 1);
    } else {
        dstBuf = object(0x20);
        for (u32 i = 0; i < 6; ++i) set(dstBuf + i * 4, (random(0x10000) << 16) | random(0x10000));
        const u32 dstBits = len + random(64);
        dstCont = empty(0x10);
        set(dstCont + 0, dstBits);
        set(dstCont + 8, dstBuf);
        set(dstCont + 0xC, dstBuf + ((dstBits + 31) / 32) * 4);
        dstEnd = len + random(dstBits - len + 1);
    }
    arg(1) = empty(0x10);
    arg(2) = srcCont; arg(3) = srcBuf + (srcStart / 32) * 4; arg(4) = srcStart % 32;
    arg(5) = srcCont; arg(6) = srcBuf + (srcEnd / 32) * 4;   arg(7) = srcEnd % 32;
    arg(8) = dstCont; arg(9) = dstBuf + (dstEnd / 32) * 4;   arg(10) = dstEnd % 32;
}
