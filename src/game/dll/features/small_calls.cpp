// small_calls.cpp (claude3 modern_algos_1312, 13/12/2026; CHUA THU in game). [small_calls], all default 0 = nothing hooked:
//   regions = 0|1|2   exe cave 0xCE1C00 "may I write here" with a 256-place region cache (2 = also ask Windows on every hit
//                     and count differences, "BSPCHECK small_calls_bad")
//   region_us = 1000  how long an answer is trusted (the cave: 1000)
//   pads = 0|1        XInputGetState (exe import slot 0xCE239C): a pad that is not plugged in is asked every pads_ms = 1000 ms
#include "ultra.h"
#include "small_calls_core.h"
#include <cstring>

namespace small_calls {
namespace {
RegionCache g_rc;
Pads g_pads;
XiGet g_real;
u32 g_trust = 10000;
bool g_verify;
DWORD g_againMs = 1000, g_tid;
volatile long g_other;
DWORD WINAPI PadHook(DWORD user, void* state) { return PadState(g_pads, g_real, user, state, g_againMs); }

void Flush() {
    ultra::Log("SMALLCALLS regions asked=%llu windows=%llu differ=%llu other_thread=%ld | pads asked=%llu real=%llu", g_rc.asked,
               g_rc.queries, g_rc.differ, g_other, g_pads.asked, g_pads.real);
    if (g_verify) ultra::Log("BSPCHECK small_calls_bad=%llu", g_rc.differ);
}
}  // namespace

extern "C" u32 __cdecl SmallCallsWritable(u32 p, u32 size) {
    const DWORD t = GetCurrentThreadId();
    if (t != g_tid) {                                        // the cache belongs to the first thread; others ask Windows
        if (g_tid) {
            InterlockedIncrement(&g_other);
            Region r;
            return p && p + size >= p && QueryWritable(p, p + size, r);
        }
        g_tid = t;
    }
    return Writable(g_rc, p, size, g_trust, g_verify);
}
// stdcall (ptr, size) ret 8; the cave keeps every register except EAX (its callers are patched code that relies on it)
__declspec(naked) void WritableEntry() {
    __asm {
        push ecx
        push edx
        sub esp, 128
        movups [esp], xmm0
        movups [esp + 16], xmm1
        movups [esp + 32], xmm2
        movups [esp + 48], xmm3
        movups [esp + 64], xmm4
        movups [esp + 80], xmm5
        movups [esp + 96], xmm6
        movups [esp + 112], xmm7
        push dword ptr [esp + 144]       ; size (128 + 8 + return + 4)
        push dword ptr [esp + 144]       ; ptr
        call SmallCallsWritable
        add esp, 8
        movups xmm0, [esp]
        movups xmm1, [esp + 16]
        movups xmm2, [esp + 32]
        movups xmm3, [esp + 48]
        movups xmm4, [esp + 64]
        movups xmm5, [esp + 80]
        movups xmm6, [esp + 96]
        movups xmm7, [esp + 112]
        add esp, 128
        pop edx
        pop ecx
        ret 8
    }
}

void Install() {
    const int regions = ultra::IniInt("small_calls", "regions", 0), pads = ultra::IniInt("small_calls", "pads", 0);
    if (!regions && !pads) return;
    bool r = false, p = false;
    if (regions) {
        g_verify = regions > 1;
        const int us = ultra::IniInt("small_calls", "region_us", 1000);
        g_trust = u32(us < 0 ? 0 : us > 1000000 ? 1000000 : us) * 10;
        static const uint8_t kCave[] = {0x60, 0x83, 0xEC, 0x20, 0xC7, 0x44, 0x24, 0x3C};   // pushad; sub esp,20h; mov [esp+3Ch],0
        if (!memcmp(reinterpret_cast<const void*>(0xCE1C00), kCave, sizeof kCave))
            r = ultra::HookJmp("small_calls 0xCE1C00 writable", 0xCE1C00, kCave, sizeof kCave, reinterpret_cast<const void*>(&WritableEntry));
    }
    if (pads) {
        g_againMs = DWORD(ultra::IniInt("small_calls", "pads_ms", 1000));
        static const uint8_t kThunk[] = {0xFF, 0x25, 0x9C, 0x23, 0xCE, 0x00};               // 0xC2F166 jmp [0xCE239C]
        auto* slot = reinterpret_cast<void**>(0xCE239C);
        DWORD old;
        if (!memcmp(reinterpret_cast<const void*>(0xC2F166), kThunk, sizeof kThunk) && *slot && VirtualProtect(slot, 4, PAGE_READWRITE, &old)) {
            g_real = reinterpret_cast<XiGet>(*slot);
            *slot = reinterpret_cast<void*>(&PadHook);
            VirtualProtect(slot, 4, old, &old);
            p = true;
        }
    }
    ultra::AddFlush(&Flush);
    ultra::Log("SMALLCALLS: regions=%d %s (trust %u us), pads=%d %s (%lu ms) (CHUA THU)", regions, regions ? (r ? "hooked" : "NOT hooked: other bytes") : "off",
               g_trust / 10, pads, pads ? (p ? "hooked" : "NOT hooked") : "off", g_againMs);
}
}  // namespace small_calls
