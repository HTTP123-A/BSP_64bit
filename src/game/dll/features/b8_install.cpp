// b8_install.cpp (big8 13/12): hooks the functions of the [lift_lab] b8_* switches (lift_lab_b8.inc). Runs before the ports, so a b8 row owns its address;
// older rows of the same address are refused by hook.cpp. Three kinds: new C++ (modules/b8), existing bodies that had no usable hook row (b8_sites.inc), and
// rows that stay with their own installer (module = true in lift_lab_b8.inc; nothing to do here). All default 0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include "../../modules/b8/b8.h"
#include <cstring>

extern "C" {
using u32 = uint32_t;
void __stdcall r232_l_4eb9b0();
void __stdcall r232_l_4eca30();
void __stdcall fu32_l_5001a0();
void __fastcall weapon32_hud_wg_update_5484f0(u32, u32);
void __stdcall ll32_l_58d9e0(u32);
void __stdcall nl32_l_5df510(u32);
void __stdcall rl332_l_5f24d0(u32, u32, u32, u32, u32, u32);
void __stdcall fu32_l_5f2d20();
void __stdcall fu32_l_5f3b50();
void __stdcall fu32_l_5f4c10(u32);
void __stdcall fu32_l_5f54f0();
void __stdcall fx32_l_60abd0(u32);
void __stdcall ac32_l_737c40(u32, u32);
void __stdcall hl32_sysopt_probe_hardware_73c3b0();
u32 __fastcall gw32_netcreate_construct_766fc0(u32, u32, u32, u32, u32, u32);
void __stdcall nl32_l_7752d0(u32);
void __stdcall nl32_l_776930(u32, u32, u32);
void __stdcall fx32_l_7eb380(u32);
void __fastcall ue32_unit_update_propellers_834e90(u32, u32, u32);
void __stdcall hl32_winmain_8f81f0(u32, u32, u32, u32);
void __stdcall hl32_hw_query_display_driver_991ef0();
void __stdcall ba32_l_9b0300(u32);
void __stdcall ba32_l_9b0fe0(u32);
void __stdcall ba32_l_9b1420(u32);
void __stdcall ba32_l_9b1ed0(u32);
void __stdcall ba32_l_a09810();
void __stdcall ba32_l_a0a280();
void __stdcall ba32_l_a0b420();
void __stdcall hl32_xlivepipe_create_a5e844(u32, u32, u32);
void __stdcall nl32_l_a5eecb(u32, u32);
void __stdcall rr32_l_ad4c30(u32, u32, u32, u32, u32);
void __stdcall r232_l_b46a70();
void __stdcall ac32_l_beb2c0();
void __stdcall hl32_win32_apply_window_mode_bebfa0(u32, u32, u32);
void __fastcall vfsa32_physstream_open_bf52a0(u32, u32, u32, u32);
void __stdcall dp32_l_c4bd60(u32, u32);
void __stdcall dp32_l_c4be10(u32, u32, u32);
extern volatile long ac32_calls[];
extern volatile long ba32_calls[];
extern volatile long dp32_calls[];
extern volatile long fu32_calls[];
extern volatile long fx32_calls[];
extern volatile long gw32_calls[];
extern volatile long hl32_calls[];
extern volatile long ll32_calls[];
extern volatile long nl32_calls[];
extern volatile long r232_calls[];
extern volatile long rl332_calls[];
extern volatile long rr32_calls[];
extern volatile long ue32_calls[];
extern volatile long vfsa32_calls[];
extern volatile long weapon32_calls_hi2[];
extern void* ac32_orig[];
extern void* ba32_orig[];
extern void* dp32_orig[];
extern void* fu32_orig[];
extern void* fx32_orig[];
extern void* ll32_orig[];
extern void* nl32_orig[];
extern void* r232_orig[];
extern void* rl332_orig[];
extern void* rr32_orig[];
}

namespace ultra::b8port {
namespace {
struct Site { uint32_t va; uint8_t n; uint8_t bytes[12]; const void* entry; volatile long* calls; void** orig; const char* name; };
#define B8_BYTES(...) {__VA_ARGS__}
#define X(va, n, bytes, entry, calls, orig, name) {va, n, B8_BYTES bytes, reinterpret_cast<const void*>(&entry), &calls, orig, name},
const Site kSites[] = {
#include "b8_sites.inc"
    {0, 0, {}, nullptr, nullptr, nullptr, nullptr}};
#undef X
const ::b8::Table* const kTables[] = {&::b8::kEntryRows, &::b8::kPortedRows, &::b8::kPatchedRows, &::b8::kFixedRows, &::b8::kEntryRows2, &::b8::kJobRows};
// first instructions of the exe + jump back: the machine lifts go there when their private stack is full (no relative operands in these bytes, checked by gen_b8.py)
void* Trampoline(const uint8_t* bytes, size_t n, uintptr_t back) {
    static uint8_t* pool; static size_t used;
    if (!pool) pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!pool || used + 32 > 4096) return nullptr;
    uint8_t* const t = pool + used; used += 32;
    memcpy(t, bytes, n); t[n] = 0xE9;
    const int32_t rel = static_cast<int32_t>(back - (reinterpret_cast<uintptr_t>(t) + n + 5)); memcpy(t + n + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}
}
void Install() {
    if (!::liftlab::g_nb8) return;
    int ok = 0, bad = 0;
    for (const ::b8::Table* t : kTables)
        for (int i = 0; i < t->n; ++i) {
            const ::b8::Row& r = t->rows[i];
            if (::liftlab::B8(r.va)) (HookB8(r.name, r.va, r.bytes, r.n, reinterpret_cast<const void*>(r.entry), r.calls) ? ok : bad)++;
        }
    for (const Site* s = kSites; s->va; ++s) {
        if (!::liftlab::B8(s->va)) continue;
        if (s->orig && !*s->orig) *s->orig = Trampoline(s->bytes, s->n, s->va + s->n);
        (HookB8(s->name, s->va, s->bytes, s->n, s->entry, CheckedLiftCounter(s->calls)) ? ok : bad)++;
    }
    int module = 0;
    for (int i = 0; i < ::liftlab::g_nb8; ++i) module += ::liftlab::g_b8[i]->module;
    Log("b8: %d functions hooked, %d failed, %d left to their own module's installer - big8_rest_1312, CHUA THU", ok, bad, module);
}
}
