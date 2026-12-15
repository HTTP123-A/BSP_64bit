// [ballistic] REPLACE mode (claude2 replace_phys, 09/12/2026), built ON the shadow of bal_shadow.cpp (shadow_phys_new):
// this TU includes bal_shadow.cpp unchanged (its Install renamed by a macro) and REPLACES it in CMakeLists (one TU, not
// both). replace=0 (default): exactly the shadow of bal_shadow.cpp.
//   bsp_ultra.ini
//   [ballistic]
//   enabled=0          ; 1 = install (main.cpp)
//   replace=0          ; 1 = the C++ port does bullet / bomb / torpedo / sweep, the exe function body does not run
//   check_every=64     ; replace=1: call 1, N+1, 2N+1 ... of each function runs the shadow (exe + port on copies, compared)
//   fallback=1         ; a checked call with a difference -> that function runs the exe for the rest of the process
//   bullet=1 bomb=1 torpedo=1 sweep=1 report_s=60 every_*   (as in bal_shadow.cpp; replace=1 forces every_* = 1)
// Replace: bal::Mem identity (game memory written by the port: what the exe writes), host = LIVE exe calls:
//   exe functions in exe order with the exe's ECX / EDX / stack args (CallGuest / CallGuestF; RNG 0xBD2F10 drawn once, as
//   the exe draws it), vcalls through the vtable in memory, fsin / fcos instructions, asin 0x42CF10 and CRT atan2 at the
//   thread's CW. Pointer args to locals of the port are real (x86): the callee writes them, the port reads them back
//   (0x84B4B0 [ecx] 16 B, 0x78D1B0 [arg0] 12 B, 0x98B370 [arg2] 16 B), 0x4704B0 frees the port's local hit record list.
//   0x84C430 called from a bullet / bomb tick goes through its entry (this hook: replace / check / exe again).
//   bullet  0x6E6490 bullet_tick_6e6490      rec +178h v, +1C4h flight time (+ what the children write)
//   bomb    0x6E1300 bomb_tick_6e1300        rec (te +2Ch delay, +78h arm), v, matrix, flight time, shot grace (+ torpedo)
//   torpedo 0x857480 torpedo_swim_857480     rec +74h matrix, v, +46Ch heading, +488h run time, +510h..+518h target scan
//   sweep   0x84C430 sweep_84c430            unit +C18h, EAX = the exe's return value (callers read it)
// Preconditions (else the exe runs, counted "precondition"): the x87 room of the shadow (X87Ok); bomb: vt[1A4h] is the
// stock 0x6E2800 (another one would be called with out pointers the port does not model); no shadow check of an outer
// ballistic function recording on this thread (replace_phys_fix: a torpedo / sweep inside a checked bomb / bullet runs the
// exe, so the check records its child calls).
// Registers: BSPSH_ENTRY naked thunks; sweep returns EAX, the others are void and give back the caller's EAX/ECX/EDX/XMM
// (callers 0x6E657F / 0x6E145B / 0x70C89B / 0x70C387 / 0x6FECB9 / 0x6FFB6F / 0x701509 / 0x6E145B read nothing else after
// the call: callsite_regs.txt / callsite_regs_xmm.txt; torpedo only through vtables).
// CHUA THU trong game. Offline: MOD\agents\claude2\replace_phys\tools\replace_phys_selftest.cpp.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#define Install InstallShadowOnly_   // bal_shadow.cpp's Install (shadow hooks + report thread), called by Install below
#include "bal_shadow.cpp"
#undef Install
#include "../../anim/adapter32/replace_gate.h"
#include "../../weapon64/weapon64_hooks.h"
// clean flight code (modules\weapon64, world_projectiles): set by dll\features\weapon64.cpp at the start; nullptr = the bodies of this file
extern "C" const Weapon64Hooks* volatile weapon64_flight_hooks = nullptr;

namespace ultra::ballistic {
// logic-64 REMOTE64 P4 (09/12): [remote64] bal=1 (adapter32\lg_remote_guns.cpp) sets this. Called where the C++ port
// would run (replace path, after RGate and the preconditions): true = the 64-bit worker ran this call (game memory
// written, exe calls made), false = run the port here as before. fn 0x101 bullet / 0x102 bomb; pc 0 = PC24, 2 = PC53.
using Bal64Fn = bool (*)(uint32_t fn, uint32_t rec, uint32_t stepBits, int32_t worldMode, uint32_t ocean, int g130, int g13c, int pc);
Bal64Fn g_bal64 = nullptr;
namespace {
using bsprep::RepFn;

bool g_replace;
RepFn g_rep[F_N] = {{"bullet"}, {"bomb"}, {"torpedo"}, {"sweep"}};

#include "bal_live.h"   // kLiveHost: the calls of the port go to the running game
template <class B>
void Check(int fn, Frame* f, B body) {
    FnStat& s = g_st[fn];
    const long d0 = s.diff, c0 = s.cmp;
    body(f);
    bsprep::Checked(kTag, g_rep[fn], s.cmp != c0, s.diff != d0);
}
// gate of every replaced entry: true = the port runs now (pc set); false = done (exe or check ran)
template <class B>
bool RGate(int fn, Frame* f, int nargs, B body, int& pc) {
    RepFn& r = g_rep[fn];
    // replace_phys_fix (09/12): a shadow check of an outer ballistic function is recording its exe on this thread
    // (bsprec::t_active): this call is a child of that exe (bomb vt[1A0h] -> torpedo 0x857480, bullet / bomb call site ->
    // sweep 0x84C430). The port's child calls (CallGuest) would bypass the exe call sites, the outer check would miss them
    // (game 09/12 04:55: "bomb DIFF ... torp=1 ... call #0: port 0078CF20, exe 0084C430"): run the exe, counted "precondition".
    if (bsprec::t_active) { bsprep::Pre(r); CallExe(f, g_orig[fn], nargs, 0); return false; }
    pc = bspshadow::PcClass();
    switch (bsprep::Choose(r, pc)) {
    case bsprep::PATH_EXE: CallExe(f, g_orig[fn], nargs, 0); return false;
    case bsprep::PATH_CHECK: Check(fn, f, body); return false;
    default: break;
    }
    if (!X87Ok(fn)) { bsprep::Pre(r); CallExe(f, g_orig[fn], nargs, 0); return false; }
    return true;
}

// the clean code before / after the body of this file: true = it has done the work
inline bool Clean(u32 what, u32 e, u32 step, bool after) { const Weapon64Hooks* const h = weapon64_flight_hooks; return h && h->flight && h->flight(what, e, BF(step), after); }

// ------------------------------------------------------------------ entries (replace=1)
void __cdecl BulletRBody(Frame* f) {
    int pc;
    if (!RGate(F_BULLET, f, 1, &BulletBody, pc)) return;
    const bal::Mem m{nullptr, 0};
    const bal::Host H{&kLiveHost};
    const u32 rec = f->ecx - 0x244;
    if (g_bal64 && g_bal64(0x101, rec, f->a[0], WorldMode(), 0, 0, 0, pc)) { bsprep::Done(g_rep[F_BULLET], pc); return; }
    if (Clean(0, rec, f->a[0], false)) { bsprep::Done(g_rep[F_BULLET], pc); return; }
    if (pc == 2) bal::bullet_tick_6e6490<double>(m, H, rec, BF(f->a[0]), WorldMode());
    else bal::bullet_tick_6e6490<bal::F24>(m, H, rec, BF(f->a[0]), WorldMode());
    Clean(0, rec, f->a[0], true);
    bsprep::Done(g_rep[F_BULLET], pc);
}
BSPSH_ENTRY(BulletREntry, BulletRBody, 4, BSPSH_NOFLD)

void __cdecl BombRBody(Frame* f) {
    int pc;
    if (!RGate(F_BOMB, f, 1, &BombBody, pc)) return;
    const u32 rec = f->ecx - 0x3E4;
    if (Rd32(Rd32(rec) + 0x1A4) != 0x6E2800) {   // vt[1A4h] not the stock one: the exe runs
        bsprep::Pre(g_rep[F_BOMB]);
        CallExe(f, g_orig[F_BOMB], 1, 0);
        return;
    }
    const bal::Mem m{nullptr, 0};
    const bal::Host H{&kLiveHost};
    const float step = BF(f->a[0]);
    const int32_t wm = WorldMode();
    const u32 oc = Ocean();
    const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    if (g_bal64 && Rd32(Rd32(rec) + 0x19C) != kTorp && Rd32(Rd32(rec) + 0x1A0) != kTorp &&   // torpedo: game side only
        g_bal64(0x102, rec, f->a[0], wm, oc, g130, g13c, pc)) { bsprep::Done(g_rep[F_BOMB], pc); return; }
    if (Clean(1, rec, f->a[0], false)) { bsprep::Done(g_rep[F_BOMB], pc); return; }
    if (pc == 2) bal::bomb_tick_6e1300<double>(m, H, rec, step, wm, oc, g130, g13c);
    else bal::bomb_tick_6e1300<bal::F24>(m, H, rec, step, wm, oc, g130, g13c);
    Clean(1, rec, f->a[0], true);
    bsprep::Done(g_rep[F_BOMB], pc);
}
BSPSH_ENTRY(BombREntry, BombRBody, 4, BSPSH_NOFLD)

void __cdecl TorpRBody(Frame* f) {
    int pc;
    if (!RGate(F_TORP, f, 1, &TorpBody, pc)) return;
    const bal::Mem m{nullptr, 0};
    const bal::Host H{&kLiveHost};
    const u32 oc = Ocean();
    const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    if (Clean(2, f->ecx, f->a[0], false)) { bsprep::Done(g_rep[F_TORP], pc); return; }
    if (pc == 2) bal::torpedo_swim_857480<double>(m, H, f->ecx, BF(f->a[0]), oc, g130, g13c);
    else bal::torpedo_swim_857480<bal::F24>(m, H, f->ecx, BF(f->a[0]), oc, g130, g13c);
    Clean(2, f->ecx, f->a[0], true);
    bsprep::Done(g_rep[F_TORP], pc);
}
BSPSH_ENTRY(TorpREntry, TorpRBody, 4, BSPSH_NOFLD)

void __cdecl SweepRBody(Frame* f) {
    int pc;
    if (!RGate(F_SWEEP, f, 11, &SweepBody, pc)) return;
    const u32* a = &f->ret + 1;                  // 11 stack args (Frame::a holds 8; the rest follow on the caller's stack)
    if (const Weapon64Hooks* const h = weapon64_flight_hooks; h && h->hitTest && h->hitTest(uint8_t(f->ecx), uint8_t(f->edx), reinterpret_cast<const unsigned*>(a), reinterpret_cast<unsigned*>(&f->eax))) { bsprep::Done(g_rep[F_SWEEP], pc); return; }
    float st[3], en[3];
    memcpy(st, a, 12);
    memcpy(en, a + 3, 12);
    const bal::Mem m{nullptr, 0};
    const bal::Host H{&kLiveHost};
    const int32_t wm = WorldMode();
    const u32 oc = Ocean();
    f->eax = pc == 2 ? bal::sweep_84c430<double>(m, H, uint8_t(f->ecx), f->edx, st, en, a[6], a[7], a[8], a[9], wm, oc)
                     : bal::sweep_84c430<bal::F24>(m, H, uint8_t(f->ecx), f->edx, st, en, a[6], a[7], a[8], a[9], wm, oc);
    bsprep::Done(g_rep[F_SWEEP], pc);
}
BSPSH_ENTRY(SweepREntry, SweepRBody, 44, BSPSH_NOFLD)

int g_repReportS = 60;
DWORD WINAPI RepReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_repReportS) * 1000u);
        for (const RepFn& r : g_rep) if (r.seq || r.exe || r.other || r.pre) bsprep::LogRep(kTag, r);
    }
}
template<int Id> bool ReadReplacementCalls(unsigned long long& n) {
    const RepFn& r = g_rep[Id];
    n = static_cast<unsigned long long>(static_cast<unsigned long>(r.seq)) + static_cast<unsigned long>(r.exe) + static_cast<unsigned long>(r.other);
    return true;
}
void __cdecl RepAtExit() { for (const RepFn& r : g_rep) if (r.seq || r.exe || r.other || r.pre) bsprep::LogRep(kTag, r); }
}  // namespace

void Install() {
    g_replace = IniInt("ballistic", "replace", 0) != 0;
    InstallShadowOnly_();   // shadow hooks (entries, call-site recorders) + its report thread; the checks use them
    if (!g_replace) return;
    const long every = IniInt("ballistic", "check_every", 64);
    bsprep::g_fallback = IniInt("ballistic", "fallback", 1) != 0;
    g_repReportS = g_reportS;
    for (int i = 0; i < F_N; ++i) { g_rep[i].every = every < 0 ? 0 : every; g_st[i].every = 1; }   // a check always compares
    const bool b = IniInt("ballistic", "bullet", 1) && g_orig[F_BULLET] &&
                   bsprep::Repoint("ballistic replace bullet", kBullet, reinterpret_cast<const void*>(&BulletEntry), reinterpret_cast<const void*>(&BulletREntry));
    const bool m = IniInt("ballistic", "bomb", 1) && g_orig[F_BOMB] &&
                   bsprep::Repoint("ballistic replace bomb", kBomb, reinterpret_cast<const void*>(&BombEntry), reinterpret_cast<const void*>(&BombREntry));
    const bool t = IniInt("ballistic", "torpedo", 1) && g_orig[F_TORP] &&
                   bsprep::Repoint("ballistic replace torpedo", kTorp, reinterpret_cast<const void*>(&TorpEntry), reinterpret_cast<const void*>(&TorpREntry));
    const bool s = IniInt("ballistic", "sweep", 1) && g_orig[F_SWEEP] &&
                   bsprep::Repoint("ballistic replace sweep", kSweep, reinterpret_cast<const void*>(&SweepEntry), reinterpret_cast<const void*>(&SweepREntry));
    if (b) RegisterCalls("ballistic", kBullet, g_rep[F_BULLET].name, nullptr, &ReadReplacementCalls<F_BULLET>);
    if (m) RegisterCalls("ballistic", kBomb, g_rep[F_BOMB].name, nullptr, &ReadReplacementCalls<F_BOMB>);
    if (t) RegisterCalls("ballistic", kTorp, g_rep[F_TORP].name, nullptr, &ReadReplacementCalls<F_TORP>);
    if (s) RegisterCalls("ballistic", kSweep, g_rep[F_SWEEP].name, nullptr, &ReadReplacementCalls<F_SWEEP>);
    if (b || m || t || s) { CloseHandle(CreateThread(nullptr, 0, &RepReportThread, nullptr, 0, nullptr)); atexit(&RepAtExit); }
    Log("ballistic: REPLACE on: bullet %s, bomb %s, torpedo %s, sweep %s (C++ result used; shadow check every %ld calls, fallback %d; PC24/PC53, other CW -> exe)",
        b ? "replaced" : "OFF", m ? "replaced" : "OFF", t ? "replaced" : "OFF", s ? "replaced" : "OFF", every, int(bsprep::g_fallback));
}
}  // namespace ultra::ballistic
