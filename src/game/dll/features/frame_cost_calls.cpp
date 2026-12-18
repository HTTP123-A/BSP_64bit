// frame_cost_calls.cpp - [frame_cost] calls_p1 / calls_p2: hot exe functions that still went through a module's general bridge get a direct
// entry with a short plain C++ body (claude2 frame_cost_1312, 13/12/2026). CHUA THU trong game.
// Bodies: frame_cost_calls_fx.h / _rr.h / _ac.h (rows in frame_cost_calls_fx_rows.inc / _rr_rows.inc / _ac_rows.inc), shared with the offline test (agents\claude2\frame_cost_1312\test).
//   [frame_cost]
//   calls_p1=0     20 rows (effect / model_anim + render_rest / game_world + app_core): 0 = today (module's hook) | 1 = C++ body | 2 = compare: the exe's ORIGINAL code runs through the
//                  trampoline, the body's prediction is checked (slow; BSPCHECK frame_cost_calls_bad, "frame_cost_calls: DIFFERENT")
//   calls_p2=0     reserved for a second part (no rows yet), same values
//   calls_skip=    hex addresses left alone (0x..,0x..)
// Install runs after every other installer (next to last46, before fast_leaves and dcallinst). Unlike last46 it TAKES OVER an address that
// another module already hooks: accepted are the vanilla bytes (module off) or a 5-byte jump into this DLL (HookIsOurs) whose overwritten
// range ends inside the row's `len` (the byte at va + len is still vanilla). The trampoline always gets the row's vanilla bytes, so OldThis
// runs the exe's original code, never the other module's hook. Afterwards the own->own direct tables of model_anim / effect / render_rest are
// rebuilt (they keep only VAs whose jump still reaches their stub), dcall checks the jump per call and is built after this.
#include "../ultra.h"
#include "frame_cost_calls_core.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>

extern "C" {
uint32_t fcc_orig[fcc::FCC_COUNT + 1];
volatile long fcc_fallback[fcc::FCC_COUNT + 1];
extern volatile long ma32_direct_on, fx32_direct_on, rr32_direct_on;
int ma32_direct_build(); int fx32_direct_build(); int rr32_direct_build();
}

namespace ultra::framecost {
namespace {
using fcc::u8; using fcc::u32;
using Check = void (*)(fcc::Frame&);
struct Row { u32 va; u8 len; u8 orig[17]; const void* body; u32 pops, flags; Check check; const char* name; int part; };
#define FCC_UNPACK(...) __VA_ARGS__
#define FCC_R1(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {FCC_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 1},
#define FCC_R2(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {FCC_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 1},
#define FCC_RP2(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {FCC_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 2},
#define FCC_RP3(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {FCC_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 3},
const Row kRows[] = {FCC_ROWS_FX(FCC_R1) FCC_ROWS_RR(FCC_R2) FCC_ROWS_AC(FCC_R2) FCC_ROWS_P2(FCC_RP2) FCC_ROWS_P3(FCC_RP3) {0, 0, {0}, nullptr, 0, 0, nullptr, nullptr, 0}};
constexpr int kN = fcc::FCC_COUNT;
constexpr int kParts = 3;   // calls_p1 (frame_cost_1312), calls_p2 effect + calls_p3 render batch (frame_cost2_1312)
static_assert(sizeof(kRows) / sizeof(kRows[0]) == kN + 1, "row table and enum differ");

volatile long g_checked[kN + 1], g_bad[kN + 1];
int g_mode[kParts + 1], g_on[kParts + 1], g_taken, g_installed;

uint8_t* g_page; size_t g_used;
uint8_t* Alloc(size_t n) {
    if (!g_page) g_page = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_page || g_used + n > 4096) return nullptr;
    uint8_t* p = g_page + g_used;
    g_used += (n + 15) & ~size_t(15);
    return p;
}
u32 MakeTramp(const Row& r) {                    // the row's vanilla instructions (no relative ones: tools\prolog.py) + jump to va + len
    uint8_t* t = Alloc(r.len + 5u);
    if (!t) return 0;
    memcpy(t, r.orig, r.len);
    t[r.len] = 0xE9;
    const int32_t rel = static_cast<int32_t>((r.va + r.len) - (reinterpret_cast<u32>(t) + r.len + 5));
    memcpy(t + r.len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, r.len + 5u);
    return reinterpret_cast<u32>(t);
}

// ---- mode 2 (same frame as last46): [xmm0-7][pushad][back into the entry][id][return address][arguments]
struct ShimFrame { float xmm[8][4]; u32 edi, esi, ebp, esp, ebx, edx, ecx, eax, back, id, ret, a[8]; };
static_assert(offsetof(ShimFrame, id) == 164 && offsetof(ShimFrame, a) == 172, "frame layout");
u32 CallN(u32 f, u32 c, u32 d, const u32* a, u32 n) {
    switch (n) {
    case 0: return reinterpret_cast<u32(__fastcall*)(u32, u32)>(f)(c, d);
    case 1: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(f)(c, d, a[0]);
    case 2: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(f)(c, d, a[0], a[1]);
    default: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2]);
    }
}
extern "C" void __cdecl fcc_compare(ShimFrame* s) {
    const int i = static_cast<int>(s->id);
    const Row& r = kRows[i];
    fcc::Frame f{s->ecx, s->edx, s->eax, s->a, 0.0f, i, true};
    if (r.check) r.check(f);
    else {                                           // pure rows (no check function): exe code, then the body, same EAX
        f.eax = CallN(fcc_orig[i], f.ecx, f.edx, f.a, r.pops / 4);
        f.ok = f.eax == CallN(reinterpret_cast<u32>(r.body), f.ecx, f.edx, f.a, r.pops / 4);
    }
    s->eax = f.eax;
    if (r.flags & fcc::F_FLOAT) memcpy(&s->id, &f.fres, 4);   // the float entry loads it from there
    g_checked[i] = g_checked[i] + 1;
    if (!f.ok) {
        const long n = InterlockedIncrement(&g_bad[i]);
        if (n <= 5) Log("frame_cost_calls: DIFFERENT %08X %s ecx=%08X edx=%08X a=%08X %08X ret=%08X", r.va, r.name, s->ecx, s->edx, s->a[0], s->a[1], s->ret);
    }
}
extern "C" __declspec(naked) void __cdecl fcc_shim() {
    __asm {
        pushad
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov eax, esp
        push eax
        call fcc_compare
        add esp, 4
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        popad
        ret
    }
}
// entry of mode 2: push id; call fcc_shim; [fld dword ptr [esp]]; lea esp, [esp + 4]; ret n  (pushad / popad keep every register the
// callers keep: ECX / EDX of the keepregs rows come back as they were)
uint8_t* MakeShim(int i) {
    uint8_t* const t = Alloc(32);
    if (!t) return nullptr;
    uint8_t* p = t;
    *p++ = 0x68; const u32 id = static_cast<u32>(i); memcpy(p, &id, 4); p += 4;
    *p = 0xE8; const int32_t rel = static_cast<int32_t>(reinterpret_cast<u32>(&fcc_shim) - (reinterpret_cast<u32>(p) + 5)); memcpy(p + 1, &rel, 4); p += 5;
    if (kRows[i].flags & fcc::F_FLOAT) { *p++ = 0xD9; *p++ = 0x04; *p++ = 0x24; }
    *p++ = 0x8D; *p++ = 0x64; *p++ = 0x24; *p++ = 0x04;
    *p++ = 0xC2; const uint16_t n = static_cast<uint16_t>(kRows[i].pops); memcpy(p, &n, 2); p += 2;
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

bool Skipped(const char* list, u32 va) {
    for (const char* p = list; *p;) {
        char* e = nullptr;
        const unsigned long v = strtoul(p, &e, 16);
        if (e == p) { ++p; continue; }
        if (v == va) return true;
        p = e;
    }
    return false;
}
// our 5-byte jump at va, and whatever that hook overwrote ends before va + len (E9 rel32, then NOPs or untouched vanilla bytes)
bool OursWithin(const Row& r, uintptr_t* to) {
    if (!HookIsOurs(r.va, to)) return false;
    const u8* p = reinterpret_cast<const u8*>(static_cast<uintptr_t>(r.va));
    for (u32 k = 5; k < r.len; ++k) if (p[k] != 0x90 && p[k] != r.orig[k]) return false;
    return p[r.len] == r.orig[r.len];
}
void Report(CompStats& s) {
    long long checked = 0, bad = 0, fb = 0;
    for (int i = 0; i < kN; ++i) { checked += g_checked[i]; bad += g_bad[i]; fb += fcc_fallback[i]; }
    s.calls = checked; s.bad = bad; s.fallback = fb; s.mode = "compare";
    Log("BSPCHECK frame_cost_calls_on=%d frame_cost_calls_taken=%d frame_cost_calls_checked=%lld frame_cost_calls_bad=%lld frame_cost_calls_fallback=%lld",
        g_installed, g_taken, checked, bad, fb);
    if (bad) for (int i = 0; i < kN; ++i) if (g_bad[i]) Log("frame_cost_calls: %08X %s bad=%ld of %ld", kRows[i].va, kRows[i].name, g_bad[i], g_checked[i]);
}
}  // namespace

void Install() {
    bool any = false;
    for (int g = 1; g <= kParts; ++g) {
        char key[12];
        snprintf(key, sizeof key, "calls_p%d", g);
        g_mode[g] = IniInt("frame_cost", key, 0);
        if (g_mode[g] != 1 && g_mode[g] != 2) g_mode[g] = 0;
        any = any || g_mode[g];
    }
    if (!any) return;
    char skip[1024];
    IniString("frame_cost", "calls_skip", "", skip, sizeof skip);
    for (int i = 0; i < kN; ++i) {
        const Row& r = kRows[i];
        const int m = g_mode[r.part];
        if (!m) continue;
        char nm[96];
        snprintf(nm, sizeof nm, "frame_cost_calls %s", r.name);
        if (Skipped(skip, r.va)) { Log("%s: %08X in calls_skip=, left alone", nm, r.va); continue; }
        const u8* p = reinterpret_cast<const u8*>(static_cast<uintptr_t>(r.va));
        const bool vanilla = memcmp(p, r.orig, r.len) == 0;
        uintptr_t to = 0;
        const bool ours = !vanilla && OursWithin(r, &to);
        if (!vanilla && !ours) {
            if (HookIsOurs(r.va, &to)) Log("%s: %08X our jump to %08X overwrote more than %u bytes, left alone", nm, r.va, static_cast<u32>(to), r.len);
            else Log("%s: %08X bytes are neither vanilla nor our jump (asm patch?), left alone", nm, r.va);
            continue;
        }
        if (ours && leaves::Owns(r.va)) { Log("%s: %08X belongs to [leaves], left alone", nm, r.va); continue; }
        if (!fcc_orig[i] && !(fcc_orig[i] = MakeTramp(r))) { Log("%s: no trampoline memory", nm); continue; }
        const void* target = m == 2 ? static_cast<const void*>(MakeShim(i)) : r.body;
        if (!target) { Log("%s: no entry memory", nm); continue; }
        bool done;
        if (ours) {
            HMODULE self = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&Install), &self);
            done = HookRetarget(nm, r.va, target, m == 2 ? &g_checked[i] : nullptr);
            if (done) { ++g_taken; Log("%s: %08X taken over (was our jump to %08X, dll+%X)", nm, r.va, static_cast<u32>(to), static_cast<u32>(to - reinterpret_cast<uintptr_t>(self))); }
        } else {
            done = HookLast46(nm, r.va, r.orig, r.len, target, (r.flags & fcc::F_EAXKEEP) != 0, false);
            if (done) Log("%s: %08X was vanilla (its module is off), hooked directly", nm, r.va);
        }
        if (done) { ++g_installed; ++g_on[r.part]; }
    }
    if (g_taken) {                                   // own->own tables: forget VAs whose jump no longer reaches the module's stub
        if (ma32_direct_on) Log("frame_cost_calls: model_anim direct table rebuilt, %d rows", ma32_direct_build());
        if (fx32_direct_on) Log("frame_cost_calls: effect direct table rebuilt, %d rows", fx32_direct_build());
        if (rr32_direct_on) Log("frame_cost_calls: render_rest direct table rebuilt, %d rows", rr32_direct_build());
    }
    if (g_mode[1] == 2 || g_mode[2] == 2 || g_mode[3] == 2) CompRegister("frame_cost_calls", "replace", &Report);
    Log("frame_cost_calls: calls_p1=%d calls_p2=%d calls_p3=%d, installed %d/%d/%d of %d rows (%d taken over from other modules) - CHUA THU", g_mode[1], g_mode[2],
        g_mode[3], g_on[1], g_on[2], g_on[3], kN, g_taken);
}
}  // namespace ultra::framecost
