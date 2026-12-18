// [animdrive] (claude2 shadow_phys_new, 09/12/2026): in-game SHADOW of the anim_drive port (..\drive\anim_drive.cpp,
// bit-exact in Unicorn at PC24 and PC53, job anim_drive). One TU: includes ..\drive\anim_drive.cpp.
//   bsp_ultra.ini
//   [animdrive]
//   enabled=0        ; 1 = install (main.cpp)
//   mode=shadow      ; only shadow (the game always uses the exe result)
//   drive=1 pose=1 block=1
//   every_drive=4    ; compare 1 call in N (drive copies 3.8 KB per child call)
//   every_pose=16    ; SamplePose is hot
//   every_block=1
//   report_s=60      ; "animdrive <fn>: N calls, D differences, S skipped, pc53 K, other cw O (...)" every report_s
// Functions:
//   drive 0x7C6820 BSP_Plane_DriveActuatorChannels: entry jmp (BSPSH_ENTRY, RET 4) + call-site recorders for its 14 child
//         calls (shadow_rec.h): 10 E8 sites retargeted, the two vcall [72Ch]+38h sites (0x7C6859, 0x7C6B38) and the vcall
//         +48h / 0x7C1180 pair (0x7C69C7) rewritten as "lea ecx,[ebp+72Ch]; call rec" / "mov ecx,esi; call rec; nop x4"
//         (same length 11 bytes, same return address), has_2f 0x7C6ACE retargeted to a thunk that passes EBX through.
//         has_2f: the recorder calls the target that is IN MEMORY at install (WINGSWEEP2 stub .ultra2 0x1251940 when
//         installed, else 0x7B91C0), with the caller's BL, and records AL + the BL the stub wrote; the port gets both back
//         (hook has_2f_7b91c0 sets *bay_target, returns AL), so it follows the same path as the exe. Has2fLive() calls the
//         same in-memory target with a given BL (replace / tests).
//         Port on copies of plane [0, E90h) and actuator block [0, 80h); compared: plane A18h/A1Ch/A24h/A28h (float),
//         C0Ch/C1Ch/C34h/C48h (byte); block +11h, +29h, +2Ch, +30h, +61h, +64h, +68h.
//   pose  0xB77220 BSP_AnimationChannelGroup_SamplePose (+ 0xB76CE0 AnimTrack_Sample inside): entry jmp, RET 10h. No child
//         with side effects: exe first, then the port on copies of the 3 output vectors, compare 9 floats.
//   block 0x7DE3A0 BSP_PlaneActuatorBlock_Step: hooked at its only caller = vtable slot 0xD08638 (no E8 caller in the
//         exe, callsite_regs.py), not at its entry: the slot points to our thunk, CallExe calls 0x7DE3A0 itself, whose 3
//         inner calls 0x7DE3B1/D8/400 go through [actuator] ChanHook when [actuator] enabled=1. Both can be on together.
//         Port on a copy of the block [0, 80h); compared: +11h and per channel 28h/44h/60h: +4 pos, +8 moving, +18h stamp.
// x87: fnstcw per call: PC24 -> ad_*, PC53 -> ad_*_pc53, other CW -> exe only ("other cw"). CHUA THU trong game.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#include "../drive/anim_drive.cpp"
#include "shadow_rec.h"

namespace bsprec {
namespace {
enum { KIND_DRIVE = 0 };
// generic E8 sites of 0x7C6820 (push / nargs = stack dwords; RET n of the callee from the disassembly)
const SiteDef kSites[] = {
    {0x7C682E, 0x956600, 1, 1, 0, 0, 0, 4, 1u, "base update 0x956600"},
    {0x7C6845, 0x7E27B0, 1, 1, 0, 0, 0, 4, 1u, "E80 update 0x7E27B0"},
    {0x7C6883, 0x42E740, 0, 0, 0, 0, 0, 0, 1u, "settings 0x42E740 #1"},
    {0x7C69B7, 0xB70490, 0, 0, 0, 0, 0, 0, 1u, "camera 0xB70490"},
    {0x7C69D2, 0x42E740, 0, 0, 0, 0, 0, 0, 1u, "settings 0x42E740 #2"},
    {0x7C6A42, 0x42E740, 0, 0, 0, 0, 0, 0, 1u, "settings 0x42E740 #3"},
    {0x7C6A88, 0x7DE9A0, 0, 0, 0, 0, 0, 0, 1u, "actuator select 0x7DE9A0"},
    {0x7C6BDE, 0x7C4DD0, 1, 1, 0, 0, 0, 4, 1u, "0x7C4DD0"},
    {0x7C6BEE, 0x414DB0, 0, 0, 0, 0, 0, 0, 1u, "refresh 0x414DB0"},
    {0x7C6C07, 0x7C3700, 0, 0, 0, 0, 0, 0, 1u, "0x7C3700"},
};
const SiteDef* SiteFor(u32 site) {
    for (const SiteDef& d : kSites) if (d.site == site) return &d;
    return nullptr;
}
}  // namespace
}  // namespace bsprec

namespace ultra::animdrive {
namespace {
using namespace bsprec;
using bspshadow::Frame;
using bspshadow::CallExe;

constexpr u32 kDrive = 0x7C6820, kPose = 0xB77220, kBlockFn = 0x7DE3A0, kBlockSlot = 0xD08638;
constexpr u32 kSite38a = 0x7C6859, kSite38b = 0x7C6B38, kSite48 = 0x7C69C7, kSiteHas2f = 0x7C6ACE, kF7C1180 = 0x7C1180;
constexpr u32 kV38 = 0x80000038, kV48 = 0x80000048;
const uint8_t kOrigDrive[7] = {0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x4C};   // fld [esp+4] / sub esp,4Ch
const uint8_t kOrigPose[6] = {0x56, 0x8B, 0x71, 0x10, 0x8B, 0x0E};          // push esi / mov esi,[ecx+10h] / mov ecx,[esi]
const uint8_t kOrig38a[11] = {0x8B, 0x50, 0x38, 0x8D, 0x8D, 0x2C, 0x07, 0x00, 0x00, 0xFF, 0xD2};   // mov edx,[eax+38h]; lea ecx,[ebp+72Ch]; call edx
const uint8_t kOrig38b[11] = {0x8B, 0x42, 0x38, 0x8D, 0x8D, 0x2C, 0x07, 0x00, 0x00, 0xFF, 0xD0};   // mov eax,[edx+38h]; lea ecx,[ebp+72Ch]; call eax
const uint8_t kOrig48[11] = {0x8B, 0xCE, 0xFF, 0xD0, 0x8B, 0xC8, 0xE8, 0xAE, 0xA7, 0xFF, 0xFF};    // mov ecx,esi; call eax; mov ecx,eax; call 7C1180

const char* const kTag = "animdrive";
enum { F_DRIVE, F_POSE, F_BLOCK, F_N };
FnStat g_st[F_N] = {{"drive"}, {"pose"}, {"block"}};
const void* g_driveOrig;
const void* g_poseOrig;
u32 g_has2f;             // call target at 0x7C6ACE as found in memory (WINGSWEEP2 stub or 0x7B91C0)
int g_reportS = 60;

inline u32 FB(float f) { u32 b; memcpy(&b, &f, 4); return b; }
inline float BF(u32 b) { float f; memcpy(&f, &b, 4); return f; }
// x87 registers the caller may already use so that the EXE function still has the room it needs (measured offline with the
// selftest: drive / block fine with 3 values left below the call, pose with 1 (2: AnimTrack_Sample overflows -> NaN, 3: the
// NaN time loops in the wrap)). Above that the exe result itself is the x87-overflow one: not shadowed.
const int kExeX87Room[3] = {3, 1, 3};   // F_DRIVE, F_POSE, F_BLOCK
inline bool X87Ok(int fn) {
    const int u = bspshadow::X87Used();
    return u <= bspshadow::kPortX87 && u <= kExeX87Room[fn];
}

// ------------------------------------------------------------------ special recorders inside 0x7C6820
void RecVcall(Frame* f, u32 target, u32 id, u32 site) {
    Ctx* c = t_active;
    Rec* r = (c && !c->inCall && c->kind == KIND_DRIVE && !c->overflow) ? BeginRec(c, f, site, id, 0, 0) : nullptr;
    CallExe(f, reinterpret_cast<const void*>(static_cast<uintptr_t>(target)), 0, 0);
    if (r) EndRec(c, *r, f, 0, 0);
}
// 0x7C6859: eax = vtable of plane+72Ch, ecx = plane+72Ch (the rewritten "lea" set it). Original: edx = [eax+38h]; call edx.
void __cdecl Rec38aBody(Frame* f) {
    const u32 t = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(f->eax + 0x38));
    f->edx = t;
    RecVcall(f, t, kV38, kSite38a);
}
// 0x7C6B38: edx = vtable. Original: eax = [edx+38h]; call eax.
void __cdecl Rec38bBody(Frame* f) {
    const u32 t = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(f->edx + 0x38));
    f->eax = t;
    RecVcall(f, t, kV38, kSite38b);
}
// 0x7C69C7: eax = vcall [[esi]+48h] target, ecx = esi; stack [&buf][r1] for 0x7C1180 (RET 8, popped by our thunk).
void __cdecl Rec48Body(Frame* f) {
    Ctx* c = t_active;
    const bool on = c && !c->inCall && c->kind == KIND_DRIVE && !c->overflow;
    Rec* r = on ? BeginRec(c, f, kSite48, kV48, 0, 0) : nullptr;
    CallExe(f, reinterpret_cast<const void*>(static_cast<uintptr_t>(f->eax)), 0, 0);
    if (r) EndRec(c, *r, f, 0, 0);
    f->ecx = f->eax;                                   // mov ecx,eax
    Rec* r2 = (on && !c->overflow) ? BeginRec(c, f, kSite48 + 6, kF7C1180, 2, 0) : nullptr;
    CallExe(f, reinterpret_cast<const void*>(static_cast<uintptr_t>(kF7C1180)), 2, 0);
    if (r2) EndRec(c, *r2, f, r2->a[0], 16);
}
BSPSH_ENTRY(Rec38a, Rec38aBody, 0, BSPSH_NOFLD)
BSPSH_ENTRY(Rec38b, Rec38bBody, 0, BSPSH_NOFLD)
BSPSH_ENTRY(Rec48, Rec48Body, 8, BSPSH_NOFLD)

// has_2f: like CallExe, plus EBX in/out through Frame+12 (the stub writes the caller's BL via its pushad frame)
__declspec(naked) void __cdecl CallExeEbx(Frame* /*f*/, const void* /*target*/, int /*nargs*/) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov esi, [ebp + 8]
        mov ecx, [ebp + 16]
    args:
        test ecx, ecx
        jz go
        push dword ptr [esi + ecx * 4 + 156]
        dec ecx
        jmp args
    go:
        movups xmm0, xmmword ptr [esi + 28]
        movups xmm1, xmmword ptr [esi + 44]
        movups xmm2, xmmword ptr [esi + 60]
        movups xmm3, xmmword ptr [esi + 76]
        movups xmm4, xmmword ptr [esi + 92]
        movups xmm5, xmmword ptr [esi + 108]
        movups xmm6, xmmword ptr [esi + 124]
        movups xmm7, xmmword ptr [esi + 140]
        mov eax, [esi]
        mov ecx, [esi + 4]
        mov edx, [esi + 8]
        mov ebx, [esi + 12]
        call dword ptr [ebp + 12]
        mov [esi], eax
        mov [esi + 4], ecx
        mov [esi + 8], edx
        mov [esi + 12], ebx
        movups xmmword ptr [esi + 28], xmm0
        movups xmmword ptr [esi + 44], xmm1
        movups xmmword ptr [esi + 60], xmm2
        movups xmmword ptr [esi + 76], xmm3
        movups xmmword ptr [esi + 92], xmm4
        movups xmmword ptr [esi + 108], xmm5
        movups xmmword ptr [esi + 124], xmm6
        movups xmmword ptr [esi + 140], xmm7
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
void __cdecl Has2fBody(Frame* f) {
    Ctx* c = t_active;
    Rec* r = (c && !c->inCall && c->kind == KIND_DRIVE && !c->overflow) ? BeginRec(c, f, kSiteHas2f, g_has2f, 2, 0) : nullptr;
    if (r) r->blIn = f->st[0];
    CallExeEbx(f, reinterpret_cast<const void*>(static_cast<uintptr_t>(g_has2f)), 2);
    if (r) { r->blOut = f->st[0]; EndRec(c, *r, f, 0, 0); }
}
// stack [ret][2Fh][0], ECX = plane, BL = bay target; returns AL, BL possibly changed, RET 8
__declspec(naked) void RecHas2f() {
    __asm {
        sub esp, 144
        push edx
        push ecx
        push eax
        mov [esp + 12], ebx
        movups xmmword ptr [esp + 28], xmm0
        movups xmmword ptr [esp + 44], xmm1
        movups xmmword ptr [esp + 60], xmm2
        movups xmmword ptr [esp + 76], xmm3
        movups xmmword ptr [esp + 92], xmm4
        movups xmmword ptr [esp + 108], xmm5
        movups xmmword ptr [esp + 124], xmm6
        movups xmmword ptr [esp + 140], xmm7
        push esp
        call Has2fBody
        add esp, 4
        movups xmm0, xmmword ptr [esp + 28]
        movups xmm1, xmmword ptr [esp + 44]
        movups xmm2, xmmword ptr [esp + 60]
        movups xmm3, xmmword ptr [esp + 76]
        movups xmm4, xmmword ptr [esp + 92]
        movups xmm5, xmmword ptr [esp + 108]
        movups xmm6, xmmword ptr [esp + 124]
        movups xmm7, xmmword ptr [esp + 140]
        mov ebx, [esp + 12]
        pop eax
        pop ecx
        pop edx
        lea esp, [esp + 144]
        ret 8
    }
}
}  // namespace

// The has_2f path as the exe calls it now (WINGSWEEP2 stub or vanilla 0x7B91C0), BL in/out. For replace / tests.
uint8_t Has2fLive(uint32_t plane, uint8_t* bay) {
    u32 ebxv = *bay, eaxv = 0;
    const u32 t = g_has2f;
    __asm {
        push ebx
        mov ebx, ebxv
        push 0
        push 2Fh
        mov ecx, plane
        call t
        mov eaxv, eax
        mov ebxv, ebx
        pop ebx
    }
    *bay = uint8_t(ebxv);
    return uint8_t(eaxv);
}

namespace {
// ------------------------------------------------------------------ drive replay (AdDriveHooks)
struct DriveReplay {
    Ctx* c;
    u32 plane, dec;
};
inline u32 CopyU32(Ctx& c, u32 a) {
    const auto* g = Find(c, a, c.nreg);
    u32 v = 0;
    if (g && a + 4 <= g->hi) memcpy(&v, g->copy + (a - g->lo), 4);
    else v = Rd32(a);
    return v;
}
// the block region was taken from [plane+DECh] before the exe ran: the port must still use the same block
inline void CheckDec(DriveReplay& x) {
    if (CopyU32(*x.c, x.plane + 0xDEC) != x.dec) Abort(*x.c, kAbortSkip, "plane+DECh changed %08X -> %08X", x.dec, CopyU32(*x.c, x.plane + 0xDEC), 0);
}
void H_base(void* p, u32 plane, float dt) {
    auto& x = *static_cast<DriveReplay*>(p); const u32 a = FB(dt);
    Take(*x.c, 0x956600, plane, ~0u, 0, 0, &a, 1, 1);
}
void H_e80(void* p, u32 obj, float dt) {
    auto& x = *static_cast<DriveReplay*>(p); const u32 a = FB(dt);
    Take(*x.c, 0x7E27B0, obj, ~0u, 0, 0, &a, 1, 1);
}
uint8_t H_v38(void* p, u32 obj) {
    auto& x = *static_cast<DriveReplay*>(p);
    CheckDec(x);
    return uint8_t(Take(*x.c, kV38, obj, ~0u, 0, 0, nullptr, 0, 0).eax);
}
u32 H_42e740(void* p) { auto& x = *static_cast<DriveReplay*>(p); return Take(*x.c, 0x42E740, 0, 0, 0, 0, nullptr, 0, 0).eax; }
u32 H_b70490(void* p, u32 obj) { auto& x = *static_cast<DriveReplay*>(p); return Take(*x.c, 0xB70490, obj, ~0u, 0, 0, nullptr, 0, 0).eax; }
u32 H_v48(void* p, u32 obj) { auto& x = *static_cast<DriveReplay*>(p); return Take(*x.c, kV48, obj, ~0u, 0, 0, nullptr, 0, 0).eax; }
void H_7c1180(void* p, u32 self, float* out4, u32 a) {
    auto& x = *static_cast<DriveReplay*>(p);
    const u32 args[2] = {u32(uintptr_t(out4)), a};
    const Rec& r = Take(*x.c, kF7C1180, self, ~0u, 0, 0, args, 2, 2u);   // arg 0 = a local of each side
    memcpy(out4, r.out, 16);
}
void H_select(void* p, u32 block) {
    auto& x = *static_cast<DriveReplay*>(p);
    Take(*x.c, 0x7DE9A0, block, ~0u, 0, 0, nullptr, 0, 0);
    CheckDec(x);
}
uint8_t H_has2f(void* p, u32 plane, uint8_t* bay) {
    auto& x = *static_cast<DriveReplay*>(p);
    CheckDec(x);
    const u32 args[2] = {0x2F, 0};
    const Rec& r = Take(*x.c, g_has2f, plane, ~0u, 0, 0, args, 2, 3u);
    if (r.blIn != *bay) Abort(*x.c, kAbortSeq, "has_2f BL in: exe %02X port %02X", r.blIn, *bay, 0);
    *bay = r.blOut;
    return uint8_t(r.eax);
}
void H_7c4dd0(void* p, u32 plane, float dt) {
    auto& x = *static_cast<DriveReplay*>(p); const u32 a = FB(dt);
    Take(*x.c, 0x7C4DD0, plane, ~0u, 0, 0, &a, 1, 1);
}
void H_414db0(void* p, u32 plane) { auto& x = *static_cast<DriveReplay*>(p); Take(*x.c, 0x414DB0, plane, ~0u, 0, 0, nullptr, 0, 0); }
void H_7c3700(void* p, u32 plane) { auto& x = *static_cast<DriveReplay*>(p); Take(*x.c, 0x7C3700, plane, ~0u, 0, 0, nullptr, 0, 0); }

// ad::Region list = the Ctx copies + a catch-all that maps every other address >= 64 KB to itself (reads of game memory)
inline int AdRegions(const Ctx& c, ad::Region* r) {
    int n = 0;
    for (int i = 0; i < c.nreg; ++i) r[n++] = ad::Region{c.reg[i].lo, c.reg[i].hi, c.reg[i].copy};
    r[n++] = ad::Region{0x10000u, 0xFFFFFFFFu, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(0x10000u))};
    return n;
}

void __cdecl DriveBody(Frame* f) {
    FnStat& s = g_st[F_DRIVE];
    bool sampled;
    const int pc = BeginCall(s, sampled);
    if (pc < 0 || !sampled) { CallExe(f, g_driveOrig, 1, 0); return; }
    if (t_active) { Skip(s, SK_NESTED); CallExe(f, g_driveOrig, 1, 0); return; }
    if (!X87Ok(F_DRIVE)) { Skip(s, SK_X87); CallExe(f, g_driveOrig, 1, 0); return; }
    Ctx& c = t_ctx;
    ResetCtx(c, KIND_DRIVE);
    const u32 plane = f->ecx, dtb = f->a[0];
    const u32 dec = Rd32(plane + 0xDEC);
    if (!AddRegion(c, plane, 0xE90, true) || (dec && !AddRegion(c, dec, 0x80, true))) {
        Skip(s, SK_UNREAD); CallExe(f, g_driveOrig, 1, 0); return;
    }
    char in[420];
    size_t u = size_t(snprintf(in, sizeof in, "plane=%08X dt=%08X dec=%08X [A18..A2C]=", plane, dtb, dec));
    u += Hex(in + u, sizeof in - u, plane + 0xA18, 6);
    u += size_t(snprintf(in + u, sizeof in - u, " [C0C]="));
    u += Hex(in + u, sizeof in - u, plane + 0xC0C, 1);
    u += size_t(snprintf(in + u, sizeof in - u, " [C1C..C24]="));
    u += Hex(in + u, sizeof in - u, plane + 0xC1C, 3);
    u += size_t(snprintf(in + u, sizeof in - u, " [C34]="));
    u += Hex(in + u, sizeof in - u, plane + 0xC34, 1);
    if (dec) { u += size_t(snprintf(in + u, sizeof in - u, " blk[28..6C]=")); u += Hex(in + u, sizeof in - u, dec + 0x28, 18); }

    t_active = &c;
    CallExe(f, g_driveOrig, 1, 0);
    t_active = nullptr;
    if (c.overflow) { Skip(s, SK_OVERFLOW); return; }
    AddRefreshOverlays(c);

    DriveReplay x{&c, plane, dec};
    AdDriveHooks h{&x, &H_base, &H_e80, &H_v38, &H_42e740, &H_b70490, &H_v48, &H_7c1180, &H_select, &H_has2f, &H_7c4dd0, &H_414db0, &H_7c3700};
    ad::Region reg[kMaxRegion + 1];
    const int nr = AdRegions(c, reg);
    const float dt = BF(dtb);
    auto run = [&] { if (pc == 2) ad_drive_pc53(reg, nr, plane, dt, &h); else ad_drive(reg, nr, plane, dt, &h); };
    const int rr = RunPort(run);
    char out[400];
    size_t used = 0;
    out[0] = 0;
    if (rr == 2) { Skip(s, SK_RECORD); return; }
    if (rr == 3) {
        _InterlockedIncrement(&s.fault); Skip(s, SK_OTHER);
        if (s.fault <= 3) Log("animdrive drive: port fault (skipped) in=%s", in);
        return;
    }
    _InterlockedIncrement(&s.cmp);
    int bad = 0;
    if (rr == 1) { ++bad; used += size_t(snprintf(out + used, sizeof out - used, " calls: %s", c.why)); }
    else if (c.next != c.nrec) { ++bad; used += size_t(snprintf(out + used, sizeof out - used, " calls: exe %d, port %d", c.nrec, c.next)); }
    if (rr == 0) {
        static const u32 kF4[] = {0xA18, 0xA1C, 0xA24, 0xA28};
        static const u32 kF1[] = {0xC0C, 0xC1C, 0xC34, 0xC48};
        for (u32 o : kF4) bad += CmpField(c, plane + o, 4, out, sizeof out, used);
        for (u32 o : kF1) bad += CmpField(c, plane + o, 1, out, sizeof out, used);
        if (dec) {
            static const u32 kB[][2] = {{0x11, 1}, {0x29, 1}, {0x2C, 4}, {0x30, 1}, {0x61, 1}, {0x64, 4}, {0x68, 1}};
            for (const auto& b : kB) bad += CmpField(c, dec + b[0], b[1], out, sizeof out, used);
        }
    }
    if (bad) Diff(kTag, s, pc, in, out);
}
BSPSH_ENTRY(DriveEntry, DriveBody, 4, BSPSH_NOFLD)

// ------------------------------------------------------------------ pose 0xB77220 thiscall(group, pos, rot, scale, t) RET 10h
void __cdecl PoseBody(Frame* f) {
    FnStat& s = g_st[F_POSE];
    bool sampled;
    const int pc = BeginCall(s, sampled);
    if (pc < 0 || !sampled) { CallExe(f, g_poseOrig, 4, 0); return; }
    if (!X87Ok(F_POSE)) { Skip(s, SK_X87); CallExe(f, g_poseOrig, 4, 0); return; }
    const u32 grp = f->ecx, out3[3] = {f->a[0], f->a[1], f->a[2]}, tb = f->a[3];
    struct { alignas(16) float v[3][4]; } cp;   // copies of the output vectors (on the stack: no TLS needed)
    bool have[3];
    for (int i = 0; i < 3; ++i) {
        have[i] = out3[i] >= 0x10000;
        if (have[i]) { __try { memcpy(cp.v[i], reinterpret_cast<const void*>(static_cast<uintptr_t>(out3[i])), 12); } __except (EXCEPTION_EXECUTE_HANDLER) { have[i] = false; } }
    }
    char in[200];
    size_t u = size_t(snprintf(in, sizeof in, "group=%08X pos=%08X rot=%08X scale=%08X t=%08X tracks=", grp, out3[0], out3[1], out3[2], tb));
    Hex(in + u, sizeof in - u, Rd32(grp + 0x10), 9);
    CallExe(f, g_poseOrig, 4, 0);
    ad::Region reg[4];
    int nr = 0;
    for (int i = 0; i < 3; ++i) if (have[i]) reg[nr++] = ad::Region{out3[i], out3[i] + 12, reinterpret_cast<uint8_t*>(cp.v[i])};
    reg[nr++] = ad::Region{0x10000u, 0xFFFFFFFFu, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(0x10000u))};
    const float t = BF(tb);
    auto run = [&] { if (pc == 2) ad_sample_pose_pc53(reg, nr, grp, out3[0], out3[1], out3[2], t); else ad_sample_pose(reg, nr, grp, out3[0], out3[1], out3[2], t); };
    const int rr = RunPort(run);
    if (rr != 0) { _InterlockedIncrement(&s.fault); Skip(s, SK_OTHER); return; }
    _InterlockedIncrement(&s.cmp);
    char out[300];
    size_t used = 0;
    out[0] = 0;
    int bad = 0;
    for (int i = 0; i < 3; ++i) {
        if (!have[i]) continue;
        for (int k = 0; k < 3; ++k) {
            const u32 e = Rd32(out3[i] + 4u * u32(k)), p = FB(cp.v[i][k]);
            if (e != p) { ++bad; if (used + 32 < sizeof out) used += size_t(snprintf(out + used, sizeof out - used, " %08X:%08X/%08X", out3[i] + 4u * u32(k), e, p)); }
        }
    }
    if (bad) Diff(kTag, s, pc, in, out);
}
BSPSH_ENTRY(PoseEntry, PoseBody, 16, BSPSH_NOFLD)

// ------------------------------------------------------------------ block 0x7DE3A0 thiscall(block, dt) RET 4 (vtable slot)
void __cdecl BlockBody(Frame* f) {
    FnStat& s = g_st[F_BLOCK];
    const void* fn = reinterpret_cast<const void*>(static_cast<uintptr_t>(kBlockFn));
    bool sampled;
    const int pc = BeginCall(s, sampled);
    if (pc < 0 || !sampled) { CallExe(f, fn, 1, 0); return; }
    if (!X87Ok(F_BLOCK)) { Skip(s, SK_X87); CallExe(f, fn, 1, 0); return; }
    const u32 blk = f->ecx, dtb = f->a[0];
    struct { alignas(16) uint8_t b[0x90]; } cp;
    bool ok = blk >= 0x10000;
    if (ok) { __try { memcpy(cp.b, reinterpret_cast<const void*>(static_cast<uintptr_t>(blk)), 0x80); } __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; } }
    if (!ok) { Skip(s, SK_UNREAD); CallExe(f, fn, 1, 0); return; }
    char in[320];   // 52 chars of header + 28 dwords (260 cut the dump after 23: channel 60h speed / stamp were missing)
    const size_t u = size_t(snprintf(in, sizeof in, "block=%08X dt=%08X clock=%08X [10..7C]=", blk, dtb, Rd32(0xF876A4)));
    Hex(in + u, sizeof in - u, blk + 0x10, 28);
    CallExe(f, fn, 1, 0);
    ad::Region reg[2] = {{blk, blk + 0x80, cp.b}, {0x10000u, 0xFFFFFFFFu, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(0x10000u))}};
    const float dt = BF(dtb);
    auto run = [&] { if (pc == 2) ad_block_step_pc53(reg, 2, blk, dt); else ad_block_step(reg, 2, blk, dt); };
    if (RunPort(run) != 0) { _InterlockedIncrement(&s.fault); Skip(s, SK_OTHER); return; }
    _InterlockedIncrement(&s.cmp);
    char out[300];
    size_t used = 0;
    out[0] = 0;
    int bad = 0;
    static const u32 kF[][2] = {{0x11, 1}, {0x2C, 4}, {0x30, 1}, {0x40, 4}, {0x48, 4}, {0x4C, 1}, {0x5C, 4}, {0x64, 4}, {0x68, 1}, {0x78, 4}};
    for (const auto& b : kF) {
        u32 e = 0, p = 0;
        __try { memcpy(&e, reinterpret_cast<const void*>(static_cast<uintptr_t>(blk + b[0])), b[1]); } __except (EXCEPTION_EXECUTE_HANDLER) {}
        memcpy(&p, cp.b + b[0], b[1]);
        if (e != p) { ++bad; if (used + 32 < sizeof out) used += size_t(snprintf(out + used, sizeof out - used, " %08X:%08X/%08X", blk + b[0], e, p)); }
    }
    if (bad) Diff(kTag, s, pc, in, out);
}
BSPSH_ENTRY(BlockEntry, BlockBody, 4, BSPSH_NOFLD)

// ------------------------------------------------------------------ install / report
void ReportAll() { for (const FnStat& s : g_st) if (s.calls) LogStat(kTag, s); }
DWORD WINAPI ReportThread(void*) {
    for (;;) { Sleep(DWORD(g_reportS) * 1000u); ReportAll(); }
}
void __cdecl AtExit() { ReportAll(); }

// opt_release_preset (claude2 09/12, CHUA THU): false = entry hook only, none of the 14 call-site recorders inside 0x7C6820
// (anim_replace.cpp sets it for replace=1 + check_every=0 + [animdrive] recorders=0: nothing would ever be recorded).
bool g_recorders = true;
bool InstallDrive() {
    if (!g_recorders) {   // has_2f target still needed by the replace port (Has2fLive)
        if (*reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(kSiteHas2f)) != 0xE8) { Log("animdrive: %08X is not a call - drive not hooked", kSiteHas2f); return false; }
        g_has2f = CallTarget(kSiteHas2f);
        void* t0 = bspshadow::Trampoline(kDrive, kOrigDrive, 7);
        if (!t0) return false;
        g_driveOrig = t0;
        Log("animdrive: drive entry only, no call-site recorders (replace without checks)");
        return HookJmpCounted("animdrive drive 0x7C6820", kDrive, kOrigDrive, 7, reinterpret_cast<const void*>(&DriveEntry), &g_st[F_DRIVE].calls);
    }
    // sites first: their thunks only forward until the entry hook sets a Ctx
    for (const SiteDef& d : kSites) {
        const void* t = ThunkFor(d.retn, d.fpu);
        if (!t || !Retarget("animdrive drive site", d.site, d.target, t)) return false;
    }
    uint8_t p38a[11] = {0x8D, 0x8D, 0x2C, 0x07, 0x00, 0x00, 0xE8};
    uint8_t p38b[11] = {0x8D, 0x8D, 0x2C, 0x07, 0x00, 0x00, 0xE8};
    uint8_t p48[11] = {0x8B, 0xCE, 0xE8, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90};
    const int32_t r38a = int32_t(reinterpret_cast<uintptr_t>(&Rec38a) - (kSite38a + 11));
    const int32_t r38b = int32_t(reinterpret_cast<uintptr_t>(&Rec38b) - (kSite38b + 11));
    const int32_t r48 = int32_t(reinterpret_cast<uintptr_t>(&Rec48) - (kSite48 + 7));
    memcpy(p38a + 7, &r38a, 4);
    memcpy(p38b + 7, &r38b, 4);
    memcpy(p48 + 3, &r48, 4);
    g_has2f = CallTarget(kSiteHas2f);
    if (*reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(kSiteHas2f)) != 0xE8) { Log("animdrive: %08X is not a call - drive not hooked", kSiteHas2f); return false; }
    if (!Patch("animdrive vcall 38h #1", kSite38a, kOrig38a, p38a, 11) || !Patch("animdrive vcall 48h + 0x7C1180", kSite48, kOrig48, p48, 11) ||
        !Patch("animdrive vcall 38h #2", kSite38b, kOrig38b, p38b, 11) || !Retarget("animdrive has_2f", kSiteHas2f, g_has2f, reinterpret_cast<const void*>(&RecHas2f)))
        return false;
    void* t = bspshadow::Trampoline(kDrive, kOrigDrive, 7);
    if (!t) return false;
    g_driveOrig = t;
    return HookJmpCounted("animdrive drive 0x7C6820", kDrive, kOrigDrive, 7, reinterpret_cast<const void*>(&DriveEntry), &g_st[F_DRIVE].calls);
}
bool InstallPose() {
    void* t = bspshadow::Trampoline(kPose, kOrigPose, 6);
    if (!t) return false;
    g_poseOrig = t;
    return HookJmpCounted("animdrive pose 0xB77220", kPose, kOrigPose, 6, reinterpret_cast<const void*>(&PoseEntry), &g_st[F_POSE].calls);
}
bool InstallBlock() {
    const u32 now = reinterpret_cast<uintptr_t>(&BlockEntry);
    uint8_t orig[4], want[4];
    const u32 fn = kBlockFn;
    memcpy(orig, &fn, 4);
    memcpy(want, &now, 4);
    return Patch("animdrive block slot 0xD08638", kBlockSlot, orig, want, 4);
}
}  // namespace

void Install() {
    char mode[16] = {};
    IniString("animdrive", "mode", "shadow", mode, sizeof mode);
    if (_stricmp(mode, "shadow") != 0) Log("animdrive: mode=%s not available (shadow only in this build) - shadow used", mode);
    g_reportS = IniInt("animdrive", "report_s", 60);
    if (g_reportS < 1) g_reportS = 1;
    g_st[F_DRIVE].every = IniInt("animdrive", "every_drive", 4);
    g_st[F_POSE].every = IniInt("animdrive", "every_pose", 16);
    g_st[F_BLOCK].every = IniInt("animdrive", "every_block", 1);
    const bool d = IniInt("animdrive", "drive", 1) && InstallDrive();
    const bool p = IniInt("animdrive", "pose", 1) && InstallPose();
    const bool b = IniInt("animdrive", "block", 1) && InstallBlock();
    if (d || p || b) { CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr)); atexit(&AtExit); }
    Log("animdrive: shadow on: drive %s, pose %s, block %s (has_2f target %08X%s; every %ld/%ld/%ld, report %d s)", d ? "hooked" : "OFF",
        p ? "hooked" : "OFF", b ? "hooked" : "OFF", g_has2f, g_has2f == 0x7B91C0 ? " vanilla" : g_has2f ? " WINGSWEEP2" : "",
        g_st[F_DRIVE].every, g_st[F_POSE].every, g_st[F_BLOCK].every, g_reportS);
}
}  // namespace ultra::animdrive
