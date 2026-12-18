// [ballistic] (claude2 shadow_phys_new, 09/12/2026): in-game SHADOW of the bullet_step port (..\src\bal_core.h, bit-exact
// in Unicorn at PC24 and PC53, job bullet_step). One TU, header-only core. The game always uses the exe result.
//   bsp_ultra.ini
//   [ballistic]
//   enabled=0       ; 1 = install (main.cpp)
//   mode=shadow     ; only shadow
//   bullet=1 bomb=1 torpedo=1 sweep=1
//   every_bullet=8 every_bomb=2 every_torpedo=1 every_sweep=4
//   report_s=60     ; "ballistic <fn>: N calls, D differences, S skipped, pc53 K, other cw O (...)" every report_s
// Functions (entry jmp + trampoline, register-exact BSPSH_ENTRY; the copied prologues have no relative operand):
//   bullet  0x6E6490 tick (this = rec+244h, RET 4)        port bullet_tick_6e6490 on a copy of rec [0, 248h)
//   bomb    0x6E1300 tick (this = rec+3E4h, RET 4)        port bomb_tick_6e1300 (+0x6E6900, + torpedo 0x857480 when the
//                                                          vt[1A0h] is it) on a copy of rec [0, 460h) / [0, 520h) torpedo
//   torpedo 0x857480 swim (this = rec, RET 4)             port torpedo_swim_857480 (+0x856BB0, 0x521370) on rec [0, 520h)
//   sweep   0x84C430 (CL, EDX, 11 args, RET 2Ch, EAX)     port sweep_84c430 (= 0x84BF00 + 0x84B380 inside) on copies of
//                                                          the shooter unit [5Ch, 64h) and [900h, C1Ch)
// Child calls of the function bodies are recorded at their call sites (..\..\anim\adapter32\shadow_rec.h) and replayed:
//   RNG 0xBD2F10 in the sweep (0x84C19F) is NOT called again: the port gets the value the exe drew (RNG order kept).
//   fsin / fcos (instructions), asin 0x42CF10 and CRT atan2 0xBF701A run for real at the thread's x87 CW.
//   getter vcalls (+2Ch, +30h, +38h, +54h, +5Ch, +B0h) run for real; setters +24h / +28h are not called (nothing after
//   them reads their effect); 0x4704B0 (frees the exe's local hit record) is not called; any other vcall (unknown
//   velocity function, vt[1A4h] not 0x6E2800) skips the case (counted "vcall").
// [b3] (MOD\migrate\flight\b3_rest\adapter\lg_b3.cpp) shadows 0x84BF00 only for the call from the plane sweep 0x7C0910
// (site 0x7C0C0F, entry hook at 0x84BF00); this file hooks 0x84C430 (bullet / bomb sweeps) and records call sites INSIDE
// 0x84BF00 / 0x84B380, so no call is shadowed twice and the two can be on together. logic-64 [prof] hooks the same four
// entries (lg_prof.cpp): only one of the two gets each entry (HookJmp checks the bytes, the second one logs and skips).
// x87: fnstcw per call: PC24 -> F24 core, PC53 -> double core, other CW -> exe only ("other cw"). CHUA THU trong game.
// replace_phys_fix (09/12/2026): the shot getter vt+2Ch ("in the water") is read before the exe runs and the replay answers
// it with that value (WaterBefore): the sweep inside the exe can change it (water entry / exit).
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#include "../src/bal_core.h"
#include "../../anim/adapter32/shadow_rec.h"

namespace bsprec {
namespace {
enum { K_BULLET = 0, K_BOMB = 1, K_TORP = 2, K_SWEEP = 3 };
constexpr uint32_t B = 1u << K_BULLET, M = 1u << K_BOMB, T = 1u << K_TORP, S = 1u << K_SWEEP;
// site, target, push, nargs, fpu, out (1 = [ecx], 2+i = [arg i]), nout, RET n, owners
const SiteDef kSites[] = {
    // 0x6E6490 bullet tick
    {0x6E652D, 0x414DB0, 0, 0, 0, 0, 0, 0, B, "bullet refresh"},
    {0x6E657F, 0x84C430, 11, 11, 0, 0, 0, 44, B, "bullet sweep"},
    {0x6E659F, 0x696350, 1, 1, 0, 0, 0, 4, B, "bullet 0x696350"},
    {0x6E65A9, 0x926D90, 1, 1, 0, 0, 0, 4, B, "bullet 0x926D90"},
    // 0x6E1300 bomb tick + 0x6E6900
    {0x6E1407, 0x414DB0, 0, 0, 0, 0, 0, 0, M, "bomb refresh"},
    {0x6E145B, 0x84C430, 11, 11, 0, 0, 0, 44, M, "bomb sweep"},
    {0x6E14A9, 0x42D7E0, 0, 0, 0, 0, 0, 0, M, "bomb 0x42D7E0"},
    {0x6E14BA, 0x427EB0, 0, 0, 0, 0, 0, 0, M, "bomb 0x427EB0"},      // reads no arg (RET)
    {0x6E14C7, 0x84B6F0, 1, 1, 0, 0, 0, 4, M, "bomb 0x84B6F0"},      // arg0 = the dword pushed before 0x427EB0 (RET 4)
    {0x6E14D2, 0x696350, 1, 1, 0, 0, 0, 4, M, "bomb 0x696350"},
    {0x6E14DB, 0x926D90, 1, 1, 0, 0, 0, 4, M, "bomb 0x926D90"},
    {0x6E6930, 0x6952A0, 0, 0, 0, 0, 0, 0, M, "grace 0x6952A0"},
    // 0x857480 torpedo swim + 0x856BB0 steer (also inside a bomb tick whose vt[1A0h] is 0x857480)
    {0x8574C9, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "torp refresh"},
    {0x8576A4, 0x8E6430, 2, 2, 1, 0, 0, 8, M | T, "torp modifier 0Eh"},
    {0x856C1C, 0x6952A0, 0, 0, 0, 0, 0, 0, M | T, "steer unlink"},
    {0x856C31, 0x8053C0, 0, 0, 0, 0, 0, 0, M | T, "steer 0x8053C0"},
    {0x856C85, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 1"},
    {0x856C9B, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 2"},
    {0x856CDB, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 3"},
    {0x856CEB, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 4"},
    {0x856D4D, 0x6952A0, 0, 0, 0, 0, 0, 0, M | T, "steer unlink 2"},
    {0x856D59, 0x694A60, 0, 0, 0, 0, 0, 0, M | T, "steer link"},
    {0x856D8B, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 5"},
    {0x856DAF, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 6"},
    {0x856DC5, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 7"},
    {0x856E5F, 0x852820, 0, 0, 0, 0, 0, 0, M | T, "steer 0x852820"},
    {0x856F8E, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 8"},
    {0x856FA4, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 9"},
    {0x856FC6, 0x78CF20, 2, 2, 1, 0, 0, 8, M | T, "steer wave height"},
    {0x856FDA, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 10"},
    {0x85705C, 0x414DB0, 0, 0, 0, 0, 0, 0, M | T, "steer refresh 11"},
    {0x8570B8, 0x8E6430, 2, 2, 1, 0, 0, 8, M | T, "steer modifier 0Fh"},
    // 0x84BF00 sweep body (+ 0x84B380 water trace)
    {0x84C13F, 0x84B4B0, 0, 0, 0, 1, 16, 0, S, "sweep ground trace"},
    {0x84B3F8, 0x78CF20, 2, 2, 1, 0, 0, 8, S, "water trace height"},
    {0x84B485, 0x78D1B0, 7, 7, 0, 2, 12, 28, S, "water trace point"},
    {0x84C19F, 0xBD2F10, 2, 2, 1, 0, 0, 8, S, "sweep RNG"},
    {0x84C1AA, 0x428420, 1, 1, 0, 0, 0, 4, S, "sweep 0x428420"},
    {0x84C1C5, 0x42E630, 0, 0, 0, 0, 0, 0, S, "sweep 0x42E630"},
    {0x84C1D3, 0x98B370, 3, 3, 0, 4, 16, 12, S, "sweep grid query"},
    {0x84C2F2, 0x84AFD0, 1, 1, 0, 0, 0, 4, S, "sweep 0x84AFD0"},
    {0x84C314, 0x84BC60, 4, 4, 0, 0, 0, 16, S, "sweep hit 1"},
    {0x84C34B, 0x7BC4E0, 0, 0, 0, 0, 0, 0, S, "sweep 0x7BC4E0"},
    {0x84C3CF, 0x84BC60, 4, 4, 0, 0, 0, 16, S, "sweep hit 2"},
};
const SiteDef* SiteFor(u32 site) {
    for (const SiteDef& d : kSites) if (d.site == site) return &d;
    return nullptr;
}
}  // namespace
}  // namespace bsprec

namespace ultra::ballistic {
namespace {
using namespace bsprec;
using bspshadow::Frame;
using bspshadow::CallExe;

constexpr u32 kBullet = 0x6E6490, kBomb = 0x6E1300, kTorp = 0x857480, kSweep = 0x84C430;
const uint8_t kOrigBullet[5] = {0x53, 0x55, 0x56, 0x8B, 0xF1};              // push ebx/ebp/esi; mov esi,ecx
const uint8_t kOrigBomb[6] = {0x83, 0xEC, 0x0C, 0x0F, 0x57, 0xC9};          // sub esp,0Ch; xorps xmm1,xmm1
const uint8_t kOrigTorp[7] = {0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x6C};    // fld [esp+4]; sub esp,6Ch
const uint8_t kOrigSweep[6] = {0x81, 0xEC, 0xC4, 0x00, 0x00, 0x00};         // sub esp,0C4h
constexpr u32 kE188A8 = 0xE188A8, kE0C978 = 0xE0C978, kF88C30 = 0xF88C30;

const char* const kTag = "ballistic";
enum { F_BULLET, F_BOMB, F_TORP, F_SWEEP, F_N };
FnStat g_st[F_N] = {{"bullet"}, {"bomb"}, {"torpedo"}, {"sweep"}};
const void* g_orig[F_N];
int g_reportS = 60;

inline u32 FB(float f) { u32 b; memcpy(&b, &f, 4); return b; }
inline float BF(u32 b) { float f; memcpy(&f, &b, 4); return f; }
// x87 registers the caller may already use so that the EXE function still has the room it needs (measured offline with the
// selftest, x87 values left below the call: bullet / sweep fine with 3, bomb with 1 (2: overflow -> NaN -> CRT sqrt error
// path), torpedo with 0 (asin / atan2 use all 8)). Above that the exe result itself is the x87-overflow one: not shadowed.
const int kExeX87Room[F_N] = {3, 1, 0, 3};
inline bool X87Ok(int fn) {
    const int u = bspshadow::X87Used();
    return u <= bspshadow::kPortX87 && u <= kExeX87Room[fn];
}

// ------------------------------------------------------------------ replay host (BalHost)
struct Masks { u32 ecx, edx, args; };
// what the harness (bal_cases.py Spec) compares for each recorded child; pointers to locals of each side are not compared
Masks MasksFor(u32 id) {
    switch (id) {
    case 0x84C430: return {0xFF, 0xFF, 0x7FF};
    case 0x696350: case 0x84B6F0: case 0x6952A0: case 0x694A60: case 0x84BC60:
        return {~0u, ~0u, id == 0x84BC60 ? 0xDu : 0x1u};
    case 0x8E6430: return {0, 0, 0x3};
    case 0x84B4B0: return {0, 0, 0};
    case 0x78D1B0: return {~0u, 0, 0x7E};
    case 0x428420: return {0, 0, 0x1};
    case 0x42E630: return {0, 0, 0};
    case 0x98B370: return {~0u, 0, 0x2};
    case 0x84AFD0: return {~0u, 0, 0};
    default: return {~0u, 0, 0xFFF};           // 0x414DB0, 0x926D90, 0x42D7E0, 0x427EB0, 0x8053C0, 0x852820, 0x78CF20, 0xBD2F10, 0x7BC4E0
    }
}
// replace_phys_fix (09/12): the shot's vt+2Ch ("in the water": [shot+44h] != 0; MTorpedo 0x855F00 also pos.y against the
// run depth) is read BEFORE the exe runs. The exe calls it before anything changes it, but the sweep inside the exe can
// change it (hit 0x84BC60 type 2 / setter +28h: water entry, setter +24h: exit; the tick moves pos.y): a live call in the
// replay (after the exe) gave the new value, the port took the other branch (bomb: torpedo swim instead of the air step,
// "call #0: port 0078CF20, exe 0084C430"). The replay answers vt+2Ch on that object with the value before.
struct Water { u32 obj, val; };
Water WaterBefore(u32 shot, bool sweep) {
    if (shot < 0x10000) return {0, 0};
    const u32 fn = Rd32(Rd32(shot) + 0x2C);
    if (fn < 0x400000) return {0, 0};
    // sweep: the exe skips the getter for a zero-length segment; the MTorpedo getter refreshes a dirty pose (0x414DB0):
    // not called early then (the replay calls it live, as before)
    if (sweep && fn == 0x855F00 && Rd8(shot - 0x248) == 0) return {0, 0};
    return {shot, CallGuest(fn, shot, 0, nullptr, 0)};
}
// L 09/12 (guns-cpp diagnosis, B16C "ballistic sweep DIFF #1 … out unit+C18h exe 1 / C++ 0"): the sweep decrements
// [unit+C18h] when vt+38h on unit+72Ch is true; for planes that getter is 0x74E210 ([unit+900h] == 7, pure). The replay
// called it live after the exe, when [unit+900h] could already be 7 (the plane hitting water / ground), so it took the other
// branch. Like WaterBefore: read it before the exe and answer the replay's vt+38h on that object with the value before.
Water UnitStateBefore(u32 unit) {
    if (unit < 0x10000) return {0, 0};
    const u32 obj = unit + 0x72C, fn = Rd32(Rd32(obj) + 0x38);
    if (fn != 0x74E210) return {0, 0};   // only the known pure getter; other unit kinds stay live as before
    return {obj, CallGuest(fn, obj, 0, nullptr, 0)};
}
struct Replay { Ctx* c; u32 wObj, wVal; u32 uObj = 0, uVal = 0; };
bool LiveSlot(u32 slot) { return slot == 0x2C || slot == 0x30 || slot == 0x38 || slot == 0x54 || slot == 0x5C || slot == 0xB0; }

uint32_t HostU(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n, const void*, uint32_t,
               void* out, uint32_t no) {
    const Replay& x = *static_cast<Replay*>(ctx);
    Ctx& c = *x.c;
    if (id & bal::V) {
        const u32 slot = id & 0x7FFFFFFFu;
        if (slot == 0x2C && x.wObj && ecx == x.wObj) return x.wVal;   // the value before the exe (WaterBefore)
        if (slot == 0x38 && x.uObj && ecx == x.uObj) return x.uVal;   // the value before the exe (UnitStateBefore)
        if (slot == 0x24 || slot == 0x28) return 0;                  // setter, effect not read afterwards; not called again
        if (!LiveSlot(slot)) Abort(c, kAbortSkip, "vcall +%X on %08X (fn %08X)", slot, ecx, Rd32(Rd32(ecx) + slot));
        return CallGuest(Rd32(Rd32(ecx) + slot), ecx, edx, args, n);
    }
    if (id == 0x4704B0) return 0;                                     // frees the exe's own local record list
    const Masks mk = MasksFor(id);
    const Rec& r = Take(c, id, ecx, mk.ecx, edx, mk.edx, args, n, mk.args);
    if (out && no && r.nout) memcpy(out, r.out, 4 * no < r.nout ? 4 * no : r.nout);
    return r.eax;
}
float HostF(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n) {
    Ctx& c = *static_cast<Replay*>(ctx)->c;
    switch (id) {
    case bal::FSIN: return X87Sin(BF(args[0]));
    case bal::FCOS: return X87Cos(BF(args[0]));
    case bal::ATAN2: return CrtAtan2(BF(args[0]), BF(args[1]));
    case bal::ASIN: return ExeAsin(BF(args[0]));
    default: break;
    }
    if (id & bal::V) {
        const u32 slot = id & 0x7FFFFFFFu;
        if (!LiveSlot(slot)) Abort(c, kAbortSkip, "vcall +%X on %08X (fn %08X)", slot, ecx, Rd32(Rd32(ecx) + slot));
        return CallGuestF(Rd32(Rd32(ecx) + slot), ecx, edx, args, n);
    }
    const Masks mk = MasksFor(id);
    const Rec& r = Take(c, id, ecx, mk.ecx, edx, mk.edx, args, n, mk.args);
    if (!r.fpu) Abort(c, kAbortSeq, "%08X: exe result not in ST0", id, 0, 0);
    return RecSt0F(r);
}

// Mem over the Ctx copies (other addresses: game memory)
struct Ov { bal::MemOv o[kMaxRegion]; int n; };
inline bal::Mem MemFor(const Ctx& c, Ov& ov) {
    ov.n = 0;
    for (int i = 0; i < c.nreg; ++i) ov.o[ov.n++] = bal::MemOv{c.reg[i].lo, c.reg[i].hi, c.reg[i].copy};
    bal::Mem m{nullptr, 0};
    m.ov = ov.o;
    m.nov = ov.n;
    return m;
}
int32_t WorldMode() { return int32_t(Rd32(Rd32(kE188A8) + 0x1FE4)); }
u32 Ocean() { return Rd32(Rd32(kE188A8) + 0x19F0); }
bool Gate(u32 off) { return Rd8(kE0C978) && Rd32(Rd32(kF88C30) + off); }

// common tail: run the port, classify, compare fields
struct Field { u32 off, n; };
template <class F>
void Finish(FnStat& s, int pc, Ctx& c, F& run, u32 base, const Field* fl, int nf, const char* in, bool retCmp, u32 exeRet, const u32* cppRet) {
    const int rr = RunPort(run);
    if (rr == 2) { Skip(s, SK_VCALL); return; }
    if (rr == 3) {
        _InterlockedIncrement(&s.fault); Skip(s, SK_OTHER);
        if (s.fault <= 3) Log("ballistic %s: port fault (skipped) in=%s", s.name, in);
        return;
    }
    _InterlockedIncrement(&s.cmp);
    char out[420];
    size_t used = 0;
    out[0] = 0;
    int bad = 0;
    if (rr == 1) { ++bad; used += size_t(snprintf(out + used, sizeof out - used, " calls: %s", c.why)); }
    else if (c.next != c.nrec) { ++bad; used += size_t(snprintf(out + used, sizeof out - used, " calls: exe %d, port %d (next exe %08X)", c.nrec, c.next, c.rec[c.next].target)); }
    if (rr == 0) {
        for (int i = 0; i < nf; ++i) bad += CmpField(c, base + fl[i].off, fl[i].n, out, sizeof out, used);
        if (retCmp && exeRet != *cppRet) { ++bad; used += size_t(snprintf(out + used, sizeof out - used, " eax exe/cpp %08X/%08X", exeRet, *cppRet)); }
    }
    if (bad) Diff(kTag, s, pc, in, out);
}
// pre: common gate. Returns pc (0/2) when this call is shadowed, -1 when the exe alone runs (already called).
int Gate0(FnStat& s, Frame* f, int fn, int nargs) {
    bool sampled;
    const int pc = BeginCall(s, sampled);
    if (pc < 0 || !sampled) { CallExe(f, g_orig[fn], nargs, 0); return -1; }
    if (t_active) { Skip(s, SK_NESTED); CallExe(f, g_orig[fn], nargs, 0); return -1; }
    if (!X87Ok(fn)) { Skip(s, SK_X87); CallExe(f, g_orig[fn], nargs, 0); return -1; }
    return pc;
}
// exe under recording
bool RunExe(FnStat& s, Frame* f, int fn, int nargs, Ctx& c) {
    t_active = &c;
    CallExe(f, g_orig[fn], nargs, 0);
    t_active = nullptr;
    if (c.overflow) { Skip(s, SK_OVERFLOW); return false; }
    AddRefreshOverlays(c);
    return true;
}

// ------------------------------------------------------------------ bullet 0x6E6490 (this = rec + 244h)
void __cdecl BulletBody(Frame* f) {
    FnStat& s = g_st[F_BULLET];
    const int pc = Gate0(s, f, F_BULLET, 1);
    if (pc < 0) return;
    Ctx& c = t_ctx;
    ResetCtx(c, K_BULLET);
    const u32 rec = f->ecx - 0x244, stepb = f->a[0];
    const Water w = WaterBefore(rec + 0x170, false);   // the exe's first call (unconditional), before the copies
    if (!AddRegion(c, rec, 0x248, true)) { Skip(s, SK_UNREAD); CallExe(f, g_orig[F_BULLET], 1, 0); return; }
    const int32_t wm = WorldMode();
    char in[360];
    size_t u = size_t(snprintf(in, sizeof in, "rec=%08X step=%08X mode=%d v,..=", rec, stepb, wm));
    u += Hex(in + u, sizeof in - u, rec + 0x178, 3);
    u += size_t(snprintf(in + u, sizeof in - u, " ft=")); u += Hex(in + u, sizeof in - u, rec + 0x1C4, 2);
    u += size_t(snprintf(in + u, sizeof in - u, " snap,prev=")); u += Hex(in + u, sizeof in - u, rec + 0x1D0, 6);
    u += size_t(snprintf(in + u, sizeof in - u, " cls[20,54,5C]=%08X,%08X,%08X", Rd32(Rd32(rec + 0x174) + 0x20), Rd32(Rd32(rec + 0x174) + 0x54), Rd32(Rd32(rec + 0x174) + 0x5C)));
    if (!RunExe(s, f, F_BULLET, 1, c)) return;
    Replay x{&c, w.obj, w.val};
    const BalHost host{&x, &HostU, &HostF};
    Ov ov;
    const bal::Mem m = MemFor(c, ov);
    const bal::Host H{&host};
    const float step = BF(stepb);
    auto run = [&] {
        if (pc == 2) bal::bullet_tick_6e6490<double>(m, H, rec, step, wm);
        else bal::bullet_tick_6e6490<bal::F24>(m, H, rec, step, wm);
    };
    static const Field kF[] = {{0x178, 12}, {0x1C4, 4}};
    Finish(s, pc, c, run, rec, kF, 2, in, false, 0, nullptr);
}
BSPSH_ENTRY(BulletEntry, BulletBody, 4, BSPSH_NOFLD)

// ------------------------------------------------------------------ bomb 0x6E1300 (this = rec + 3E4h)
void __cdecl BombBody(Frame* f) {
    FnStat& s = g_st[F_BOMB];
    const int pc = Gate0(s, f, F_BOMB, 1);
    if (pc < 0) return;
    Ctx& c = t_ctx;
    ResetCtx(c, K_BOMB);
    const u32 rec = f->ecx - 0x3E4, stepb = f->a[0];
    const bool torp = Rd32(Rd32(rec) + 0x1A0) == kTorp;
    // the exe calls vt+2Ch after the delay ([te+2Ch] < 0: return) and active ([te+74h]) tests, before anything else
    Water w{0, 0};
    if (!(0.0f > BF(Rd32(rec + 0x410))) && Rd8(rec + 0x458)) w = WaterBefore(rec + 0x310, false);
    if (!AddRegion(c, rec, torp ? 0x520 : 0x460, true)) { Skip(s, SK_UNREAD); CallExe(f, g_orig[F_BOMB], 1, 0); return; }
    const int32_t wm = WorldMode();
    const u32 oc = Ocean();
    const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    char in[420];
    size_t u = size_t(snprintf(in, sizeof in, "rec=%08X step=%08X mode=%d torp=%d v=", rec, stepb, wm, int(torp)));
    u += Hex(in + u, sizeof in - u, rec + 0x318, 3);
    u += size_t(snprintf(in + u, sizeof in - u, " ft=")); u += Hex(in + u, sizeof in - u, rec + 0x364, 1);
    u += size_t(snprintf(in + u, sizeof in - u, " te2C,78=%08X,%08X act=%02X", Rd32(rec + 0x410), Rd32(rec + 0x45C), Rd8(rec + 0x458)));
    u += size_t(snprintf(in + u, sizeof in - u, " m=")); u += Hex(in + u, sizeof in - u, rec + 0x74, 12);
    if (!RunExe(s, f, F_BOMB, 1, c)) return;
    Replay x{&c, w.obj, w.val};
    const BalHost host{&x, &HostU, &HostF};
    Ov ov;
    const bal::Mem m = MemFor(c, ov);
    const bal::Host H{&host};
    const float step = BF(stepb);
    auto run = [&] {
        if (pc == 2) bal::bomb_tick_6e1300<double>(m, H, rec, step, wm, oc, g130, g13c);
        else bal::bomb_tick_6e1300<bal::F24>(m, H, rec, step, wm, oc, g130, g13c);
    };
    static const Field kF[] = {{0x410, 4}, {0x45C, 4}, {0x318, 12}, {0x74, 16}, {0x84, 16}, {0x94, 16}, {0xA4, 16}, {0x364, 4},
                               {0x3A4, 4}, {0x3D8, 4}, {0x488, 4}, {0x46C, 4}, {0x510, 4}, {0x518, 4}};
    Finish(s, pc, c, run, rec, kF, torp ? 14 : 10, in, false, 0, nullptr);
}
BSPSH_ENTRY(BombEntry, BombBody, 4, BSPSH_NOFLD)

// ------------------------------------------------------------------ torpedo 0x857480 (this = rec)
void __cdecl TorpBody(Frame* f) {
    FnStat& s = g_st[F_TORP];
    const int pc = Gate0(s, f, F_TORP, 1);
    if (pc < 0) return;
    Ctx& c = t_ctx;
    ResetCtx(c, K_TORP);
    const u32 rec = f->ecx, dtb = f->a[0];
    if (!AddRegion(c, rec, 0x520, true)) { Skip(s, SK_UNREAD); CallExe(f, g_orig[F_TORP], 1, 0); return; }
    const u32 oc = Ocean();
    const bool g130 = Gate(0x130), g13c = Gate(0x13C);
    char in[420];
    size_t u = size_t(snprintf(in, sizeof in, "rec=%08X dt=%08X g=%d%d m=", rec, dtb, int(g130), int(g13c)));
    u += Hex(in + u, sizeof in - u, rec + 0x74, 12);
    u += size_t(snprintf(in + u, sizeof in - u, " v=")); u += Hex(in + u, sizeof in - u, rec + 0x318, 3);
    u += size_t(snprintf(in + u, sizeof in - u, " [46C..488]=")); u += Hex(in + u, sizeof in - u, rec + 0x46C, 8);
    u += size_t(snprintf(in + u, sizeof in - u, " [510..518]=")); u += Hex(in + u, sizeof in - u, rec + 0x510, 3);
    if (!RunExe(s, f, F_TORP, 1, c)) return;
    Replay x{&c, 0, 0};
    const BalHost host{&x, &HostU, &HostF};
    Ov ov;
    const bal::Mem m = MemFor(c, ov);
    const bal::Host H{&host};
    const float dt = BF(dtb);
    auto run = [&] {
        if (pc == 2) bal::torpedo_swim_857480<double>(m, H, rec, dt, oc, g130, g13c);
        else bal::torpedo_swim_857480<bal::F24>(m, H, rec, dt, oc, g130, g13c);
    };
    static const Field kF[] = {{0x488, 4}, {0x74, 16}, {0x84, 16}, {0x94, 16}, {0xA4, 16}, {0x46C, 4}, {0x510, 4}, {0x518, 4}, {0x318, 12}};
    Finish(s, pc, c, run, rec, kF, 9, in, false, 0, nullptr);
}
BSPSH_ENTRY(TorpEntry, TorpBody, 4, BSPSH_NOFLD)

// ------------------------------------------------------------------ sweep 0x84C430 (CL flagA, EDX, 11 args, RET 2Ch)
void __cdecl SweepBody(Frame* f) {
    FnStat& s = g_st[F_SWEEP];
    const int pc = Gate0(s, f, F_SWEEP, 11);
    if (pc < 0) return;
    Ctx& c = t_ctx;
    ResetCtx(c, K_SWEEP);
    const u32* a = &f->ret + 1;                  // 11 stack args (Frame::a holds 8)
    u32 arg[11];
    memcpy(arg, a, sizeof arg);
    const uint8_t flagA = uint8_t(f->ecx);
    const u32 edx = f->edx, shot = arg[6];
    const u32 unit = shot ? Rd32(shot + 0xCC) : 0;
    const Water w = WaterBefore(shot, true);
    const Water us = UnitStateBefore(unit);
    if (unit >= 0x10000 && (!AddRegion(c, unit + 0x5C, 8, true) || !AddRegion(c, unit + 0x900, 0x31C, true))) {
        Skip(s, SK_UNREAD); CallExe(f, g_orig[F_SWEEP], 11, 0); return;
    }
    const int32_t wm = WorldMode();
    const u32 oc = Ocean();
    char in[300];
    size_t u = size_t(snprintf(in, sizeof in, "cl=%02X edx=%08X mode=%d unit=%08X args=", flagA, edx, wm, unit));
    for (int i = 0; i < 11 && u + 10 < sizeof in; ++i) u += size_t(snprintf(in + u, sizeof in - u, "%s%08X", i ? "," : "", arg[i]));
    if (!RunExe(s, f, F_SWEEP, 11, c)) return;
    const u32 exeRet = f->eax;
    Replay x{&c, w.obj, w.val, us.obj, us.val};
    const BalHost host{&x, &HostU, &HostF};
    Ov ov;
    const bal::Mem m = MemFor(c, ov);
    const bal::Host H{&host};
    float st[3], en[3];
    memcpy(st, arg, 12);
    memcpy(en, arg + 3, 12);
    u32 cppRet = 0;
    auto run = [&] {
        cppRet = pc == 2 ? bal::sweep_84c430<double>(m, H, flagA, edx, st, en, arg[6], arg[7], arg[8], arg[9], wm, oc)
                         : bal::sweep_84c430<bal::F24>(m, H, flagA, edx, st, en, arg[6], arg[7], arg[8], arg[9], wm, oc);
    };
    static const Field kF[] = {{0xC18, 4}};
    Finish(s, pc, c, run, unit, kF, unit >= 0x10000 ? 1 : 0, in, true, exeRet, &cppRet);
}
BSPSH_ENTRY(SweepEntry, SweepBody, 44, BSPSH_NOFLD)

// ------------------------------------------------------------------ install / report
void ReportAll() { for (const FnStat& s : g_st) if (s.calls) LogStat(kTag, s); }
DWORD WINAPI ReportThread(void*) {
    for (;;) { Sleep(DWORD(g_reportS) * 1000u); ReportAll(); }
}
void __cdecl AtExit() { ReportAll(); }

bool Sites(uint32_t kinds) {
    for (const SiteDef& d : kSites) {
        if (!(d.owners & kinds)) continue;
        const void* t = ThunkFor(d.retn, d.fpu);
        if (!t || !Retarget("ballistic site", d.site, d.target, t)) return false;
    }
    return true;
}
bool Entry(int fn, const char* name, u32 at, const uint8_t* orig, int n, const void* entry) {
    void* t = bspshadow::Trampoline(at, orig, n);
    if (!t) return false;
    g_orig[fn] = t;
    return HookJmpCounted(name, at, orig, size_t(n), entry, &g_st[fn].calls);
}
}  // namespace

void Install() {
    char mode[16] = {};
    IniString("ballistic", "mode", "shadow", mode, sizeof mode);
    if (_stricmp(mode, "shadow") != 0) Log("ballistic: mode=%s not available (shadow only in this build) - shadow used", mode);
    g_reportS = IniInt("ballistic", "report_s", 60);
    if (g_reportS < 1) g_reportS = 1;
    g_st[F_BULLET].every = IniInt("ballistic", "every_bullet", 8);
    g_st[F_BOMB].every = IniInt("ballistic", "every_bomb", 2);
    g_st[F_TORP].every = IniInt("ballistic", "every_torpedo", 1);
    g_st[F_SWEEP].every = IniInt("ballistic", "every_sweep", 4);
    const bool wb = IniInt("ballistic", "bullet", 1) != 0, wm = IniInt("ballistic", "bomb", 1) != 0,
               wt = IniInt("ballistic", "torpedo", 1) != 0, ws = IniInt("ballistic", "sweep", 1) != 0;
    // call-site recorders first (they only forward until an entry hook makes a Ctx active)
    const bool ok = Sites((wb ? B : 0u) | (wm ? M : 0u) | (wt ? T : 0u) | (ws ? S : 0u));
    const bool b = ok && wb && Entry(F_BULLET, "ballistic bullet 0x6E6490", kBullet, kOrigBullet, 5, reinterpret_cast<const void*>(&BulletEntry));
    const bool m = ok && wm && Entry(F_BOMB, "ballistic bomb 0x6E1300", kBomb, kOrigBomb, 6, reinterpret_cast<const void*>(&BombEntry));
    const bool t = ok && wt && Entry(F_TORP, "ballistic torpedo 0x857480", kTorp, kOrigTorp, 7, reinterpret_cast<const void*>(&TorpEntry));
    const bool s = ok && ws && Entry(F_SWEEP, "ballistic sweep 0x84C430", kSweep, kOrigSweep, 6, reinterpret_cast<const void*>(&SweepEntry));
    if (b || m || t || s) { CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr)); atexit(&AtExit); }
    Log("ballistic: shadow on: bullet %s, bomb %s, torpedo %s, sweep %s (call sites %s; every %ld/%ld/%ld/%ld, report %d s)",
        b ? "hooked" : "OFF", m ? "hooked" : "OFF", t ? "hooked" : "OFF", s ? "hooked" : "OFF", ok ? "ok" : "FAILED",
        g_st[F_BULLET].every, g_st[F_BOMB].every, g_st[F_TORP].every, g_st[F_SWEEP].every, g_reportS);
}
}  // namespace ultra::ballistic
