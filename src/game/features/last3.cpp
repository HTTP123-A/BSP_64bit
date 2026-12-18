// last3.cpp - [last3]: the last 3 exe functions of the progress page as plain C++ behind a direct entry (claude2 last3_1312, 13/12/2026).
// CHUA THU trong game. Bodies: last3_menu.h (58C010), last3_list.h (597870), last3_flight.h (7DB680); rows in last3_*_rows.inc, shared with
// the offline test (agents\claude2\last3_1312\test).
//   [last3]
//   menu_page=1    58C010 MainMenu_BuildMissionDetailPage
//   lua_bind=1     597870 MainMenu_BuildMissionListPage (the coordinator's list called it a Lua binding)
//   flight_law=1   7DB680 PlaneFlight_CoreLaw
//                  0 = today (exe code) | 1 = C++ body | 2 = compare: the exe code runs, the row's check compares what it can
//                  (BSPCHECK last3_bad, "last3: DIFFERENT" lines)
// Installed after every other installer (with last46): an address is hooked ONLY when its first bytes are still the vanilla ones. The arrestor
// module hooks the three CALL sites of 7DB680 (not the function) and then calls 0x7DB680: that call reaches the body.
#include "../ultra.h"
#include "last3_core.h"
#include <cstring>
#include <cstdio>

extern "C" {
uint32_t l3_orig[l3::L3_COUNT + 1];
uint32_t l3_ceiljet;
volatile long l3_fallback[l3::L3_COUNT + 1];
}

namespace ultra::last3 {
namespace {
using l3::u8; using l3::u32;
using Check = void (*)(l3::Frame&);
struct Row { u32 va; u8 len; u8 orig[16]; const void* body; u32 pops, flags; Check check; const char* name; const char* key; };
#define L3_UNPACK(...) __VA_ARGS__
#define L3_ROW(ID, va, len, bytes, body, pops, flags, check, name, key) {va, len, {L3_UNPACK bytes}, reinterpret_cast<const void*>(&body), pops, flags, check, name, key},
const Row kRows[] = {L3_ALL_ROWS(L3_ROW) {0, 0, {0}, nullptr, 0, 0, nullptr, nullptr, nullptr}};
constexpr int kN = l3::L3_COUNT;
static_assert(sizeof(kRows) / sizeof(kRows[0]) == kN + 1, "row table and enum differ");

volatile long g_checked[kN + 1], g_bad[kN + 1];
int g_mode[kN + 1], g_installed;

uint8_t* g_page; size_t g_used;
uint8_t* Alloc(size_t n) {
    if (!g_page) g_page = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_page || g_used + n > 4096) return nullptr;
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

extern "C" void __cdecl l3_compare(ShimFrame* s) {
    const int i = static_cast<int>(s->id);
    const Row& r = kRows[i];
    l3::Frame f{s->ecx, s->edx, s->eax, s->a, 0.0f, i, true};
    r.check(f);   // every row has a check (side effects: only the exe code runs)
    s->eax = f.eax;
    g_checked[i] = g_checked[i] + 1;
    if (!f.ok) {
        const long n = InterlockedIncrement(&g_bad[i]);
        if (n <= 5) Log("last3: DIFFERENT %08X %s ecx=%08X a=%08X %08X ret=%08X", r.va, r.name, s->ecx, s->a[0], s->a[1], s->ret);
    }
}
extern "C" __declspec(naked) void __cdecl l3_shim() {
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
        call l3_compare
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
// entry of mode 2: push id; call l3_shim; lea esp, [esp + 4]; ret n
uint8_t* MakeShim(int i) {
    uint8_t* const t = Alloc(32);
    if (!t) return nullptr;
    uint8_t* p = t;
    *p++ = 0x68; const u32 id = static_cast<u32>(i); memcpy(p, &id, 4); p += 4;
    *p = 0xE8; const int32_t rel = static_cast<int32_t>(reinterpret_cast<u32>(&l3_shim) - (reinterpret_cast<u32>(p) + 5)); memcpy(p + 1, &rel, 4); p += 5;
    *p++ = 0x8D; *p++ = 0x64; *p++ = 0x24; *p++ = 0x04;
    *p++ = 0xC2; const uint16_t n = static_cast<uint16_t>(kRows[i].pops); memcpy(p, &n, 2); p += 2;
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

// The whole vanilla body must still be there, not only its first bytes (as [last46] after the A74 crash): a patch of ours INSIDE one of
// these functions would be lost with the function. tools/gen_last3_vanilla.py writes the fingerprints.
// Holes (left out of the fingerprint, checked one by one): 7DBE34..39 in 7DB680 = the vanilla fsub [F872F0] or the exe patch CEILJET.
struct Vanilla { u32 va, len, hash; };
const Vanilla kVanilla[] = {
#include "last3_vanilla.inc"
};
static_assert(sizeof(kVanilla) / sizeof(kVanilla[0]) == kN, "run tools/gen_last3_vanilla.py");
bool BodyVanilla(const Vanilla& v) {
    u32 h = 0x811C9DC5;
    for (u32 a = v.va; a < v.va + v.len; ++a) h = (h ^ (v.va == ::game::exe::fn::planes::coreLaw && a - 0x7DBE34 < 6 ? 0u : *reinterpret_cast<const u8*>(static_cast<uintptr_t>(a)))) * 0x01000193u;
    return h == v.hash;
}
// 7DBE34: vanilla, or CEILJET (jmp 1251900 + nop, and its code there unchanged: the body then follows it); anything else -> left alone
bool CeilSite() {
    static const u8 kStock[6] = {0xD8, 0x25, 0xF0, 0x72, 0xF8, 0x00};
    static const u8 kJump[6] = {0xE9, 0xC7, 0x5A, 0xA7, 0x00, 0x90};
    static const u8 kCode[0x3C] = {0x50, 0x8B, 0x07, 0x3B, 0x05, 0x04, 0x50, 0x25, 0x01, 0x75, 0x22, 0x8B, 0x87, 0x38, 0x05, 0x00, 0x00, 0x3D, 0x00, 0x00,
        0x01, 0x00, 0x72, 0x15, 0x80, 0xB8, 0x44, 0x01, 0x00, 0x00, 0x00, 0x74, 0x0C, 0x58, 0xD8, 0x25, 0x3C, 0x19, 0x25, 0x01, 0xE9, 0x0D, 0xA5, 0x58,
        0xFF, 0x58, 0xD8, 0x25, 0xF0, 0x72, 0xF8, 0x00, 0xE9, 0x01, 0xA5, 0x58, 0xFF, 0xCC, 0xCC, 0xCC};
    const void* site = reinterpret_cast<const void*>(0x7DBE34);
    if (memcmp(site, kStock, 6) == 0) { l3_ceiljet = 0; return true; }
    if (memcmp(site, kJump, 6) != 0) return false;
    MEMORY_BASIC_INFORMATION mi{};
    if (!VirtualQuery(reinterpret_cast<const void*>(0x1251900), &mi, sizeof mi) || mi.State != MEM_COMMIT) return false;
    if (memcmp(reinterpret_cast<const void*>(0x1251900), kCode, sizeof kCode) != 0) return false;
    l3_ceiljet = 1;
    return true;
}

void Report(CompStats& s) {
    long long checked = 0, bad = 0, fb = 0;
    for (int i = 0; i < kN; ++i) { checked += g_checked[i]; bad += g_bad[i]; fb += l3_fallback[i]; }
    s.calls = checked; s.bad = bad; s.fallback = fb; s.mode = "compare";
    Log("BSPCHECK last3_on=%d last3_checked=%lld last3_bad=%lld last3_fallback=%lld", g_installed, checked, bad, fb);
    if (bad) for (int i = 0; i < kN; ++i) if (g_bad[i]) Log("last3: %08X %s bad=%ld of %ld", kRows[i].va, kRows[i].name, g_bad[i], g_checked[i]);
}
}  // namespace

// the exe's own code of 0x7DB680 when our body (flight_law=1) is its entry, else 0 (used by plane_law.cpp)
uint32_t FlightLawExe() { return g_mode[l3::L3_7DB680] == 1 ? l3_orig[l3::L3_7DB680] : 0; }

void Install() {
    for (int i = 0; i < kN; ++i) {
        const Row& r = kRows[i];
        int m = IniInt("last3", r.key, 1);
        if (m != 1 && m != 2) m = 0;
        g_mode[i] = m;
        if (!m) continue;
        char nm[96];
        snprintf(nm, sizeof nm, "last3 %s", r.name);
        if (memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(r.va)), r.orig, r.len) != 0) {
            uintptr_t to = 0;
            if (HookIsOurs(r.va, &to)) Log("%s: %08X already goes to another part of the DLL (%08X), left alone", nm, r.va, static_cast<u32>(to));
            else Log("%s: %08X bytes are not the vanilla ones (patch or other hook), left alone", nm, r.va);
            g_mode[i] = 0;
            continue;
        }
        if (kVanilla[i].va != r.va || !BodyVanilla(kVanilla[i])) { Log("%s: %08X is patched inside its body, left alone", nm, r.va); g_mode[i] = 0; continue; }
        if (r.va == ::game::exe::fn::planes::coreLaw && !CeilSite()) { Log("%s: %08X holds another patch at 007DBE34, left alone", nm, r.va); g_mode[i] = 0; continue; }
        if (r.va == ::game::exe::fn::planes::coreLaw && l3_ceiljet) Log("%s: exe patch CEILJET at 007DBE34 is in, the body follows it", nm);
        if (!l3_orig[i] && !(l3_orig[i] = MakeTramp(r))) { Log("%s: no trampoline memory", nm); g_mode[i] = 0; continue; }
        const void* target = m == 2 ? static_cast<const void*>(MakeShim(i)) : r.body;
        if (!target) { Log("%s: no entry memory", nm); g_mode[i] = 0; continue; }
        if (HookLast46(nm, r.va, r.orig, r.len, target, (r.flags & l3::F_EAXKEEP) != 0, (r.flags & l3::F_INNERKEEP) != 0)) ++g_installed;
        else g_mode[i] = 0;
    }
    if (g_installed) CompRegister("last3", "replace", &Report);
    char line[160]; int k = 0;
    for (int i = 0; i < kN; ++i) k += snprintf(line + k, sizeof line - k, "%s%s=%d", i ? " " : "", kRows[i].key, g_mode[i]);
    Log("last3: %s, installed %d of %d rows - CHUA THU", kN ? line : "(no rows)", g_installed, kN);
}
}  // namespace ultra::last3
