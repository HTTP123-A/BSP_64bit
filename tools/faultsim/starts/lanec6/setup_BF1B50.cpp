#include "setup.h"
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
// valid ErrorReporter with optional CS (+4, BF1B76), std::map at +C containing current TID with non-empty context Strings (BF1BBE..BF1C77), output String arg(1), and message String arg(2) (BF1DEF..BF1EA4)
SETUP(0xBF1B50) {
    static const char* ctxs[] = {"Loading file.", "Opening pack!", "Reading data", "Init step."};
    static const char* msgs[] = {"", "Disk full", "Missing file.", "Bad header!", "Timeout"};
    set(self + 4, random(2) ? empty(0x20) : 0u);
    const u32 head = empty(0x40);
    for (u32 o = 0x18; o < 0x28; ++o) setByte(head + o, 1u);
    u32 keys[3] = {0u, 1u, 0u}, nodes[3] = {0u, 0u, 0u}, nk = 2u;
#ifdef _WIN32
    const u32 tid = (u32)::GetCurrentThreadId();
    if (tid > 1u) keys[nk++] = tid;
#endif
    for (u32 i = 0; i < nk; ++i) {
        const u32 nd = empty(0x40), cnt = random(4), arr = empty(cnt * 8 + 8);
        for (u32 k = 0; k < cnt; ++k) string(arr + k * 8, ctxs[random(4)]);
        set(nd, head); set(nd + 4, head); set(nd + 8, head);
        set(nd + 0x0C, keys[i]); set(nd + 0x10, arr); set(nd + 0x14, cnt);
        nodes[i] = nd;
    }
    if (nk == 2u) {
        set(nodes[0] + 8, nodes[1]); set(nodes[1] + 4, nodes[0]);
        set(head, nodes[0]); set(head + 4, nodes[0]); set(head + 8, nodes[1]);
    } else {
        set(nodes[1], nodes[0]); set(nodes[1] + 8, nodes[2]);
        set(nodes[0] + 4, nodes[1]); set(nodes[2] + 4, nodes[1]);
        set(head, nodes[0]); set(head + 4, nodes[1]); set(head + 8, nodes[2]);
    }
    set(self + 0x0C, 0u); set(self + 0x10, head); set(self + 0x14, nk);
    arg(1) = empty(8);
    const u32 msg = empty(8);
    string(msg, msgs[random(5)]);
    arg(2) = msg;
}
