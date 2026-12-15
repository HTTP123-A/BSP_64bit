// argchk.cpp (L 13/12): prints what modules/argchk/bsp_argchk.h finds. [argchk] log=1 (default). CHUA THU.
//   ARGCHK MISSING|EXTRA|POPS0 target=XXXXXXXX passed=N popped=M ecx=.. (vt=..) ret=dll+.. stack=dll+.. ..  count=N
// MISSING / EXTRA = proven wrong argument count. POPS0 = the target popped nothing: cdecl with a leftover ECX, or the
// arguments belong to another call. Names: tools/argchk_names.py <log> <pdb>.
#include "../ultra.h"
#include "../../modules/argchk/bsp_argchk.h"

namespace ultra::argchk {
namespace {
volatile long g_bad;
void Print(bool final) {
    for (auto& e : bspargchk::g_table.e) {
        if (e.state != 2) continue;
        const long c = e.count;
        if (e.printed && !(final && c != e.printed)) continue;
        const bool zero = e.left == int32_t(4 * e.n);
        const int popped = int(e.n) - e.left / 4;
        if (!e.printed && !zero) _InterlockedIncrement(&g_bad);
        e.printed = c;
        const uint32_t base = uint32_t(uintptr_t(__ImageBase));
        Log("ARGCHK %s target=%08X passed=%u popped=%d left=%d ecx=%08X ret=dll+%X stack=%X %X %X %X %X %X %X %X count=%ld%s",
            zero ? "POPS0" : e.left < 0 ? "MISSING" : "EXTRA", e.target, e.n, popped, e.left, e.ecx, e.ret - base,
            e.bt[0], e.bt[1], e.bt[2], e.bt[3], e.bt[4], e.bt[5], e.bt[6], e.bt[7], c, final ? " (final)" : "");
    }
}
DWORD WINAPI Reporter(void*) { for (;;) { Sleep(250); Print(false); } }
void Final() { Print(true); Log("ARGCHK summary: wrong counts=%ld, not recorded=%ld", g_bad, bspargchk::g_table.lost); }
}
void Install() {
    if (!IniInt("argchk", "log", 1)) return;
    HANDLE h = CreateThread(nullptr, 64 * 1024, Reporter, nullptr, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr);
    if (!h) { Log("argchk: no reporter thread (%lu)", GetLastError()); return; }
    SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
    CloseHandle(h);
    AddFlush(Final);
    Log("argchk: on (argument count of every call from the hand ports into the game)");
}
}
