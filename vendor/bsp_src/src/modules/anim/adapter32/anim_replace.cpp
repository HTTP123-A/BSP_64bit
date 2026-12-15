// [animdrive] REPLACE mode (claude2 replace_phys, 09/12/2026), built ON the shadow of anim_shadow.cpp (shadow_phys_new):
// this TU includes anim_shadow.cpp unchanged (its Install renamed by a macro) and REPLACES it in CMakeLists (one TU, not
// both: Has2fLive would be defined twice). replace=0 (default): exactly the shadow of anim_shadow.cpp.
//   bsp_ultra.ini
//   [animdrive]
//   enabled=0          ; 1 = install (main.cpp)
//   replace=0          ; 1 = the C++ port does drive / pose / block, the exe function body does not run
//   check_every=64     ; replace=1: call 1, N+1, 2N+1 ... of each function runs the shadow (exe + port on copies, compared)
//   fallback=1         ; a checked call with a difference -> that function runs the exe for the rest of the process
//   drive=1 pose=1 block=1 report_s=60 every_*   (as in anim_shadow.cpp; replace=1 forces every_* = 1 for the checks)
// Replace (game memory written directly by the port, ad::Mem identity = nullptr / 0 regions, like ad_*_auto):
//   drive 0x7C6820  ad_drive[_pc53] with LIVE hooks: the 12 child calls go to the exe functions in exe order with the exe's
//                   ECX / stack args (0x956600, 0x7E27B0, vcall [[plane+72Ch]+38h] x2, 0x42E740 x1..3, 0xB70490, vcall
//                   [[esi]+48h], 0x7C1180, 0x7DE9A0, has_2f through the call target in memory (WINGSWEEP2 stub 0x1251940 or
//                   0x7B91C0, Has2fLive: BL in/out), 0x7C4DD0, 0x414DB0, 0x7C3700). Writes plane A18/A1C/A24/A28 (float),
//                   C0C/C1C/C34/C48 (byte), actuator block +11h and channel +1/+4/+8 (exactly the exe's stores).
//   pose  0xB77220  ad_sample_pose[_pc53]: 9 tracks -> the 3 output vectors (no child call).
//   block 0x7DE3A0  ad_block_step[_pc53] (vtable slot 0xD08638): 3 channels +4/+8/+18h, block +11h. [actuator] hooks inside
//                   0x7DE3A0 are not reached by a replaced call (same law, actuator_core); checks / exe calls still use them.
// Registers: entries are the BSPSH_ENTRY naked thunks; a replaced call returns the caller's own EAX/ECX/EDX/XMM0-7 (the exe
// functions are void; drive / block are called through vtables only, pose from 0xB773F5 which reads nothing after the
// call: callsite_regs.txt / callsite_regs_xmm.txt), EBX/ESI/EDI/EBP/ESP/x87 as the exe leaves them.
// Preconditions (else the exe runs, counted "precondition"): the x87 room of the shadow (X87Ok: a caller with more x87
// values in use than the EXE function tolerates gets the exe, whose own result is the overflow one).
// CHUA THU trong game. Offline: MOD\agents\claude2\replace_phys\tools\replace_phys_selftest.cpp.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#define Install InstallShadowOnly_   // anim_shadow.cpp's Install (shadow hooks + report thread), called by Install below
#include "anim_shadow.cpp"
#undef Install
#include "replace_gate.h"

namespace ultra::animdrive {
namespace {
using bsprep::RepFn;

bool g_replace;
RepFn g_rep[F_N] = {{"drive"}, {"pose"}, {"block"}};

// ------------------------------------------------------------------ live hooks of ad_drive (replace)
inline u32 Vfn(u32 obj, u32 slot) { return *reinterpret_cast<const u32*>(static_cast<uintptr_t>(*reinterpret_cast<const u32*>(static_cast<uintptr_t>(obj)) + slot)); }
void L_base(void*, u32 plane, float dt) { const u32 a = FB(dt); CallGuest(0x956600, plane, 0, &a, 1); }
void L_e80(void*, u32 obj, float dt) { const u32 a = FB(dt); CallGuest(0x7E27B0, obj, 0, &a, 1); }
uint8_t L_v38(void*, u32 obj) { return uint8_t(CallGuest(Vfn(obj, 0x38), obj, 0, nullptr, 0)); }
u32 L_42e740(void*) { return CallGuest(0x42E740, 0, 0, nullptr, 0); }
u32 L_b70490(void*, u32 obj) { return CallGuest(0xB70490, obj, 0, nullptr, 0); }
u32 L_v48(void*, u32 obj) { return CallGuest(Vfn(obj, 0x48), obj, 0, nullptr, 0); }
void L_7c1180(void*, u32 self, float* out4, u32 a) {
    const u32 args[2] = {u32(uintptr_t(out4)), a};
    CallGuest(kF7C1180, self, 0, args, 2);
}
void L_select(void*, u32 block) { CallGuest(0x7DE9A0, block, 0, nullptr, 0); }
uint8_t L_has2f(void*, u32 plane, uint8_t* bay) { return Has2fLive(plane, bay); }
void L_7c4dd0(void*, u32 plane, float dt) { const u32 a = FB(dt); CallGuest(0x7C4DD0, plane, 0, &a, 1); }
void L_414db0(void*, u32 plane) { CallGuest(0x414DB0, plane, 0, nullptr, 0); }
void L_7c3700(void*, u32 plane) { CallGuest(0x7C3700, plane, 0, nullptr, 0); }
const AdDriveHooks kLive{nullptr, &L_base, &L_e80, &L_v38, &L_42e740, &L_b70490, &L_v48, &L_7c1180, &L_select, &L_has2f,
                         &L_7c4dd0, &L_414db0, &L_7c3700};

// a checked call: the shadow body of anim_shadow.cpp (exe + port on copies); differ = it counted a difference
template <class B>
void Check(int fn, Frame* f, B body) {
    FnStat& s = g_st[fn];
    const long d0 = s.diff, c0 = s.cmp;
    body(f);
    bsprep::Checked(kTag, g_rep[fn], s.cmp != c0, s.diff != d0);
}

// ------------------------------------------------------------------ entries (replace=1)
void __cdecl DriveRBody(Frame* f) {
    RepFn& r = g_rep[F_DRIVE];
    const int pc = bspshadow::PcClass();
    switch (bsprep::Choose(r, pc)) {
    case bsprep::PATH_EXE: CallExe(f, g_driveOrig, 1, 0); return;
    case bsprep::PATH_CHECK: Check(F_DRIVE, f, &DriveBody); return;
    default: break;
    }
    if (!X87Ok(F_DRIVE)) { bsprep::Pre(r); CallExe(f, g_driveOrig, 1, 0); return; }
    const float dt = BF(f->a[0]);
    if (pc == 2) ad_drive_pc53(nullptr, 0, f->ecx, dt, &kLive);
    else ad_drive(nullptr, 0, f->ecx, dt, &kLive);
    bsprep::Done(r, pc);
}
BSPSH_ENTRY(DriveREntry, DriveRBody, 4, BSPSH_NOFLD)

void __cdecl PoseRBody(Frame* f) {
    RepFn& r = g_rep[F_POSE];
    const int pc = bspshadow::PcClass();
    switch (bsprep::Choose(r, pc)) {
    case bsprep::PATH_EXE: CallExe(f, g_poseOrig, 4, 0); return;
    case bsprep::PATH_CHECK: Check(F_POSE, f, &PoseBody); return;
    default: break;
    }
    if (!X87Ok(F_POSE)) { bsprep::Pre(r); CallExe(f, g_poseOrig, 4, 0); return; }
    const float t = BF(f->a[3]);
    if (pc == 2) ad_sample_pose_pc53(nullptr, 0, f->ecx, f->a[0], f->a[1], f->a[2], t);
    else ad_sample_pose(nullptr, 0, f->ecx, f->a[0], f->a[1], f->a[2], t);
    bsprep::Done(r, pc);
}
BSPSH_ENTRY(PoseREntry, PoseRBody, 16, BSPSH_NOFLD)

void __cdecl BlockRBody(Frame* f) {
    RepFn& r = g_rep[F_BLOCK];
    const int pc = bspshadow::PcClass();
    const void* fn = reinterpret_cast<const void*>(static_cast<uintptr_t>(kBlockFn));
    switch (bsprep::Choose(r, pc)) {
    case bsprep::PATH_EXE: CallExe(f, fn, 1, 0); return;
    case bsprep::PATH_CHECK: Check(F_BLOCK, f, &BlockBody); return;
    default: break;
    }
    if (!X87Ok(F_BLOCK)) { bsprep::Pre(r); CallExe(f, fn, 1, 0); return; }
    const float dt = BF(f->a[0]);
    if (pc == 2) ad_block_step_pc53(nullptr, 0, f->ecx, dt);
    else ad_block_step(nullptr, 0, f->ecx, dt);
    bsprep::Done(r, pc);
}
BSPSH_ENTRY(BlockREntry, BlockRBody, 4, BSPSH_NOFLD)

int g_repReportS = 60;
DWORD WINAPI RepReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_repReportS) * 1000u);
        for (const RepFn& r : g_rep) if (r.seq || r.exe || r.other) bsprep::LogRep(kTag, r);
    }
}
template<int Id> bool ReadReplacementCalls(unsigned long long& n) {
    const RepFn& r = g_rep[Id];
    n = static_cast<unsigned long long>(static_cast<unsigned long>(r.seq)) + static_cast<unsigned long>(r.exe) + static_cast<unsigned long>(r.other);
    return true;
}
void __cdecl RepAtExit() { for (const RepFn& r : g_rep) if (r.seq || r.exe || r.other) bsprep::LogRep(kTag, r); }
}  // namespace

void Install() {
    g_replace = IniInt("animdrive", "replace", 0) != 0;
    const long every = IniInt("animdrive", "check_every", 64);
    // opt_release_preset (claude2 09/12, CHUA THU): replace with no checks never records a call -> [animdrive] recorders=0
    // (preset=release) leaves the 14 call sites inside 0x7C6820 as the exe has them. Shadow (replace=0) always needs them.
    g_recorders = !(g_replace && every <= 0 && IniInt("animdrive", "recorders", 1) == 0);
    InstallShadowOnly_();   // shadow hooks (entries, call-site recorders, slot) + its report thread: the checks use them
    if (!g_replace) return;
    bsprep::g_fallback = IniInt("animdrive", "fallback", 1) != 0;
    g_repReportS = g_reportS;
    for (int i = 0; i < F_N; ++i) { g_rep[i].every = every < 0 ? 0 : every; g_st[i].every = 1; }   // a check always compares
    const bool d = IniInt("animdrive", "drive", 1) &&
                   bsprep::Repoint("animdrive replace drive", kDrive, reinterpret_cast<const void*>(&DriveEntry), reinterpret_cast<const void*>(&DriveREntry));
    const bool p = IniInt("animdrive", "pose", 1) &&
                   bsprep::Repoint("animdrive replace pose", kPose, reinterpret_cast<const void*>(&PoseEntry), reinterpret_cast<const void*>(&PoseREntry));
    const bool b = IniInt("animdrive", "block", 1) &&
                   bsprep::RepointSlot("animdrive replace block", kBlockSlot, u32(reinterpret_cast<uintptr_t>(&BlockEntry)), u32(reinterpret_cast<uintptr_t>(&BlockREntry)));
    if (!d && !g_recorders && IniInt("animdrive", "drive", 1))   // the shadow DriveEntry stays in place without recorders
        Log("animdrive: WARNING drive replace not installed and recorders off: drive shadow samples will count differences (use [ultra] preset=test)");
    if (d) RegisterCalls("animdrive", kDrive, g_rep[F_DRIVE].name, nullptr, &ReadReplacementCalls<F_DRIVE>);
    if (p) RegisterCalls("animdrive", kPose, g_rep[F_POSE].name, nullptr, &ReadReplacementCalls<F_POSE>);
    if (d || p || b) { CloseHandle(CreateThread(nullptr, 0, &RepReportThread, nullptr, 0, nullptr)); atexit(&RepAtExit); }
    Log("animdrive: REPLACE on: drive %s, pose %s, block %s (C++ result used; shadow check every %ld calls, fallback %d; PC24/PC53, other CW -> exe)",
        d ? "replaced" : "OFF", p ? "replaced" : "OFF", b ? "replaced" : "OFF", every, int(bsprep::g_fallback));
}
}  // namespace ultra::animdrive
