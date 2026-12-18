// SUBAI (08/12, session L, A2 / B8 sprint S0, MOD\migrate\ai\A2_SUB_SPEC.md): shadow of the submarine air supply 0x855250 and
// crush depth 0x8551C0 against the C++ core (src\shared\sub_core.*, bit-exact with the exe bytes at PC24 in Unicorn:
// MOD\migrate\ai\a2_sub\harness_a2.py, 6000 + 6000 cases, 6/6 mutations caught). The submarine tick calls them with call rel32 at
// 0x85591C (air) and 0x85592B (crush); both calls are pointed at wrappers that read the inputs, run the original and compare.
// Settings block = 0x424C40() (getter; +4ACh damage/s, +4B0h depth, +4B8h warn, +4BCh need, +4C0h enough).
// A step whose pose is not clean (unit+C8h == 0: the original refreshes hullY first) is counted, not compared.
// Dive law 0x936DC0 (controller vtable slot 0xD196EC, only caller; core sub_dive, harness_dive.py 20000 cases 0 diff, 15/15
// mutations): the hydraulics call inside it (call 0x9329C0 at 0x936DF8) is pointed at DiveSnap, which runs 0x9329C0 and then reads
// every input the rest of the function uses (body velocities from the caller's own locals); the slot wrapper runs the original
// and compares +1270h/+1274h/+1278h/+126Ch, ctrl+398h and the ring slot, and separately the written body velocities.
//   [subai]
//   enabled=1
//   dive=1          ; default 1
//   replace=0       ; 1: the C++ core does the work, the exe function is not called (below). Default 0 = shadow as before.
//   check_every=64  ; replace=1: every n-th call per function runs the shadow (exe + compare); a difference -> exe for good
//
// REPLACE (08/12 claude2 MOD\agents\claude2\ai_replace, CHUA THU in game; native selftest ai_replace_selftest.cpp maps the
// vanilla exe and compares every written byte, the stub call sequence and EBX/ESI/EDI/EBP/ESP/x87 with the exe):
//  - x87 precision of the calling thread: PC24 -> core, PC53 (CW 027F) -> core _pc53, any other -> exe (counted).
//  - air 0x855250 writes unit+127Ch (float) and unit+1281h (byte). The C++ path writes exactly these. A step where the exe
//    would call 0x9771E0 (air critical), 0x977050 (air low) or vtable[70h](1) (destroy) or 0x414DB0 (pose not clean) goes
//    to the exe (decided by the core on the inputs before anything is written).
//  - crush 0x8551C0 writes unit+1284h. A step that reaches the depth damage (vtable[1ACh] + 0x977370) or the pose refresh
//    0x414DB0 goes to the exe.
//  - dive 0x936DC0: the C++ path does what the exe does around the law: own body getters 0xC31F40 / 0xC31F20 / 0xC32000
//    (before the hydraulics, like the exe's locals), hydraulics 0x9329C0, ring slot 2.0 / -1.0, 0x8522C0 (only when
//    needAir == 0), 0x927F10 (only when unit+740h is set and the sea class is not 8), body [unit+1018h]+2Ch getters
//    0xC32000 / 0xC31F40, 0x80FC30, unit vtable[34h], then the core, then it writes ring slot +844h/+848h, unit+1270h,
//    +1274h, +1278h, +126Ch, ctrl+398h and calls the exe setters 0xC37E50 (linear) / 0xC37E20 (angular) with the C++
//    values, in the exe's order. When a precondition fails after the hydraulics ran (pose not clean, band outside 0..3,
//    a null pointer), the exe runs the rest: HydroSnap then skips 0x9329C0 and hands the exe the pre-hydraulics locals.
//  - callers read no register after these calls (MOD\migrate\logic64\tools\callsite_regs.py + XMM: 0x85591C / 0x85592B
//    read nothing; the dive slot is a void virtual), so EAX/ECX/EDX are not reproduced for them.
#include <cstring>
#include <intrin.h>
#include "ultra.h"
#include "sub_core.h"

namespace ultra::subai {
namespace {
constexpr uintptr_t kSiteAir = 0x85591C, kAir = ::game::exe::fn::submarineUnit::stepAirSupply, kSiteCrush = 0x85592B, kCrush = ::game::exe::fn::submarineUnit::stepCrushDepthDamage, kSettings = ::game::exe::fn::settings::get;
using StepFn = void(__thiscall*)(uint8_t* unit, float dt);
using SettingsFn = uint8_t* (*)();
const auto AirOrig = reinterpret_cast<StepFn>(kAir);
const auto CrushOrig = reinterpret_cast<StepFn>(kCrush);
const auto Settings = reinterpret_cast<SettingsFn>(kSettings);
volatile long g_air, g_airDiff, g_crush, g_crushDiff, g_unclean, g_unread;
volatile long g_dive, g_diveDiff, g_diveBody, g_diveSkip, g_diveOrphan;
DWORD g_diveTid;   // thread of the last dive call (diag: device thread vs simulation thread)
volatile long g_dive53, g_dive53Diff;   // dive calls at x87 PC53 (worker threads start at 027F, checked with sub_dive_pc53); PC64 calls that differ (no core variant)
volatile long g_cw[4];   // 08/12 diag: x87 precision control seen at 0x9329C0 inside the dive law: [0] PC24, [1] reserved, [2] PC53, [3] PC64
DWORD g_sumAt;

// ---- replace mode state (see the header)
enum Fn { kFnAir, kFnCrush, kFnDive };
enum Route { kShadow, kReplace, kCheck, kExe };
const char* const kFnName[3] = {"air", "crush", "dive"};
bool g_replace;
int g_checkEvery = 64;
volatile long g_off[3];                 // 1 = a checked call differed: this function runs the exe for the rest of the process
volatile long g_seq[3];
volatile long g_rep[3], g_fallback, g_otherPc, g_check, g_checkDiff;

void Summary() {
    const DWORD now = GetTickCount();
    if (now - g_sumAt < ultra::ReportMs()) return;   // 09/12: [ultra] report_s, 0 at exit flush
    g_sumAt = now;
    Log("subai: air calls %ld DIFF %ld; crush calls %ld DIFF %ld; unclean pose %ld; unread %ld; dive calls %ld DIFF %ld body DIFF %ld skipped %ld orphan %ld; x87 PC24 %ld PC53 %ld PC64 %ld thread %lu; PC53 dive calls %ld (core_pc53); PC64 differ %ld",
        g_air, g_airDiff, g_crush, g_crushDiff, g_unclean, g_unread, g_dive, g_diveDiff, g_diveBody, g_diveSkip, g_diveOrphan, g_cw[0], g_cw[2], g_cw[3], g_diveTid, g_dive53, g_dive53Diff);
    if (g_replace)
        Log("subai: replace air %ld crush %ld dive %ld by C++, exe fallback %ld, check %ld differ %ld (other x87 CW %ld; back to exe: air %ld crush %ld dive %ld)",
            g_rep[kFnAir], g_rep[kFnCrush], g_rep[kFnDive], g_fallback, g_check, g_checkDiff, g_otherPc, g_off[kFnAir], g_off[kFnCrush], g_off[kFnDive]);
}
void Comp(ultra::CompStats& s) {   // 09/12 COMP line
    if (g_replace) { s.calls = g_rep[kFnAir] + g_rep[kFnCrush] + g_rep[kFnDive]; s.fallback = g_fallback; s.bad = g_checkDiff; s.mode = "replace"; }
    else { s.calls = g_air + g_crush + g_dive; s.bad = g_airDiff + g_crushDiff + g_diveDiff + g_diveBody; s.mode = "shadow"; }
}

int PcMode() {
    uint16_t cw = 0;
    __asm { fnstcw cw }
    return (cw >> 8) & 3;
}
// replace=1: which path this call takes. pc = x87 precision control of the calling thread (0 PC24, 2 PC53).
Route RouteFor(Fn fn, int& pc) {
    if (!g_replace) return kShadow;
    if (g_off[fn]) { InterlockedIncrement(&g_fallback); return kExe; }
    pc = PcMode();
    if (pc != 0 && pc != 2) { InterlockedIncrement(&g_otherPc); InterlockedIncrement(&g_fallback); return kExe; }
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq[fn]) % g_checkEvery == 0) return kCheck;
    return kReplace;
}
void CheckDone(Fn fn, bool differ) {
    InterlockedIncrement(&g_check);
    if (!differ) return;
    InterlockedIncrement(&g_checkDiff);
    if (InterlockedExchange(&g_off[fn], 1) == 0)
        Log("subai: replace %s: a checked call differs from the exe, %s runs the exe for the rest of the process", kFnName[fn], kFnName[fn]);
}
template <class T> void Put(uint8_t* p, const T& v) {   // write only bytes that change (same final memory as the exe)
    if (memcmp(p, &v, sizeof v) != 0) memcpy(p, &v, sizeof v);
}

bool ReadAir(uint8_t* u, SubAirIo& io) {
    __try {
        const uint8_t* cls = Field<uint8_t*>(u, 0x538);
        const uint8_t* st = Settings();
        if (!Ptr(cls) || !Ptr(st)) return false;
        io = SubAirIo{Field<float>(u, 0x1204), Field<float>(u, 0x100), Field<float>(u, 0x127C), Field<float>(cls, 0x838), Field<float>(cls, 0x83C),
                      Field<float>(st, 0x4B8), Field<float>(st, 0x4BC), Field<float>(st, 0x4C0), u[0x1281], u[0x1280], u[0x5D], 0, 0, 0};
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool ReadCrush(uint8_t* u, SubCrushIo& io) {
    __try {
        const uint8_t* st = Settings();
        if (!Ptr(st)) return false;
        io = SubCrushIo{Field<float>(u, 0x1284), Field<float>(u, 0x100), Field<float>(st, 0x4B0), Field<float>(st, 0x4AC), 0, 0, 0.0f};
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool Clean(const uint8_t* u) {
    __try { return u[0xC8] != 0; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// replace: true = done by C++ (unit+127Ch / +1281h written); false = nothing written, the caller runs the exe
bool AirReplace(uint8_t* u, float dt, int pc) {
    SubAirIo io{};
    if (!ReadAir(u, io) || !Clean(u)) return false;
    const SubAirIo in = io;
    if (pc == 2) sub_air_pc53(&io, dt); else sub_air(&io, dt);
    if (io.critical || io.low || io.destroy) return false;     // the exe calls 0x9771E0 / 0x977050 / vtable[70h] mid-way
    Put(u + 0x127C, io.air);
    if (io.needAir != in.needAir) u[0x1281] = io.needAir;
    return true;
}
bool CrushReplace(uint8_t* u, float dt) {
    SubCrushIo io{};
    if (!ReadCrush(u, io)) return false;
    const float acc = dt + io.acc;                             // = the core's first step: does 0x8551C0 reach the depth test?
    if (acc > 1.0f && !Clean(u)) return false;                 // the exe refreshes the pose (0x414DB0) there
    sub_crush(&io, dt);                                        // same bits at PC24 and PC53 (sub_core.h)
    if (io.damaged) return false;                              // vtable[1ACh](damage) + 0x977370: exe
    Put(u + 0x1284, io.acc);
    return true;
}

void AirShadow(uint8_t* u, float dt, bool check) {
    SubAirIo io{};
    const bool ok = ReadAir(u, io);
    const bool clean = ok && u[0xC8] != 0;
    AirOrig(u, dt);
    InterlockedIncrement(&g_air);
    if (!ok) { InterlockedIncrement(&g_unread); return; }
    if (!clean) { InterlockedIncrement(&g_unclean); return; }
    uint16_t acw = 0;
    __asm { fnstcw acw }
    if (((acw >> 8) & 3) == 2) sub_air_pc53(&io, dt); else sub_air(&io, dt);
    const float air = Field<float>(u, 0x127C);
    const bool differ = memcmp(&air, &io.air, 4) != 0 || u[0x1281] != io.needAir;
    if (differ) {
        const long k = InterlockedIncrement(&g_airDiff);
        if (k <= 20) Log("subai: air DIFF #%ld unit %p: game air %.7g needAir %u, core %.7g / %u (crit %u low %u destroy %u)", k, static_cast<void*>(u),
                         static_cast<double>(air), u[0x1281], static_cast<double>(io.air), io.needAir, io.critical, io.low, io.destroy);
    }
    if (check) CheckDone(kFnAir, differ);
}
void __fastcall AirHook(uint8_t* u, void*, float dt) {
    int pc = 0;
    const Route r = RouteFor(kFnAir, pc);
    if (r == kReplace) {
        if (AirReplace(u, dt, pc)) InterlockedIncrement(&g_rep[kFnAir]);
        else { InterlockedIncrement(&g_fallback); AirOrig(u, dt); }
    } else if (r == kExe) {
        AirOrig(u, dt);
    } else {
        AirShadow(u, dt, r == kCheck);
    }
    Summary();
}
void CrushShadow(uint8_t* u, float dt, bool check) {
    SubCrushIo io{};
    const bool ok = ReadCrush(u, io);
    const bool clean = ok && u[0xC8] != 0;
    CrushOrig(u, dt);
    InterlockedIncrement(&g_crush);
    if (!ok) { InterlockedIncrement(&g_unread); return; }
    if (!clean) { InterlockedIncrement(&g_unclean); return; }
    sub_crush(&io, dt);
    const float acc = Field<float>(u, 0x1284);
    const bool differ = memcmp(&acc, &io.acc, 4) != 0;
    if (differ) {
        const long k = InterlockedIncrement(&g_crushDiff);
        if (k <= 20) Log("subai: crush DIFF #%ld unit %p: game acc %.7g, core %.7g (damage %u %.7g)", k, static_cast<void*>(u), static_cast<double>(acc),
                         static_cast<double>(io.acc), io.damaged, static_cast<double>(io.damage));
    }
    if (check) CheckDone(kFnCrush, differ);
}
void __fastcall CrushHook(uint8_t* u, void*, float dt) {
    int pc = 0;
    const Route r = RouteFor(kFnCrush, pc);
    if (r == kReplace) {
        if (CrushReplace(u, dt)) InterlockedIncrement(&g_rep[kFnCrush]);
        else { InterlockedIncrement(&g_fallback); CrushOrig(u, dt); }
    } else if (r == kExe) {
        CrushOrig(u, dt);
    } else {
        CrushShadow(u, dt, r == kCheck);
    }
    Summary();
}

// ---- dive law 0x936DC0 ----
constexpr uintptr_t kSlotDive = ::game::exe::var::rdata::slotDive, kDive = ::game::exe::fn::ships::BSP_SubmarineController_StepDepthPhysics, kSiteHydro = 0x936DF8, kHydro = ::game::exe::fn::other::BSP_UnitController_ApplyHydroForces;
using GetVecFn = float*(__thiscall*)(void* body, float* out);
using SetVecFn = void*(__thiscall*)(void* body, const float* v);
using GetMatFn = float*(__thiscall*)(void* body);
using BoolFn = bool(__thiscall*)(void* unit);
using SeaFn = bool(__thiscall*)(void* obj, int cls);
using FloatFn = float(__thiscall*)(void* unit);
const auto Hydro = reinterpret_cast<StepFn>(kHydro);
const auto GetLin = reinterpret_cast<GetVecFn>(0xC31F40);
const auto GetAng = reinterpret_cast<GetVecFn>(0xC31F20);
const auto GetMat = reinterpret_cast<GetMatFn>(0xC32000);
const auto SetLin = reinterpret_cast<SetVecFn>(0xC37E50);
const auto SetAng = reinterpret_cast<SetVecFn>(0xC37E20);
const auto NeedAirFn = reinterpret_cast<BoolFn>(0x8522C0);
const auto SeaClass = reinterpret_cast<SeaFn>(0x927F10);
const auto SpeedRef = reinterpret_cast<FloatFn>(0x80FC30);
StepFn g_diveOrig;
struct DiveSnap { uint8_t* ctrl; bool ok; SubDiveIo io; float dt; uint16_t cw; };
thread_local DiveSnap g_snap;   // per thread: the dive law runs on several game worker threads (SUBAI_DIVE_DIAG 08/12, 10 thread ids)
// replace: the exe finishes a call whose hydraulics the C++ path already ran: HydroSnap skips 0x9329C0 and writes these
// pre-hydraulics values into the exe's locals (lin +40h, ang +34h, rotation pointer +30h), as its own getters had left them.
struct DiveInject { bool on; float lin[3], ang[3]; const float* m; };
thread_local DiveInject g_inject;
thread_local bool g_noSnap;     // replace: exe calls that are not compared skip the input snapshot (no extra getter calls)

bool ReadDive(uint8_t* ctrl, const uint8_t* frame, SubDiveIo& io) {
    __try {
        uint8_t* u = Field<uint8_t*>(ctrl, 0x1C);
        const uint8_t* cls = Ptr(u) ? Field<uint8_t*>(u, 0x538) : nullptr;
        if (!Ptr(u) || !Ptr(cls) || u[0xC8] == 0) return false;          // unclean pose: original refreshes hullY first
        const int32_t band = Field<int32_t>(u, 0x1268);
        if (band < 0 || band > 3) return false;
        io = SubDiveIo{};
        memcpy(io.ang, frame + 0x34, 12);                                // caller locals, read before 0x9329C0
        memcpy(io.lin, frame + 0x40, 12);
        const float* m = *reinterpret_cast<float* const*>(frame + 0x30);
        if (!Ptr(m)) return false;
        memcpy(io.m, m, 36);
        uint8_t* hold2 = Field<uint8_t*>(u, 0x1018);
        void* body2 = Ptr(hold2) ? Field<void*>(hold2, 0x2C) : nullptr;
        if (!Ptr(body2)) return false;
        float l2[3];
        GetLin(body2, l2);
        memcpy(io.lin2, l2, 12);
        memcpy(io.m2, GetMat(body2) + 6, 12);
        io.speedRef = SpeedRef(u);
        memcpy(io.bands, u + 0x1200, 16);
        io.hullY = Field<float>(u, 0x100); io.seabed = Field<float>(u, 0x123C);
        io.cls510 = Field<float>(cls, 0x510); io.cls514 = Field<float>(cls, 0x514);
        io.upSpeed = Field<float>(cls, 0x830); io.downSpeed = Field<float>(cls, 0x834);
        io.stopTime = Field<float>(cls, 0x82C); io.accel = Field<float>(cls, 0x824);
        io.plane1240 = Field<float>(u, 0x1240); io.plane1244 = Field<float>(u, 0x1244);
        io.sink = Field<float>(u, 0x1270); io.sink1274 = Field<float>(u, 0x1274);
        io.pitch = Field<float>(ctrl, 0x398);
        io.band = band;
        io.needAir = u[0x1281];
        io.needAirFn = io.needAir ? 0 : (NeedAirFn(u) ? 1 : 0);
        io.dead = u[0x5D];
        if (uint8_t* p = Field<uint8_t*>(u, 0x740); Ptr(p)) {
            uint8_t* q = Field<uint8_t*>(p, 0x50);
            if (!Ptr(q)) return false;
            const int c = Field<int>(q, 0x1B0);
            io.seabedOn = (c == 8 || SeaClass(q, c)) ? 1 : 0;
        }
        io.flag1278 = u[0x1278]; io.flag126C = u[0x126C];
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void __fastcall HydroSnap(uint8_t* ctrl, void*, float dt) {
    // Caller frame base B (esp after push ebx/esi/edi in 0x936DC0) = our return-address slot + 8 (push dt, call).
    uint8_t* frame = reinterpret_cast<uint8_t*>(_AddressOfReturnAddress()) + 8;
    if (g_inject.on) {   // replace fallback: 0x9329C0 already ran in DiveReplace
        g_inject.on = false;
        memcpy(frame + 0x40, g_inject.lin, 12);
        memcpy(frame + 0x34, g_inject.ang, 12);
        memcpy(frame + 0x30, &g_inject.m, 4);
        return;
    }
    Hydro(ctrl, dt);
    if (g_noSnap) return;
    uint16_t cw = 0;
    __asm { fnstcw cw }
    InterlockedIncrement(&g_cw[(cw >> 8) & 3]);
    g_snap.cw = cw;
    g_diveTid = GetCurrentThreadId();
    g_snap.ctrl = ctrl;
    g_snap.dt = dt;
    g_snap.ok = ReadDive(ctrl, frame, g_snap.io);
}

// DIVEIN line: cw, dt bits, the SubDiveIo inputs (hex, struct layout of sub_core.h) and the game outputs (sink, sink1274,
// flag1278, flag126C, pitch, ring844, ring848) so MOD\migrate\ai\a2_sub\harness_dive.py --replay-log can run exe + core on it.
void Hex(char* out, const void* p, size_t n) {
    static const char* d = "0123456789ABCDEF";
    const auto* b = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i < n; ++i) { out[2 * i] = d[b[i] >> 4]; out[2 * i + 1] = d[b[i] & 15]; }
    out[2 * n] = 0;
}
void DumpIn(long k, uint8_t* ctrl, const uint8_t* u, const uint8_t* ring) {
    char in[2 * sizeof(SubDiveIo) + 1], outh[2 * 24 + 1];
    Hex(in, &g_snap.io, sizeof(SubDiveIo));
    uint8_t o[24] = {};
    memcpy(o, u + 0x1270, 8); o[8] = u[0x1278]; o[9] = u[0x126C]; memcpy(o + 12, ctrl + 0x398, 4); memcpy(o + 16, ring, 8);
    Hex(outh, o, sizeof o);
    uint32_t dtb; memcpy(&dtb, &g_snap.dt, 4);
    Log("subai: DIVEIN #%ld cw %04X dt %08X in %s out %s tid %lu", k, g_snap.cw, dtb, in, outh, g_diveTid);
}

void DiveShadow(uint8_t* ctrl, float dt, bool check) {
    g_snap.ctrl = nullptr;
    g_diveOrig(ctrl, dt);
    InterlockedIncrement(&g_dive);
    if (g_snap.ctrl != ctrl) { InterlockedIncrement(&g_diveOrphan); return; }
    if (!g_snap.ok) { InterlockedIncrement(&g_diveSkip); return; }
    SubDiveIo io = g_snap.io;
    const int pcMode = (g_snap.cw >> 8) & 3;   // 0 PC24 (device thread), 2 PC53 (worker threads, vanilla), 3 PC64: no core variant
    if (pcMode == 2) sub_dive_pc53(&io, g_snap.dt); else sub_dive(&io, g_snap.dt);
    __try {
        uint8_t* u = Field<uint8_t*>(ctrl, 0x1C);
        const uint8_t* ring = u + 0x844 + 32 * Field<uint32_t>(u, 0x97C);
        const bool same = memcmp(u + 0x1270, &io.sink, 4) == 0 && memcmp(u + 0x1274, &io.sink1274, 4) == 0 &&
                          u[0x1278] == io.flag1278 && u[0x126C] == io.flag126C && memcmp(ctrl + 0x398, &io.pitch, 4) == 0 &&
                          memcmp(ring, &io.ring844, 4) == 0 && memcmp(ring + 4, &io.ring848, 4) == 0;
        const bool pc24 = pcMode == 0 || pcMode == 2;   // modes the core covers (the PC53 variant matches the exe at PC53)
        if (pcMode == 2) InterlockedIncrement(&g_dive53);
        if (!pc24) {   // PC64 / reserved: no core variant, counted apart
            if (!same) InterlockedIncrement(&g_dive53Diff);
        } else if (!same) {
            const long k = InterlockedIncrement(&g_diveDiff);
            if (k <= 20) DumpIn(k, ctrl, u, ring);
            if (k <= 20)
                Log("subai: dive DIFF #%ld ctrl %p band %d: game sink %.7g/%.7g flags %u%u pitch %.7g ring %.7g %.7g; core %.7g/%.7g %u%u %.7g %.7g %.7g",
                    k, static_cast<void*>(ctrl), io.band, static_cast<double>(Field<float>(u, 0x1270)), static_cast<double>(Field<float>(u, 0x1274)),
                    u[0x1278], u[0x126C], static_cast<double>(Field<float>(ctrl, 0x398)), static_cast<double>(Field<float>(ring, 0)),
                    static_cast<double>(Field<float>(ring, 4)), static_cast<double>(io.sink), static_cast<double>(io.sink1274), io.flag1278,
                    io.flag126C, static_cast<double>(io.pitch), static_cast<double>(io.ring844), static_cast<double>(io.ring848));
        }
        void* body = Field<void*>(ctrl, 0x2C);
        float lin[3], ang[3];
        GetLin(body, lin);
        GetAng(body, ang);
        const bool bodyDiff = memcmp(lin, io.lin, 12) != 0 || memcmp(ang, io.ang, 12) != 0;
        if (pc24 && bodyDiff) {
            const long k = InterlockedIncrement(&g_diveBody);
            if (k <= 10)
                Log("subai: dive body DIFF #%ld ctrl %p: game vy %.7g ang %.7g %.7g %.7g; core vy %.7g ang %.7g %.7g %.7g", k, static_cast<void*>(ctrl),
                    static_cast<double>(lin[1]), static_cast<double>(ang[0]), static_cast<double>(ang[1]), static_cast<double>(ang[2]),
                    static_cast<double>(io.lin[1]), static_cast<double>(io.ang[0]), static_cast<double>(io.ang[1]), static_cast<double>(io.ang[2]));
        }
        if (check) CheckDone(kFnDive, !same || bodyDiff);
    } __except (EXCEPTION_EXECUTE_HANDLER) { InterlockedIncrement(&g_diveSkip); }
}

// After the hydraulics: everything the rest of 0x936DC0 reads that is a plain field (no exe call), and the preconditions
// the core covers. false = run the rest in the exe.
bool ReadDivePost(uint8_t* ctrl, uint8_t* u, const float* m, SubDiveIo& io, uint8_t*& q, void*& body2) {
    __try {
        const uint8_t* cls = Field<uint8_t*>(u, 0x538);
        if (!Ptr(cls) || u[0xC8] == 0 || !Ptr(m)) return false;
        const int32_t band = Field<int32_t>(u, 0x1268);
        if (band < 0 || band > 3) return false;
        uint8_t* hold2 = Field<uint8_t*>(u, 0x1018);
        body2 = Ptr(hold2) ? Field<void*>(hold2, 0x2C) : nullptr;
        if (!Ptr(body2)) return false;
        q = nullptr;
        if (uint8_t* p = Field<uint8_t*>(u, 0x740); p) {
            if (!Ptr(p)) return false;
            q = Field<uint8_t*>(p, 0x50);
            if (!Ptr(q)) return false;
            (void)Field<int>(q, 0x1B0);
        }
        if (!Ptr(*reinterpret_cast<void* const*>(u))) return false;    // vtable[34h] is called below
        (void)Field<uint32_t>(u, 0x97C);
        memcpy(io.m, m, 36);
        memcpy(io.bands, u + 0x1200, 16);
        io.hullY = Field<float>(u, 0x100); io.seabed = Field<float>(u, 0x123C);
        io.cls510 = Field<float>(cls, 0x510); io.cls514 = Field<float>(cls, 0x514);
        io.upSpeed = Field<float>(cls, 0x830); io.downSpeed = Field<float>(cls, 0x834);
        io.stopTime = Field<float>(cls, 0x82C); io.accel = Field<float>(cls, 0x824);
        io.plane1240 = Field<float>(u, 0x1240); io.plane1244 = Field<float>(u, 0x1244);
        io.sink = Field<float>(u, 0x1270); io.sink1274 = Field<float>(u, 0x1274);
        io.pitch = Field<float>(ctrl, 0x398);
        io.band = band;
        io.needAir = u[0x1281];
        io.dead = u[0x5D];
        io.flag1278 = u[0x1278]; io.flag126C = u[0x126C];
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// replace: true = done by C++; false = done by the exe (whole function, or its rest after our hydraulics call)
bool DiveReplace(uint8_t* ctrl, float dt, int pc) {
    uint8_t* u = nullptr;
    void* body = nullptr;
    __try { u = Field<uint8_t*>(ctrl, 0x1C); body = Field<void*>(ctrl, 0x2C); } __except (EXCEPTION_EXECUTE_HANDLER) { u = nullptr; }
    if (!Ptr(u) || !Ptr(body)) {
        g_noSnap = true;
        g_diveOrig(ctrl, dt);
        g_noSnap = false;
        return false;
    }
    SubDiveIo io{};
    GetLin(body, io.lin);                    // 0x936DD0..0x936DE5: the exe's locals, before the hydraulics
    GetAng(body, io.ang);
    const float* m = GetMat(body);
    Hydro(ctrl, dt);                         // 0x936DF8
    uint8_t* q = nullptr;
    void* body2 = nullptr;
    if (!ReadDivePost(ctrl, u, m, io, q, body2)) {
        g_inject.on = true;
        memcpy(g_inject.lin, io.lin, 12);
        memcpy(g_inject.ang, io.ang, 12);
        g_inject.m = m;
        g_noSnap = true;
        g_diveOrig(ctrl, dt);                // HydroSnap takes g_inject instead of calling 0x9329C0 again
        g_noSnap = false;
        g_inject.on = false;
        return false;
    }
    uint8_t* ring = u + 0x844 + 32 * Field<uint32_t>(u, 0x97C);
    Put(ring, 2.0f);                         // 0x936E11 / 0x936E2B
    Put(ring + 4, -1.0f);
    io.needAirFn = io.needAir ? 0 : (NeedAirFn(u) ? 1 : 0);      // 0x936E53 (only when +1281h == 0)
    if (q) {
        const int c = Field<int>(q, 0x1B0);
        io.seabedOn = (c == 8 || SeaClass(q, c)) ? 1 : 0;           // 0x936ECD (only when class != 8)
    }
    const float* m2 = GetMat(body2);         // 0x937189
    GetLin(body2, io.lin2);                  // 0x937198
    memcpy(io.m2, m2 + 6, 12);
    io.speedRef = SpeedRef(u);               // 0x9371C1
    float pos[4];
    using Vt34Fn = float*(__thiscall*)(void* unit, float* out);
    reinterpret_cast<Vt34Fn>((*reinterpret_cast<void***>(u))[0x34 / 4])(u, pos);   // 0x9371E5: result unused by the law
    const float pitchIn = io.pitch, sink74In = io.sink1274;
    const uint8_t f78In = io.flag1278, f6CIn = io.flag126C;
    if (pc == 2) sub_dive_pc53(&io, dt); else sub_dive(&io, dt);
    ring = u + 0x844 + 32 * Field<uint32_t>(u, 0x97C);
    Put(ring, io.ring844);                   // 0x9370F1 / 0x937107 (gain > 1), else 2.0 / -1.0 stay
    Put(ring + 4, io.ring848);
    if (io.flag1278 != f78In) u[0x1278] = io.flag1278;
    if (io.flag126C != f6CIn) u[0x126C] = io.flag126C;
    if (memcmp(&io.sink1274, &sink74In, 4) != 0) Put(u + 0x1274, io.sink1274);
    if (memcmp(&io.pitch, &pitchIn, 4) != 0) Put(ctrl + 0x398, io.pitch);
    Put(u + 0x1270, io.sink);                // 0x93737C
    SetLin(body, io.lin);                    // 0x93739A
    SetAng(body, io.ang);                    // 0x9373A7
    return true;
}

void __fastcall DiveHook(uint8_t* ctrl, void*, float dt) {
    int pc = 0;
    const Route r = RouteFor(kFnDive, pc);
    if (r == kReplace) {
        if (DiveReplace(ctrl, dt, pc)) InterlockedIncrement(&g_rep[kFnDive]);
        else InterlockedIncrement(&g_fallback);
    } else if (r == kExe) {
        g_noSnap = true;
        g_diveOrig(ctrl, dt);
        g_noSnap = false;
    } else {
        DiveShadow(ctrl, dt, r == kCheck);
    }
    Summary();
}

bool HookDive() {
    auto* slot = reinterpret_cast<uintptr_t*>(kSlotDive);
    if (*slot != kDive) { Log("subai: slot %08X holds %08X, not %08X - dive not hooked", kSlotDive, *slot, kDive); return false; }
    g_diveOrig = reinterpret_cast<StepFn>(*slot);
    DWORD old;
    if (!VirtualProtect(slot, 4, PAGE_READWRITE, &old)) return false;
    *slot = reinterpret_cast<uintptr_t>(&DiveHook);
    VirtualProtect(slot, 4, old, &old);
    return true;
}

bool Retarget(uintptr_t site, uintptr_t expect, const void* hook) {
    auto* c = reinterpret_cast<uint8_t*>(site);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    if (c[0] != 0xE8 || site + 5 + rel != expect) { Log("subai: %08X is not call %08X - not hooked", site, expect); return false; }
    DWORD old;
    if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    const int32_t nrel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(hook) - (site + 5));
    memcpy(c + 1, &nrel, 4);
    VirtualProtect(c, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), c, 5);
    return true;
}
}  // namespace

void Install() {
    g_replace = IniInt("subai", "replace", 0) != 0;
    g_checkEvery = IniInt("subai", "check_every", 64);
    const bool a = Retarget(kSiteAir, kAir, reinterpret_cast<const void*>(&AirHook));
    const bool c = Retarget(kSiteCrush, kCrush, reinterpret_cast<const void*>(&CrushHook));
    bool d = false;
    if (IniInt("subai", "dive", 1)) {
        d = Retarget(kSiteHydro, kHydro, reinterpret_cast<const void*>(&HydroSnap)) && HookDive();
    }
    g_sumAt = GetTickCount();
    ultra::AddFlush(&Summary);
    ultra::CompRegister("subai", g_replace ? "replace" : "shadow", &Comp);
    if (g_replace)
        Log("subai: submarine replace (C++ core, exe checked every %d calls, PC24/PC53 only): air %s, crush %s, dive %s (core sub_core)",
            g_checkEvery, a ? "hooked" : "OFF", c ? "hooked" : "OFF", d ? "hooked" : "OFF");
    else
        Log("subai: submarine shadow: air %s, crush %s, dive %s (core sub_core)", a ? "hooked" : "OFF", c ? "hooked" : "OFF", d ? "hooked" : "OFF");
}
}  // namespace ultra::subai
