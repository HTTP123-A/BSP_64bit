// FXSHADOW (08/12/2026, claude2 B15/B16 shadow): in-game shadow of the B15 particle port (Codex, MOD\agents\codex\b15_particles,
// copied unchanged to ..\src + ..\include). One TU: also compiles ..\src\particles_game32.cpp (Codex's thunks, used by replace).
//   bsp_ultra.ini
//   [fxshadow]
//   enabled=1
//   shadow_mask=7E      ; hex, bit = Codex dispatch ID. Shadowable: 1-6 (= 7E). Others are logged and skipped.
//   replace_mask=0      ; hex, bit ID -> port only (Codex's thunk inside a register-exact naked entry, no exe code, no
//                       ; compare). Allowed: 1-5 (= 3E); 6 is refused (falls back to shadow if its shadow bit is set). CHUA THU.
// review_b15b16_regs (09/12): ids 2-5 use curve_x87 (..\src\particles_core.h) for the caller's precision, PC24 or PC53,
// in shadow AND replace (shadow counts PC53 as DIFF too). Replace of ids 2-5 runs the exe when the x87/SSE mode is
// anything else (X87Mode, logged once per id).
// REGISTERS (b15b16_regs 08/12, crash 22:32 DLL B07CA2B6 at 0xB00162): every hook is a naked entry (BSPSH_ENTRY in
// ..\..\b16_camera\hook\shadow_env.h); the game gets exactly the EAX/ECX/EDX/XMM0-7/ST0/ESP the exe function leaves
// (shadow: captured from the exe call; replace: computed per id, table above R_frame).
//   report_s=10
//   every=1             ; compare 1 call in N; every_<id>=N overrides one ID
// Same method as ..\..\b16_camera\hook\camshadow.cpp (shared ShadowEnv in b16_camera\hook\shadow_env.h): fnstcw on every
// call, port first on a write log, exe through the trampoline, byte + return compare, DIFF only for PC24.
//   id 1 0xB06A90 frame index: 4-byte cmp + je rel8 -> the trampoline re-encodes je as 0F 84 rel32 to 0xB06AB9.
//   id 2-5 track integral/value: no write, return st0 compared by bits.
//   id 6 0xB0C8B0 update animation frame: the disabled path (def+4Ch == 0) returns WITHOUT an x87 result -> a naked entry
//        sends it straight to the trampoline (counted "disabled"). Enabled path: the port calls the CRT x87 remainder
//        0xBF857A for real (pure, same as Codex's Game32Env thunk); the RNG 0xBD2FC0 is never called by the port: such a
//        case is not compared and counted "child" (the RNG state belongs to the exe call). Writes p+30h, p+38h compared.
// Not shadowed: 7 = 0x419510 (camshadow id 5 hooks it once), 20 ParticleSprite_EmitQuad 0xB09510 / 21 ParticleAxial_EmitQuad
// 0xB06B10 (call 0xBF85B0, 0xBF7420, 0xB6FCB0, 0x4142E0, 0xB6DB70, 0x4B62E0 and append quads to engine stream buffers),
// 22 NativeParticleModel_BuildFrameGeometry 0xAF63A0 (locks, buffer acquire vcalls, SEH frame, emitter loop in 0xAF5E90).
// CHUA THU trong game.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>
#include "ultra.h"

#pragma warning(disable : 4702)   // Codex's curve<Fn> uses if constexpr returns: "unreachable code" per instantiation under /W4
#define guns b15fx_guns
#include "../src/particles_game32.cpp"
#include "../../camera/hook/shadow_env.h"

namespace ultra::fxshadow {
namespace {
using namespace bspshadow;
using u32 = uint32_t;
using Env = ShadowEnv<guns::Game32Env, guns::CallRet>;
static_assert(sizeof(void*) == 4, "fxshadow hooks exe code: 32-bit DLL only");

void* g_orig[kMaxId];

// ---- shadow bodies (b15b16_regs 08/12): body(Frame*) behind a naked BSPSH_ENTRY thunk (shadow_env.h). The exe original
// runs through CallExe with the caller's registers; the game gets the EAX/ECX/EDX/XMM/ST0 the exe left (crash 22:32:
// 0xB00141 -> 0xAFFD20 kept EAX + EDX, the old C++ __fastcall wrapper clobbered them).
// Not sampled, or x87 stack too deep for the port: exe only, same registers.
#define FX_EXE_ONLY(ID, NARGS, FPU)                                                                              \
    int pc;                                                                                                      \
    if (!Begin(ID, pc) || !X87Room(ID)) { CallExe(f, g_orig[ID], NARGS, FPU); return; }

// ---- 1 frame index: thiscall(self, frame) RET 4 -> eax, reads +50h +54h +62h
void __cdecl S_frame(Frame* f) {
    FX_EXE_ONLY(1, 1, 0)
    const u32 self = f->ecx, frame = f->a[0];
    Snap sn{{self, frame}, 2};
    Take(sn, self + 0x50, 5);
    Env e;
    u32 c = 0;
    auto run = [&] { c = guns::frame_index(e, self, frame); };
    const bool ran = RunPort(run);
    CallExe(f, g_orig[1], 1, 0);
    Done(1, pc, e, ran, sn, false, f->eax, c);
}

// ---- DIFF log inputs (read only on a difference: id 2-6 never write the definition, the track or its keys)
// The key the track function used: the same walk as the port (first key with t <= end at +4).
inline void TakeKey(Snap& s, u32 track, float t, u32 stride) {
    u32 k = 0;
    __try {
        k = *reinterpret_cast<const u32*>(track + 4);
        for (int i = 0; i < 4096 && t > *reinterpret_cast<const float*>(k + 4); ++i) k += stride;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return; }
    TakeMore(s, k, int(stride / 4));
}
// id 6: definition +4Ch..+67h, its track object (+4 constant / key pointer, +Ah type) and the key used.
inline void TakeAnim(Snap& s, u32 p) {
    __try {
        const u32 def = *reinterpret_cast<const u32*>(p + 0x64);
        TakeMore(s, def + 0x4c, 7);
        const u32 c = *reinterpret_cast<const u32*>(def + 0x5c);
        TakeMore(s, c, 4);
        const uint16_t type = *reinterpret_cast<const uint16_t*>(c + 10);
        if (!type) return;
        float t = *reinterpret_cast<const float*>(p + 0x40) * 100.0f / *reinterpret_cast<const float*>(p + 0x44);
        if (t > 100.0f) t = 100.0f;
        TakeKey(s, c, t, type == 1 ? 20u : 28u);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

// ---- 2..5 tracks: thiscall(track, t) RET 4 -> st0
#define SHADOW_CURVE(ID)                                                                                         \
    void __cdecl S_curve##ID(Frame* f) {                                                                         \
        FX_EXE_ONLY(ID, 1, 1)                                                                                    \
        const u32 self = f->ecx; const float t = ArgF(f, 0);                                                     \
        Snap sn{{self, f->a[0]}, 2}; Take(sn, self, 4);                                                          \
        Env e; float c = 0;                                                                                      \
        auto run = [&] { c = pc == 2 ? guns::curve_x87<ID, true>(e, self, t) : guns::curve_x87<ID, false>(e, self, t); }; \
        const bool ran = RunPort(run);                                                                           \
        CallExe(f, g_orig[ID], 1, 1);                                                                            \
        Done(ID, pc, e, ran, sn, true, Bits(St0F(f)), Bits(c),                                                   \
             [&](Snap& s) { TakeKey(s, self, t, ID == 3 || ID == 5 ? 28u : 20u); });                             \
    }
SHADOW_CURVE(2)
SHADOW_CURVE(3)
SHADOW_CURVE(4)
SHADOW_CURVE(5)

// ---- 6 update animation frame: thiscall(p) -> st0 on the enabled path only (the disabled path never reaches this body)
void __cdecl S_adv(Frame* f) {
    FX_EXE_ONLY(6, 0, 1)
    const u32 p = f->ecx;
    Snap sn{{p}, 1};
    Take(sn, p + 0x30, 6);
    Env e;
    float c = 0;
    auto run = [&] { c = guns::advance_frame(e, p); };
    const bool ran = RunPort(run);
    CallExe(f, g_orig[6], 0, 1);
    Done(6, pc, e, ran, sn, true, Bits(St0F(f)), Bits(c), [&](Snap& s) { TakeAnim(s, p); });
}

BSPSH_ENTRY(E_frame, S_frame, 4, BSPSH_NOFLD)
BSPSH_ENTRY(E_curve2, S_curve2, 4, BSPSH_FLD)
BSPSH_ENTRY(E_curve3, S_curve3, 4, BSPSH_FLD)
BSPSH_ENTRY(E_curve4, S_curve4, 4, BSPSH_FLD)
BSPSH_ENTRY(E_curve5, S_curve5, 4, BSPSH_FLD)
BSPSH_ENTRY(E_adv, S_adv, 0, BSPSH_FLD)

// id 6 entry: the disabled path (def+4Ch == 0) leaves no x87 result and only writes ECX (= [p+64h]) -> straight to the
// trampoline with every register as the caller had it (EAX is pushed/popped around the test: the old entry clobbered it).
volatile long* g_disabled6 = &g_st[6].disabled;
__declspec(naked) void W_adv_entry() {
    __asm {
        push eax
        mov eax, [ecx + 64h]
        cmp byte ptr [eax + 4Ch], 0
        jne enabled
        mov eax, g_disabled6
        lock inc dword ptr [eax]
        pop eax
        jmp dword ptr [g_orig + 6 * 4]
    enabled:
        pop eax
        jmp E_adv
    }
}

// ---- replace bodies: id 1 = Codex's thunk (..\src\particles_game32.cpp), ids 2-5 = curve_x87; the other registers are
// set to what
// the exe function leaves, read off its disassembly (bsp_vanilla.exe = installed exe, ..\..\b16_camera\tools\regflow.py):
//   1 0xB06A90  eax = result. byte[+62h] != 0: n = [+54h]-[+50h]+1; n > 0: ecx = [+50h], edx = (frame-[+50h]) % n (idiv);
//               n <= 0: ecx, edx kept. byte[+62h] == 0: edx = [+50h]; frame >= [+50h] (signed): ecx = [+54h], else kept.
//   2/3 0xAFFD20 / 0xAFFCB0  ecx = key found (k = [self+4]; while t > [k+4]: k += 20 / 28); eax, edx kept.
//   4/5 0xAFFA70 / 0xAFFAE0  ecx = same key; AH = lahf after fucompi(key start, t): 02 + ZF 40 + PF 04 + CF 01
//               (unordered 47, equal 42, start < t 03, else 02); AL, upper EAX and EDX kept.
//   No xmm written by 1-5. ST0 = float result (the exe loads it with fld dword).
//   6 0xB0C8B0 REFUSED: calls the CRT remainder 0xBF857A and the RNG 0xBD2FC0 (EAX/ECX/EDX left by CRT code), and Codex's
//               naked thunk clobbers EAX on the disabled path. Not computable without running the exe.
void __cdecl R_frame(Frame* f) {
    const u32 self = f->ecx, frame = f->a[0];
    const u32 lo = *reinterpret_cast<const u32*>(self + 0x50), hi = *reinterpret_cast<const u32*>(self + 0x54);
    if (*reinterpret_cast<const uint8_t*>(self + 0x62) != 0) {
        const int32_t n = int32_t(hi - lo + 1u);
        if (n > 0) {
            f->ecx = lo;
            f->edx = u32(int32_t(frame - lo) % n);
        }
    } else {
        f->edx = lo;
        if (!(int32_t(frame) < int32_t(lo))) f->ecx = hi;
    }
    f->eax = particle_b06a90(self, 0, frame);
}
u32 KeyAt(u32 self, float t, u32 stride) {
    u32 k = *reinterpret_cast<const u32*>(self + 4);
    while (t > *reinterpret_cast<const float*>(k + 4)) k += stride;
    return k;
}
template <int ID>
void R_curve(Frame* f) {
    const int mode = X87Mode();
    if (mode < 0) {   // review_b15b16_regs: unreproducible x87/SSE mode -> the exe original with the caller's registers
        if (_InterlockedIncrement(&g_st[ID].exeMode) == 1)
            Log("fxshadow: replace id %d runs the exe: x87/SSE mode is not PC24/PC53 round-to-nearest", ID);
        CallExe(f, g_orig[ID], 1, 1);
        return;
    }
    const u32 self = f->ecx;
    const float t = ArgF(f, 0);
    const u32 k = KeyAt(self, t, ID == 3 || ID == 5 ? 28u : 20u);
    if constexpr (ID == 4 || ID == 5) {
        const float s = *reinterpret_cast<const float*>(k);
        const u32 ah = (s != s || t != t) ? 0x47u : s == t ? 0x42u : s < t ? 0x03u : 0x02u;
        f->eax = (f->eax & 0xFFFF00FFu) | (ah << 8);
    }
    guns::Game32Env e;
    const float r = mode == 2 ? guns::curve_x87<ID, true>(e, self, t) : guns::curve_x87<ID, false>(e, self, t);
    f->ecx = k;
    SetSt0(f, r);
}
BSPSH_ENTRY(RE_frame, R_frame, 4, BSPSH_NOFLD)
void __cdecl R_curve2(Frame* f) { R_curve<2>(f); }   // inline asm cannot call a template instance
void __cdecl R_curve3(Frame* f) { R_curve<3>(f); }
void __cdecl R_curve4(Frame* f) { R_curve<4>(f); }
void __cdecl R_curve5(Frame* f) { R_curve<5>(f); }
BSPSH_ENTRY(RE_curve2, R_curve2, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve3, R_curve3, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve4, R_curve4, 4, BSPSH_FLD)
BSPSH_ENTRY(RE_curve5, R_curve5, 4, BSPSH_FLD)

struct Site {
    int id;
    uintptr_t addr;
    uint8_t n;
    uint8_t orig[8];
    const void* wrap;    // shadow entry (naked)
    const void* thunk;   // replace entry (naked, around Codex's thunk); nullptr = replace refused for this id
    const char* name;
};
// prologue bytes checked against bsp_vanilla.exe + installed exe (..\..\b16_camera\tools\check_prologue.py, 08/12)
const Site kSites[] = {
    {1, 0xB06A90, 6, {0x80, 0x79, 0x62, 0x00, 0x74, 0x23}, (const void*)&E_frame, (const void*)&RE_frame, "Particle_FrameIndex"},
    {2, 0xAFFD20, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&E_curve2, (const void*)&RE_curve2, "Track_LinearIntegral"},
    {3, 0xAFFCB0, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&E_curve3, (const void*)&RE_curve3, "Track_CubicIntegral"},
    {4, 0xAFFA70, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&E_curve4, (const void*)&RE_curve4, "Track_LinearValue"},
    {5, 0xAFFAE0, 7, {0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04}, (const void*)&E_curve5, (const void*)&RE_curve5, "Track_CubicValue"},
    {6, 0xB0C8B0, 6, {0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1}, (const void*)&W_adv_entry, nullptr, "Particle_UpdateAnimFrame"},
};

// id 1: cmp byte [ecx+62h],0 (4 bytes) + je rel8 -> B06AB9. Trampoline: cmp / 0F 84 rel32 -> B06AB9 / E9 rel32 -> B06A96.
void* Trampoline1() {
    static const uint8_t cmp[4] = {0x80, 0x79, 0x62, 0x00};
    uint8_t* t = static_cast<uint8_t*>(Trampoline(0xB06A96, cmp, 4));   // cmp + jmp B06A96 (je goes in between below)
    if (!t) return nullptr;
    const uintptr_t b = reinterpret_cast<uintptr_t>(t);
    t[4] = 0x0F;
    t[5] = 0x84;
    const int32_t je = int32_t(0xB06AB9 - (b + 10));
    memcpy(t + 6, &je, 4);
    t[10] = 0xE9;
    const int32_t jb = int32_t(0xB06A96 - (b + 15));
    memcpy(t + 11, &jb, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

const char* Why(int id) {
    switch (id) {
    case 7: return "0x419510 Vec3_Normalize is hooked once by [camshadow] id 5";
    case 20: return "ParticleSprite_EmitQuad 0xB09510 appends quads through children with side effects";
    case 21: return "ParticleAxial_EmitQuad 0xB06B10 appends quads through children with side effects";
    case 22: return "NativeParticleModel_BuildFrameGeometry 0xAF63A0 locks + acquires engine buffers";
    default: return "no B15 function with this dispatch ID";
    }
}
}  // namespace

void Install() {
    g_tag = "FXSHADOW";
    char sm[32] = {}, rm[32] = {};
    IniString("fxshadow", "shadow_mask", "7E", sm, sizeof sm);
    IniString("fxshadow", "replace_mask", "0", rm, sizeof rm);
    const unsigned long shadow = strtoul(sm, nullptr, 16), replace = strtoul(rm, nullptr, 16);
    g_reportS = IniInt("fxshadow", "report_s", 10);
    if (g_reportS < 1) g_reportS = 1;
    const int every = IniInt("fxshadow", "every", 1);
    unsigned long known = 0;
    for (const Site& s : kSites) known |= 1ul << s.id;
    for (int id = 0; id < kMaxId; ++id)
        if (((shadow | replace) >> id & 1ul) && !(known >> id & 1ul)) Log("fxshadow: id %d skipped: %s", id, Why(id));
    int a = 0, r = 0, bad = 0;
    for (const Site& s : kSites) {
        const bool rep = (replace >> s.id) & 1ul, sh = (shadow >> s.id) & 1ul;
        if (!rep && !sh) continue;
        char key[16], name[80];
        wsprintfA(key, "every_%d", s.id);
        g_st[s.id].name = s.name;
        g_st[s.id].every = IniInt("fxshadow", key, every);
        g_st[s.id].pc53 = s.id >= 2 && s.id <= 5;   // curve_x87 has a PC53 core: PC53 calls are scored like PC24
        if (rep && !s.thunk) {
            Log("fxshadow: replace refused for id %d %s: the registers the exe leaves are not computable (CRT/RNG children)%s",
                s.id, s.name, sh ? " - shadow instead" : "");
            ++bad;
            if (!sh) continue;
        }
        if (memcmp(reinterpret_cast<const void*>(s.addr), s.orig, s.n) != 0) {
            Log("fxshadow: id %d %s: bytes at %08X are not the original - skipped", s.id, s.name, unsigned(s.addr));
            ++bad;
            continue;
        }
        void* t = s.id == 1 ? Trampoline1() : Trampoline(s.addr, s.orig, s.n);
        if (!t) { Log("fxshadow: trampoline alloc failed for id %d", s.id); ++bad; continue; }
        g_orig[s.id] = t;
        if (rep && s.thunk) {   // the trampoline stays for the X87Mode fallback
            wsprintfA(name, "fxshadow replace id %d %s", s.id, s.name);
            if (HookJmp(name, s.addr, s.orig, s.n, s.thunk)) ++r;
            else { g_orig[s.id] = nullptr; ++bad; }
            continue;
        }
        wsprintfA(name, "fxshadow id %d %s", s.id, s.name);
        if (HookJmpCounted(name, s.addr, s.orig, s.n, s.wrap, &g_st[s.id].seq)) ++a;
        else { g_orig[s.id] = nullptr; ++bad; }
    }
    if (a) CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("fxshadow: B15 shadow %d site(s), replace %d, failed %d (shadow_mask %s, replace_mask %s, every %d, report %d s)", a, r, bad,
        sm, rm, every, g_reportS);
}
}  // namespace ultra::fxshadow
