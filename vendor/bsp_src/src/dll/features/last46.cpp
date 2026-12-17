// last46.cpp - [last46]: the last exe functions of the progress page as plain C++ behind a direct entry (claude2 last46_1312, 13/12/2026).
// CHUA THU trong game. Bodies: last46_g1.h .. last46_g5.h (rows in last46_gN_rows.inc), shared with the offline test.
//   [last46]
//   g1=0 .. g5=0   per group: 0 = today (exe code) | 1 = C++ body | 2 = compare: the exe code runs, its result is checked against the body's
//                  prediction (slow; BSPCHECK last46_bad, "last46: DIFFERENT" lines)
//   skip=          hex addresses left alone (0x..,0x..)
// Install runs after every other installer (just before fast_leaves, which touches none of these addresses). It hooks an address ONLY when its first bytes are still the
// vanilla ones. A jump of another module, an asm patch or our own patch inside the function (inner_patch.inc, e.g. r7 / r4 at B47611) keeps its
// place and is logged ("left alone" / "refused"). r7 / r4 / render_core replace renderer vtable slots and call the exe address afterwards:
// that call then reaches the body, the slot hook stays theirs.
#include "../ultra.h"
#include "last46_core.h"
#include "wpn.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>

extern "C" {
uint32_t l46_orig[l46::L46_COUNT + 1];
uint32_t (__cdecl* l46_role_name)(uint32_t);
volatile long l46_fallback[l46::L46_COUNT + 1];
}

namespace ultra::last46 {
namespace {
using l46::u8; using l46::u32;
using Check = void (*)(l46::Frame&);
struct Row { u32 va; u8 len; u8 orig[16]; const void* body; u32 pops, flags; Check check; const char* name; int group; };
#define L46_UNPACK(...) __VA_ARGS__
#define L46_ROW(g) (ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, g},
#define L46_R1(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 1},
#define L46_R2(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 2},
#define L46_R3(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 3},
#define L46_R4(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 4},
#define L46_R5(ID, va, len, bytes, body, pops, flags, check, name) {va, len, {L46_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, 5},
const Row kRows[] = {L46_ROWS_G1(L46_R1) L46_ROWS_G2(L46_R2) L46_ROWS_G3(L46_R3) L46_ROWS_G4(L46_R4) L46_ROWS_G5(L46_R5) {0, 0, {0}, nullptr, 0, 0, nullptr, nullptr, 0}};
constexpr int kN = l46::L46_COUNT;
static_assert(sizeof(kRows) / sizeof(kRows[0]) == kN + 1, "row table and enum differ");

volatile long g_checked[kN + 1], g_bad[kN + 1];
int g_mode[6], g_on[6], g_installed, g_patched;

// ---- trampolines: the replaced instructions + jump back (no relative instruction among them: checked by tools\prolog.py when a row is written)
uint8_t* g_page; size_t g_used;
uint8_t* Alloc(size_t n) {
    if (!g_page) g_page = static_cast<uint8_t*>(VirtualAlloc(nullptr, 8192, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_page || g_used + n > 8192) return nullptr;
    uint8_t* p = g_page + g_used;
    g_used += (n + 15) & ~size_t(15);
    return p;
}
u32 MakeTramp(const Row& r) {
    uint8_t* t = Alloc(r.len + 5u);
    if (!t) return 0;
    memcpy(t, r.orig, r.len);
    t[r.len] = 0xE9;
    const int32_t rel = static_cast<int32_t>((r.va + r.len) - (reinterpret_cast<u32>(t) + r.len + 5));
    memcpy(t + r.len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, r.len + 5u);
    return reinterpret_cast<u32>(t);
}

// ---- mode 2: [xmm0-7][pushad][back into the entry][id][return address][arguments]
struct ShimFrame { float xmm[8][4]; u32 edi, esi, ebp, esp, ebx, edx, ecx, eax, back, id, ret, a[8]; };
static_assert(offsetof(ShimFrame, id) == 164 && offsetof(ShimFrame, a) == 172, "frame layout");

u32 CallN(u32 f, u32 c, u32 d, const u32* a, u32 n) {        // thiscall / stdcall / cdecl without stack arguments: same call
    switch (n) {
    case 0: return reinterpret_cast<u32(__fastcall*)(u32, u32)>(f)(c, d);
    case 1: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(f)(c, d, a[0]);
    case 2: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(f)(c, d, a[0], a[1]);
    case 3: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2]);
    case 4: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2], a[3]);
    default: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32, u32, u32)>(f)(c, d, a[0], a[1], a[2], a[3], a[4], a[5]);
    }
}
float CallNF(u32 f, u32 c, u32 d, const u32* a, u32 n) {
    switch (n) {
    case 0: return reinterpret_cast<float(__fastcall*)(u32, u32)>(f)(c, d);
    case 1: return reinterpret_cast<float(__fastcall*)(u32, u32, u32)>(f)(c, d, a[0]);
    default: return reinterpret_cast<float(__fastcall*)(u32, u32, u32, u32)>(f)(c, d, a[0], a[1]);
    }
}
// the C++ body is a function of this program: called as itself (x86: __fastcall as declared; x64: the one convention), never through
// a 32-bit address
u32 BodyN(const void* b, u32 c, u32 d, const u32* a, u32 n) {
    switch (n) {
    case 0: return reinterpret_cast<u32(__fastcall*)(u32, u32)>(b)(c, d);
    case 1: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(b)(c, d, a[0]);
    case 2: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(b)(c, d, a[0], a[1]);
    case 3: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32)>(b)(c, d, a[0], a[1], a[2]);
    case 4: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32)>(b)(c, d, a[0], a[1], a[2], a[3]);
    default: return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32, u32, u32)>(b)(c, d, a[0], a[1], a[2], a[3], a[4], a[5]);
    }
}
float BodyNF(const void* b, u32 c, u32 d, const u32* a, u32 n) {
    switch (n) {
    case 0: return reinterpret_cast<float(__fastcall*)(u32, u32)>(b)(c, d);
    case 1: return reinterpret_cast<float(__fastcall*)(u32, u32, u32)>(b)(c, d, a[0]);
    default: return reinterpret_cast<float(__fastcall*)(u32, u32, u32, u32)>(b)(c, d, a[0], a[1]);
    }
}
extern "C" void __cdecl l46_compare(ShimFrame* s) {
    const int i = static_cast<int>(s->id);
    const Row& r = kRows[i];
    l46::Frame f{s->ecx, s->edx, s->eax, s->a, 0.0f, i, true};
    if (r.check) r.check(f);
    else if (r.flags & l46::F_FLOAT) {
        f.fres = CallNF(l46_orig[i], f.ecx, f.edx, f.a, r.pops / 4);
        const float b = BodyNF(r.body, f.ecx, f.edx, f.a, r.pops / 4);
        f.ok = f.fres == b || (f.fres != f.fres && b != b);
    } else {
        f.eax = CallN(l46_orig[i], f.ecx, f.edx, f.a, r.pops / 4);
        f.ok = f.eax == BodyN(r.body, f.ecx, f.edx, f.a, r.pops / 4);
    }
    s->eax = f.eax;
    if (r.flags & l46::F_FLOAT) memcpy(&s->id, &f.fres, 4);   // the float entry loads it from there
    g_checked[i] = g_checked[i] + 1;
    if (!f.ok) {
        const long n = InterlockedIncrement(&g_bad[i]);
        if (n <= 5) Log("last46: DIFFERENT %08X %s ecx=%08X edx=%08X a=%08X %08X ret=%08X", r.va, r.name, s->ecx, s->edx, s->a[0], s->a[1], s->ret);
    }
}
extern "C" __declspec(naked) void __cdecl l46_shim() {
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
        call l46_compare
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
// entry of mode 2: push id; call l46_shim; [fld dword ptr [esp]]; lea esp, [esp + 4]; ret n
uint8_t* MakeShim(int i) {
    uint8_t* const t = Alloc(32);
    if (!t) return nullptr;
    uint8_t* p = t;
    *p++ = 0x68; const u32 id = static_cast<u32>(i); memcpy(p, &id, 4); p += 4;
    *p = 0xE8; const int32_t rel = static_cast<int32_t>(reinterpret_cast<u32>(&l46_shim) - (reinterpret_cast<u32>(p) + 5)); memcpy(p + 1, &rel, 4); p += 5;
    if (kRows[i].flags & l46::F_FLOAT) { *p++ = 0xD9; *p++ = 0x04; *p++ = 0x24; }
    *p++ = 0x8D; *p++ = 0x64; *p++ = 0x24; *p++ = 0x04;
    *p++ = 0xC2; const uint16_t n = static_cast<uint16_t>(kRows[i].pops); memcpy(p, &n, 2); p += 2;
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

// The whole vanilla body must still be there, not only its first bytes: a patch of ours INSIDE a function is lost with the function (A74 crash 13/12:
// wpn's AimThunk in 8BE2F0). Patches the C++ body honours are holes here and in tools/gen_last46_vanilla.py.
struct Vanilla { u32 va, len, hash; };
const Vanilla kVanilla[] = {
#include "last46_vanilla.inc"
};
static_assert(sizeof(kVanilla) / sizeof(kVanilla[0]) == kN, "run tools/gen_last46_vanilla.py");
bool Hole(u32 va, u32 a) { return (va == ::game::exe::fn::script::LuaBinding_GetPlayerActWeapon && a - 0x8BE3DA < 7) || (va == ::game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix && (a - 0xB47612 < 4 || a - 0xB4762A < 4)); }
bool BodyVanilla(const Vanilla& v) {
    u32 h = 0x811C9DC5;
    for (u32 a = v.va; a < v.va + v.len; ++a) h = (h ^ (Hole(v.va, a) ? 0u : *reinterpret_cast<const u8*>(static_cast<uintptr_t>(a)))) * 0x01000193u;
    return h == v.hash;
}
// 8BE2F0: the vanilla table read, or wpn's patch (then the body asks wpn). Anything else there (the asm AAMAIM with [wpn] enabled=0): the exe code stays.
bool RoleSite() {
    static const u8 kStock[7] = {0x8B, 0x0C, 0x85, 0xC4, 0xCF, 0xE0, 0x00};
    if (wpn::OwnsAimSite()) { l46_role_name = &wpn::RoleName; return true; }
    return memcmp(reinterpret_cast<const void*>(0x8BE3DA), kStock, 7) == 0;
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

void Report(CompStats& s) {
    long long checked = 0, bad = 0, fb = 0;
    for (int i = 0; i < kN; ++i) { checked += g_checked[i]; bad += g_bad[i]; fb += l46_fallback[i]; }
    s.calls = checked; s.bad = bad; s.fallback = fb; bool cmp = false; for (int g = 1; g < 6; ++g) cmp = cmp || g_mode[g] == 2;
    s.mode = cmp ? "compare" : "replace";   // x87_mode_1312: was a fixed "compare" label although g1..g5 = 1 (replace)
    Log("BSPCHECK last46_on=%d last46_checked=%lld last46_bad=%lld last46_fallback=%lld", g_installed, checked, bad, fb);
    static long s_last[kN + 1];                               // rare paths sent to the exe code, per function, only when the number moved on
    for (int i = 0; i < kN; ++i) if (const long n = l46_fallback[i]; n != s_last[i]) { Log("last46: %08X %s exe path %ld", kRows[i].va, kRows[i].name, n); s_last[i] = n; }
    if (bad) for (int i = 0; i < kN; ++i) if (g_bad[i]) Log("last46: %08X %s bad=%ld of %ld", kRows[i].va, kRows[i].name, g_bad[i], g_checked[i]);
}
}  // namespace

void Install() {
    bool any = false;
    for (int g = 1; g <= 5; ++g) {
        char key[4] = {'g', static_cast<char>('0' + g), 0, 0};
        g_mode[g] = IniInt("last46", key, 0);
        if (g_mode[g] != 1 && g_mode[g] != 2) g_mode[g] = 0;
        any = any || g_mode[g];
    }
    if (!any) return;
    char skip[1024];
    IniString("last46", "skip", "", skip, sizeof skip);
    for (int i = 0; i < kN; ++i) {
        const Row& r = kRows[i];
        const int m = g_mode[r.group];
        if (!m) continue;
        char nm[96];
        snprintf(nm, sizeof nm, "last46 %s", r.name);
        if (Skipped(skip, r.va)) { Log("%s: %08X in skip=, left alone", nm, r.va); continue; }
        if (memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(r.va)), r.orig, r.len) != 0) {
            uintptr_t to = 0;
            if (HookIsOurs(r.va, &to)) Log("%s: %08X already goes to another part of the DLL (%08X), left alone", nm, r.va, static_cast<u32>(to));
            else Log("%s: %08X bytes are not the vanilla ones (patch or other hook), left alone", nm, r.va);
            continue;
        }
        if (kVanilla[i].va != r.va || !BodyVanilla(kVanilla[i])) { Log("%s: %08X is patched inside its body, left alone", nm, r.va); ++g_patched; continue; }
        if (r.va == ::game::exe::fn::script::LuaBinding_GetPlayerActWeapon && !RoleSite()) { Log("%s: %08X holds another patch at 008BE3DA, left alone", nm, r.va); ++g_patched; continue; }
        if (!l46_orig[i] && !(l46_orig[i] = MakeTramp(r))) { Log("%s: no trampoline memory", nm); continue; }
        const void* target = m == 2 ? static_cast<const void*>(MakeShim(i)) : r.body;
        if (!target) { Log("%s: no entry memory", nm); continue; }
        if (HookLast46(nm, r.va, r.orig, r.len, target, (r.flags & l46::F_EAXKEEP) != 0, (r.flags & l46::F_INNERKEEP) != 0)) { ++g_installed; ++g_on[r.group]; }
    }
    if (g_installed) CompRegister("last46", "replace", &Report);
    Log("last46: g1=%d g2=%d g3=%d g4=%d g5=%d, installed %d/%d/%d/%d/%d of %d rows, %d patched inside - CHUA THU", g_mode[1], g_mode[2], g_mode[3], g_mode[4], g_mode[5],
        g_on[1], g_on[2], g_on[3], g_on[4], g_on[5], kN, g_patched);
}
}  // namespace ultra::last46
