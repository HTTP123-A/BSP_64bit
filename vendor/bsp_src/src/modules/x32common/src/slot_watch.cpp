// L 12/12 [x32] slot_watch (diagnosis, default 0): who writes a code address of this DLL into the ShipAi neighbour list?
// IJN01 / IJN02: S+0x604 = count 7, slot 5 (S+0x61C) = x32_ext's ext_back. preserve_check found no callee losing edi.
// Before the two functions that store into the list run (0x9F0D20 append, 0x9F0EA0 compaction; ecx = S) the calling thread's
// debug registers DR0-DR3 are set to slots 4-7 (4-byte write). The trap comes right AFTER the writing instruction: if the
// slot now holds an address inside this DLL, one line logs the instruction, the registers and the stack words that are code.
// Debug registers are per thread, so the watch stays on that S until the thread arms another one. Never changes game data.
#if defined(_M_IX86)
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include "slot_watch.h"
namespace slotwatch {
static void (*g_log)(const char*);
static uintptr_t g_lo, g_hi;            // this DLL
static volatile LONG g_lines, g_arms, g_hits;
static thread_local uintptr_t t_s;      // S armed on this thread
constexpr DWORD kArm = 0xE0503260u;     // private, continuable: lets the handler edit this thread's debug registers
constexpr uint32_t kFirst = 0x608 + 4 * 4;
static bool readable(const void* p, size_t n) {
    MEMORY_BASIC_INFORMATION m; if (!VirtualQuery(p, &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    return (uintptr_t)p + n <= (uintptr_t)m.BaseAddress + m.RegionSize;
}
static void report(const CONTEXT* c, int i, uintptr_t v) {
    if (InterlockedIncrement(&g_lines) > 16) return;
    char b[1400]; int k = snprintf(b, sizeof b, "x32 SLOT WATCH: list %08X slot %d (count %d) = %08X (dll+%X) written just before eip %08X (dll+%X) | eax %08X ebx %08X ecx %08X edx %08X esi %08X edi %08X ebp %08X esp %08X | thread %lu | stack:",
        (unsigned)t_s, 4 + i, readable((void*)(t_s + 0x604), 4) ? *(int*)(t_s + 0x604) : -1, (unsigned)v, (unsigned)(v - g_lo), (unsigned)c->Eip, (c->Eip >= g_lo && c->Eip < g_hi) ? (unsigned)(c->Eip - g_lo) : 0u,
        (unsigned)c->Eax, (unsigned)c->Ebx, (unsigned)c->Ecx, (unsigned)c->Edx, (unsigned)c->Esi, (unsigned)c->Edi, (unsigned)c->Ebp, (unsigned)c->Esp, GetCurrentThreadId());
    const uint32_t* sp = (const uint32_t*)(uintptr_t)(c->Esp & ~3u);
    for (int w = 0; w < 160 && k > 0 && k < (int)sizeof b - 32; ++w) {
        if ((w == 0 || !((uintptr_t)(sp + w) & 4095)) && !readable(sp + w, 4)) break;
        const uint32_t x = sp[w];
        if (x >= 0x401000u && x < 0x00CE2000u) k += snprintf(b + k, sizeof b - k, " [%X]exe %08X", w * 4, x);
        else if (x >= g_lo && x < g_hi) k += snprintf(b + k, sizeof b - k, " [%X]dll+%X", w * 4, (unsigned)(x - g_lo));
    }
    if (g_log) g_log(b);
}
static LONG CALLBACK veh(EXCEPTION_POINTERS* e) {
    CONTEXT* c = e->ContextRecord; const DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code == kArm) {
        c->Dr0 = t_s + kFirst; c->Dr1 = c->Dr0 + 4; c->Dr2 = c->Dr0 + 8; c->Dr3 = c->Dr0 + 12;
        c->Dr6 = 0; c->Dr7 = 0x55u | 0xDDDD0000u;       // local enable 0-3; each: RW = 01 (write), LEN = 11 (4 bytes)
        c->ContextFlags |= CONTEXT_DEBUG_REGISTERS;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code != EXCEPTION_SINGLE_STEP || !t_s || !(c->Dr6 & 15) || c->Dr0 != t_s + kFirst) return EXCEPTION_CONTINUE_SEARCH;
    InterlockedIncrement(&g_hits);
    for (int i = 0; i < 4; ++i) if (c->Dr6 & (1u << i)) {
        const uintptr_t a = t_s + kFirst + 4 * i;
        const uintptr_t v = readable((void*)a, 4) ? *(uint32_t*)a : 0;
        if (v >= g_lo && v < g_hi) report(c, i, v);
    }
    c->Dr6 = 0; c->ContextFlags |= CONTEXT_DEBUG_REGISTERS;
    return EXCEPTION_CONTINUE_EXECUTION;
}
void arm(uint32_t s) {
    if (!g_log || s < 0x10000u || t_s == s) return;
    t_s = s;
    if (InterlockedIncrement(&g_arms) == 2) {   // 1 = the self-test
        char b[120]; snprintf(b, sizeof b, "x32 SLOT WATCH: first list armed, S %08X, thread %lu", (unsigned)s, GetCurrentThreadId()); g_log(b);
    }
    RaiseException(kArm, 0, 0, nullptr);
}
// the breakpoint really fires on this machine: arm a dummy list, write one harmless value, expect exactly one trap
bool selftest() {
    static uint32_t dummy[0x900 / 4]; const long h0 = g_hits;
    arm((uint32_t)(uintptr_t)dummy);
    *(volatile uint32_t*)((char*)dummy + 0x61C) = 1;
    return g_hits == h0 + 1;
}
bool start(void (*log)(const char*), uintptr_t lo, uintptr_t hi) {
    if (g_log) return true;
    g_lo = lo; g_hi = hi;
    if (!AddVectoredExceptionHandler(1, &veh)) return false;
    g_log = log; return true;
}
void counts(long& arms, long& hits, long& lines) { arms = g_arms; hits = g_hits; lines = g_lines; }
}
#endif
