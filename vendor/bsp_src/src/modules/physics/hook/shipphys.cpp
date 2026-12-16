// SHIPPHYS P3 (08/12, ocean-64): UnitController_ApplyHydroForces 0x9329C0 (force callback of every ship / sub /
// boat controller, + asm HEEL 0xCE1220 and WAVEROLL 0xCE19C0 when the exe has them) runs in C++
// (MOD\migrate\physics, bspship_s.lib: bit-exact with the exe bytes at x87 PC24, Unicorn + opcode mutation tested).
//   bsp_ultra.ini [shipphys] enabled=1 mode=shadow|replace trace=2000
//   shadow : the original runs (the game uses it); the library runs on a snapshot taken just before; force, torque,
//            leak state and controller scratch are compared bit for bit (log totals every ~10 s, first differences)
//   replace: the library result is applied through the exe's own AddForce/AddTorque; the original is not called
//   trace  : the first N calls (and every differing call) go to shiptrace.bin (inputs + water heights + original
//            outputs) for offline replay: py MOD\migrate\physics\verify\replay_trace.py shiptrace.bin
// Fallback to the original (counted): no elements / > 64 elements / > 64 leaks / settings singleton null /
// accumulators not zero at entry / unit pose not valid with leaks present.
// HEEL2 (11/12, job ship_heel_physics_1211, CHUA THU trong game): [heel] model=1 thay so hang HEEL cu (cave 0xCE1220)
// bang bsps_heel (ship_heel.cpp): goc nghieng theo V^2/(gR) (KG-T/2)/GM, bang theo loai tau, tau ngam noi/lan.
//   replace: patch.flags = HEEL_OFF (+ WR_SUBFADE), mo-men HEEL2 cong vao o.torque truoc Apply.
//   shadow : ban goc chay va duoc so nhu cu; sau do AddTorque(HEEL2 - HEEL cu) - game dung HEEL2.
// Trang thai moi tau (bo loc goc lenh) o bang g_heel theo ctrl; chi lan goi cua chinh ctrl do cham vao o cua no.
// The force callback runs inside the fixed-step job waves (BSP_FrameJobPool, possibly on worker threads):
// everything per call lives on the stack; counters are interlocked; log + trace go through one SRW lock.
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "bsp_ship.h"
#include "shipphys.h"
#include <cstdio>
#include <cstring>
#include <emmintrin.h>
#include <float.h>

namespace ultra::shipphys {
namespace {
static_assert(sizeof(void*) == 4, "exe structs exist only in the 32-bit DLL");

// ---- addresses (MOD\migrate\physics\SHIP_MAP.md; exe bytes checked by tools\exe.py)
constexpr uintptr_t kHydro = ::game::exe::fn::other::BSP_UnitController_ApplyHydroForces;           // thiscall (ctrl, float dt), ret 4; first insn sub esp,25Ch (6 bytes)
const uint8_t kOrig[6] = {0x81, 0xEC, 0x5C, 0x02, 0x00, 0x00};
constexpr uintptr_t kWater = ::game::exe::fn::sea::waveHeight;           // float thiscall (world, x, z), ret 8
constexpr uintptr_t kHealth = ::game::exe::fn::entity::health;          // float thiscall (unit)
constexpr uintptr_t kAddForce = ::game::exe::fn::physics::addForce, kAddTorque = ::game::exe::fn::physics::addTorque, kSetLin = ::game::exe::fn::physics::setSpeed, kSetAng = ::game::exe::fn::physics::setSpin;
constexpr uintptr_t kGame = ::game::exe::var::theGame;            // [game]+19F0h = world for the water sampler
constexpr uintptr_t kShipGlobals = ::game::exe::var::data::shipGlobals;     // singleton 0x424C40 returns this when set
constexpr uintptr_t kStepCounter = ::game::exe::var::stepNumber, kSimClock = ::game::exe::var::gameTime;
constexpr uintptr_t kHeelSite = 0x933AA7, kHeelCave = ::game::exe::var::rdata::rdata_CE1220, kWrSite = ::game::exe::var::rdata::rdata_CE135B, kWrCave = ::game::exe::var::rdata::rdata_CE19C0;
constexpr uintptr_t kEnv = ::game::exe::var::weather::waveHeight, kInterruptTime = 0x7FFE0008;

using HydroFn = void(__thiscall*)(uint8_t*, float);
using WaterFn = float(__thiscall*)(void*, float, float);
using HealthFn = float(__thiscall*)(void*);
using KindFn = bool(__thiscall*)(void*, int);
using VecFn = void(__thiscall*)(void*, const float*);

HydroFn g_tramp;                                 // sub esp,25Ch ; jmp 0x9329C6
bool g_replace;
long g_traceLeft;
BspsPatch g_patch;                               // constants read once from the exe
SRWLOCK g_lock = SRWLOCK_INIT;
FILE* g_trace;
LARGE_INTEGER g_freq, g_secStart;
volatile long g_calls, g_fallback, g_diffCalls, g_timeMoved, g_secCalls;
volatile long g_steerCalls, g_steerDiff, g_axialCalls, g_axialDiff;   // P3c
volatile long long g_usOrig100, g_usLib100;      // 1/100 us
long g_logged;

// ---- HEEL2 ([heel] model=1)
int g_heelModel;                                 // 0 = HEEL cu (cave/lib), 1 = HEEL2
bool g_heelSubWr;                                // [heel] sub_waveroll=1: WAVEROLL tau ngam lan giam dan (chi replace)
BspsHeelParams g_heelP;
struct HeelSlot { uint8_t* ctrl; uint8_t* unit; uint32_t type; BspsHeelState st; };
constexpr unsigned kHeelSlots = 1024;            // > so tau co the co trong mot man
HeelSlot g_heel[kHeelSlots];
SRWLOCK g_heelLock = SRWLOCK_INIT;
volatile long g_heelCalls, g_heelSkip, g_heelShips, g_heelMaxSs, g_heelMaxPhi;   // max: bit float duong (so sanh nhu int)

double Us(const LARGE_INTEGER& a, const LARGE_INTEGER& b) { return double(b.QuadPart - a.QuadPart) * 1e6 / double(g_freq.QuadPart); }

struct WaterCtx { void* world; float h[BSPS_MAX_ELEM]; float xz[BSPS_MAX_ELEM][2]; unsigned n; };
float __cdecl WaterCb(void* p, float x, float z) {
    WaterCtx* c = static_cast<WaterCtx*>(p);
    const float h = reinterpret_cast<WaterFn>(kWater)(c->world, x, z);
    if (c->n < BSPS_MAX_ELEM) { c->h[c->n] = h; c->xz[c->n][0] = x; c->xz[c->n][1] = z; ++c->n; }
    return h;
}

// Snapshot of everything 0x9329C0 reads (SHIP_MAP 4). false = use the original (reason counted by the caller).
bool Snapshot(uint8_t* ctrl, float dt, BspsHydroIn& in, const char** why) {
    memset(&in, 0, sizeof in);
    uint8_t* unit = Field<uint8_t*>(ctrl, 0x1C);
    uint8_t* body = Field<uint8_t*>(ctrl, 0x2C);
    uint8_t* st = At<uint8_t*>(kShipGlobals);
    if (!Ptr(unit) || !Ptr(body) || !Ptr(st)) { *why = "null unit/body/ShipGlobals"; return false; }
    uint8_t* mot = Field<uint8_t*>(body, 4);
    uint8_t* cls = Field<uint8_t*>(unit, 0x538);
    if (!Ptr(mot) || !Ptr(cls)) { *why = "null motion/class"; return false; }
    for (int k = 0; k < 6; ++k)
        if (Field<uint32_t>(ctrl, 0x378 + 4 * k) != 0) { *why = "accumulator not zero at entry"; return false; }
    in.dt = dt;
    in.disabled = Field<uint8_t>(ctrl, 0x14);
    in.out_of_action = Field<uint8_t>(unit, 0x5D);
    memcpy(in.materials, st + 0x4E0, sizeof in.materials);
    in.leak_cap_factor = Field<float>(st, 0x404);
    in.mass = Field<float>(cls, 0xB0);
    in.length = Field<float>(cls, 0xA0);
    in.width = Field<float>(cls, 0xA4);
    for (int r = 0; r < 4; ++r) memcpy(in.unit_pose + 3 * r, unit + 0xCC + 0x10 * r, 12);   // rows 16 bytes apart
    memcpy(in.body, body + 8, 48);
    memcpy(in.v, mot, 12);
    memcpy(in.w, mot + 0x0C, 12);
    const uint8_t* e0 = Field<uint8_t*>(cls, 0x52C);
    const uint8_t* e1 = Field<uint8_t*>(cls, 0x530);
    const size_t ne = Ptr(e0) ? size_t(e1 - e0) / 0x24 : 0;
    if (ne == 0 || ne > BSPS_MAX_ELEM) { *why = "element count"; return false; }
    in.n_elem = uint32_t(ne);
    memcpy(in.elem, e0, ne * 0x24);
    uint8_t* L = unit + 0x10D4;
    const int nl = Field<int>(L, 0x14);
    if (nl < 0 || nl > BSPS_MAX_LEAK) { *why = "leak count"; return false; }
    if (nl > 0 && !Field<uint8_t>(unit, 0xC8)) { *why = "unit pose not valid (leaks)"; return false; }
    in.n_leak = uint32_t(nl);
    in.leak_ceiling = Field<float>(L, 0x08);
    in.leak_capacity = Field<float>(L, 0x0C);
    in.leak_flag = Field<uint8_t>(L, 0x24);
    in.leak_total = Field<float>(L, 0x28);
    in.leak_total_rate = Field<float>(L, 0x2C);
    if (nl) {
        memcpy(in.leak_rate, Field<float*>(L, 0x18), 4 * nl);
        memcpy(in.leak_water, Field<float*>(L, 0x1C), 4 * nl);
        memcpy(in.leak_point, Field<float*>(L, 0x20), 12 * nl);
    }
    // two virtual reads the original makes (no side effects): IsKindOf(8) and health (0x923BE0)
    void** vt = *reinterpret_cast<void***>(unit);
    in.is_sub = reinterpret_cast<KindFn>(vt[0x5C / 4])(unit, 8) ? 1 : 0;
    in.health = reinterpret_cast<HealthFn>(kHealth)(unit);
    in.patch = g_patch;
    in.patch.is_rain = At<uint8_t>(kEnv + 8);
    in.patch.wave_height = At<float>(kEnv);
    in.patch.choppy = At<float>(kEnv + 4);
    in.patch.interrupt_time = At<uint64_t>(kInterruptTime);
    in.patch.phase = (uint32_t(uintptr_t(ctrl)) >> 6) & 255;
    return true;
}

bool Same(float a, float b) { return memcmp(&a, &b, 4) == 0; }

void TraceWrite(uint32_t call, const BspsHydroIn& in, const WaterCtx& w, uint16_t cw, const float* fBefore, const float* tBefore,
                const float* fAfter, const float* tAfter, const uint8_t* ctrl, const uint8_t* L, uint32_t bodyFlags, uint32_t diff) {
    if (!g_trace) return;
    const uint32_t tick = At<uint32_t>(kStepCounter);
    const float clock = At<float>(kSimClock);
    const uint32_t mx = _mm_getcsr(), sz = sizeof in;
    fwrite("SHTR", 4, 1, g_trace);
    fwrite(&call, 4, 1, g_trace); fwrite(&tick, 4, 1, g_trace); fwrite(&clock, 4, 1, g_trace);
    fwrite(&cw, 2, 1, g_trace); fwrite(&mx, 4, 1, g_trace); fwrite(&diff, 4, 1, g_trace); fwrite(&sz, 4, 1, g_trace);
    fwrite(&in, sizeof in, 1, g_trace);
    fwrite(&w.n, 4, 1, g_trace); fwrite(w.h, 4, w.n, g_trace); fwrite(w.xz, 8, w.n, g_trace);
    fwrite(fBefore, 4, 3, g_trace); fwrite(tBefore, 4, 3, g_trace); fwrite(fAfter, 4, 3, g_trace); fwrite(tAfter, 4, 3, g_trace);
    fwrite(ctrl + 0x68, 4, 6, g_trace);
    fwrite(L + 0x24, 1, 1, g_trace); fwrite(L + 0x28, 4, 2, g_trace);
    if (in.n_leak) { fwrite(Field<float*>(L, 0x18), 4, in.n_leak, g_trace); fwrite(Field<float*>(L, 0x1C), 4, in.n_leak, g_trace); }
    fwrite(&bodyFlags, 4, 1, g_trace);
    fflush(g_trace);
}

void Stats() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    AcquireSRWLockExclusive(&g_lock);
    if (Us(g_secStart, now) >= 10e6) {
        const double s = Us(g_secStart, now) / 1e6;
        const long n = InterlockedExchange(&g_secCalls, 0);
        const long long o = InterlockedExchange64(&g_usOrig100, 0), l = InterlockedExchange64(&g_usLib100, 0);
        Log("shipphys: %.1f calls/s, orig %.2f us, lib %.2f us per call; total %ld calls, %ld fallback, %ld with differences, %ld waveroll clock moved; steer %ld calls %ld diff; axial %ld calls %ld diff",
            n / s, n ? o / 100.0 / n : 0, n ? l / 100.0 / n : 0, g_calls, g_fallback, g_diffCalls, g_timeMoved,
            g_steerCalls, g_steerDiff, g_axialCalls, g_axialDiff);
        if (g_heelModel) {
            const long ms = InterlockedExchange(&g_heelMaxSs, 0), mp = InterlockedExchange(&g_heelMaxPhi, 0);
            float fs, fp; memcpy(&fs, &ms, 4); memcpy(&fp, &mp, 4);
            Log("heel2: %ld calls, %ld skipped, %ld ships seen; last 10 s max |phi target| %.2f deg, max |phi| %.2f deg",
                g_heelCalls, g_heelSkip, g_heelShips, fs, fp);
        }
        g_secStart = now;
    }
    ReleaseSRWLockExclusive(&g_lock);
}

// [heel] type_DD=gm_b,arm_b,r_l,cap_deg,t_roll (bo trong = giu mac dinh)
void HeelIni() {
    bsps_heel_defaults(&g_heelP);
    g_heelModel = IniInt("heel", "model", 0);
    g_heelSubWr = IniInt("heel", "sub_waveroll", 1) != 0;
    g_heelP.scale = IniFloat("heel", "scale", g_heelP.scale);
    g_heelP.inward = IniFloat("heel", "inward", g_heelP.inward);
    g_heelP.speed_loss = IniFloat("heel", "speed_loss", g_heelP.speed_loss);
    g_heelP.zeta_cmd = IniFloat("heel", "zeta_cmd", g_heelP.zeta_cmd);
    g_heelP.zeta_body = IniFloat("heel", "zeta_body", g_heelP.zeta_body);
    g_heelP.fb = IniFloat("heel", "fb", g_heelP.fb);
    g_heelP.turn_limit = IniInt("heel", "turn_limit", 1) ? 1u : 0u;
    static const char* const kKeys[BSPS_HT_COUNT] = {"type_BB", "type_CA", "type_CL", "type_DD", "type_CV",
                                                     "type_AP", "type_LS", "type_PT", "type_SS", "type_SSDIVE"};
    for (int t = 0; t < BSPS_HT_COUNT; ++t) {
        char buf[96] = {};
        IniString("heel", kKeys[t], "", buf, sizeof buf);
        if (!buf[0]) continue;
        BspsHeelType& v = g_heelP.type[t];
        float f[5] = {v.gm_b, v.arm_b, v.r_l, v.cap_deg, v.t_roll};
        const int n = sscanf(buf, "%f,%f,%f,%f,%f", &f[0], &f[1], &f[2], &f[3], &f[4]);
        if (n >= 4 && f[0] > 0 && f[2] > 0 && f[3] >= 0) { v.gm_b = f[0]; v.arm_b = f[1]; v.r_l = f[2]; v.cap_deg = f[3]; if (n == 5) v.t_roll = f[4]; }
        else Log("heel2: [heel] %s='%s' ignored (need gm_b,arm_b,r_l,cap_deg[,t_roll])", kKeys[t], buf);
    }
}

void Apply(uint8_t* ctrl, const BspsHydroOut& o, uint32_t nLeak) {
    uint8_t* unit = Field<uint8_t*>(ctrl, 0x1C);
    uint8_t* body = Field<uint8_t*>(ctrl, 0x2C);
    if (o.disabled_path) {                                   // 0x9329CF..0x932A1A
        const float z[3] = {0, 0, 0};
        reinterpret_cast<VecFn>(kSetLin)(body, z);
        reinterpret_cast<VecFn>(kSetAng)(body, z);
        Field<uint32_t>(body, 0x50) |= 4;
    } else {
        uint8_t* L = unit + 0x10D4;
        Field<uint8_t>(L, 0x24) = o.leak_flag;
        Field<float>(L, 0x28) = o.leak_total;
        Field<float>(L, 0x2C) = o.leak_total_rate;
        if (nLeak) { memcpy(Field<float*>(L, 0x18), o.leak_rate, 4 * nLeak); memcpy(Field<float*>(L, 0x1C), o.leak_water, 4 * nLeak); }
        memcpy(ctrl + 0x68, o.scratch, sizeof o.scratch);
        reinterpret_cast<VecFn>(kAddForce)(body, o.force);
        reinterpret_cast<VecFn>(kAddTorque)(body, o.torque);
    }
    memset(ctrl + 0x378, 0, 24);                             // 0x933B40: from the zero vector 0xF87574
}

// loai don vi tu IsKindOf (vt[5Ch]); id cua 0x746B90: DD 7, SS 8, CV 9, Cruiser 0Ah, Cargo 0Bh, LS 0Ch, BB 0Dh, PT 0Eh
uint32_t UnitType(uint8_t* unit) {
    static const int kIds[] = {8, 0x0E, 0x0C, 0x0B, 9, 0x0D, 0x0A, 7};
    void** vt = *reinterpret_cast<void***>(unit);
    for (int id : kIds)
        if (reinterpret_cast<KindFn>(vt[0x5C / 4])(unit, id)) return uint32_t(id);
    return 0;
}

// o trang thai cua ctrl (tao neu chua co). ctrl/unit cua o chi doi duoi khoa doc quyen; st chi do lan goi cua ctrl do ghi.
HeelSlot* HeelFind(uint8_t* ctrl, uint8_t* unit) {
    const unsigned h0 = (unsigned(uintptr_t(ctrl)) >> 4) % kHeelSlots;
    AcquireSRWLockShared(&g_heelLock);
    for (unsigned k = 0; k < kHeelSlots; ++k) {
        HeelSlot& s = g_heel[(h0 + k) % kHeelSlots];
        if (s.ctrl == ctrl) {
            if (s.unit == unit) { ReleaseSRWLockShared(&g_heelLock); return &s; }
            break;                                       // ctrl cu da chet, o nho dung lai: tao lai duoi khoa
        }
        if (!s.ctrl) break;
    }
    ReleaseSRWLockShared(&g_heelLock);
    const uint32_t type = UnitType(unit);                // goi ao ngoai khoa
    const uint32_t now = At<uint32_t>(kStepCounter);
    AcquireSRWLockExclusive(&g_heelLock);
    HeelSlot* pick = nullptr;
    uint32_t oldest = 0;
    for (unsigned k = 0; k < kHeelSlots; ++k) {
        HeelSlot& s = g_heel[(h0 + k) % kHeelSlots];
        if (s.ctrl == ctrl || !s.ctrl) { pick = &s; break; }
        const uint32_t age = now - s.st.last_step;       // day: thay o lau khong dung nhat
        if (!pick || age > oldest) { pick = &s; oldest = age; }
    }
    if (!pick->ctrl) InterlockedIncrement(&g_heelShips);
    pick->ctrl = ctrl; pick->unit = unit; pick->type = type;
    memset(&pick->st, 0, sizeof pick->st);               // valid = 0 -> bsps_heel bat dau lai
    ReleaseSRWLockExclusive(&g_heelLock);
    return pick;
}

void HeelMax(volatile long* slot, float v) {
    if (v < 0) v = -v;
    long bits; memcpy(&bits, &v, 4);
    for (long cur = *slot; bits > cur; cur = *slot)
        if (InterlockedCompareExchange(slot, bits, cur) == cur) break;
}

// mo-men HEEL2 (the gioi) cho lan goi nay; false = khong ap (dem vao g_heelSkip)
bool HeelTorque(uint8_t* ctrl, const BspsHydroIn& in, const WaterCtx& wc, float out[3]) {
    InterlockedIncrement(&g_heelCalls);
    uint8_t* unit = Field<uint8_t*>(ctrl, 0x1C);
    uint8_t* mot = Field<uint8_t*>(Field<uint8_t*>(ctrl, 0x2C), 4);
    HeelSlot* s = HeelFind(ctrl, unit);
    BspsHeelIn h{};
    h.rudder = Field<float>(ctrl, 0x80);                 // lai da lam muot (0x92E8C0)
    memcpy(h.inv_inertia, mot + 0x54, 12);               // 1/I truc than (SHIP_MAP 4.3) - thu tu truc CHUA KIEM
    h.unit_type = s->type;
    h.step = At<uint32_t>(kStepCounter);
    WaterCtx w2 = wc;                                    // goi lai 0x78CF20 neu so mau khong du (tau ngam)
    w2.n = BSPS_MAX_ELEM;                                // khong ghi them mau
    const float* wh = (wc.n == in.n_elem) ? wc.h : nullptr;
    BspsHeelOut o;
    if (bsps_heel(&in, &h, &g_heelP, wh, WaterCb, &w2, &s->st, &o) != 0) { InterlockedIncrement(&g_heelSkip); return false; }
    memcpy(out, o.torque, 12);
    HeelMax(&g_heelMaxSs, o.phi_ss * 57.29578f);
    HeelMax(&g_heelMaxPhi, o.phi_meas * 57.29578f);
    return true;
}

void __fastcall HydroHook(uint8_t* ctrl, void*, float dt) {
    const long call = InterlockedIncrement(&g_calls);
    InterlockedIncrement(&g_secCalls);
    BspsHydroIn in;
    const char* why = "";
    if (!Snapshot(ctrl, dt, in, &why)) {
        if (InterlockedIncrement(&g_fallback) <= 10) Log("shipphys: call %ld uses the original: %s", call, why);
        g_tramp(ctrl, dt);
        return;
    }
    uint16_t cw = 0;
    __asm { fnstcw cw }
    WaterCtx wc{};
    wc.world = Field<void*>(At<uint8_t*>(kGame), 0x19F0);
    BspsHydroOut o;
    LARGE_INTEGER t0, t1, t2;
    if (g_replace) {
        if (g_heelModel) in.patch.flags |= BSPS_PATCH_HEEL_OFF | (g_heelSubWr ? BSPS_PATCH_WR_SUBFADE : 0);
        QueryPerformanceCounter(&t0);
        const int rc = bsps_hydro(&in, WaterCb, &wc, &o);
        if (rc == 0 && !o.disabled_path && g_heelModel) {
            float hq[3];
            if (HeelTorque(ctrl, in, wc, hq)) for (int k = 0; k < 3; ++k) o.torque[k] = o.torque[k] + hq[k];
        }
        QueryPerformanceCounter(&t1);
        if (rc != 0) { InterlockedIncrement(&g_fallback); g_tramp(ctrl, dt); return; }
        Apply(ctrl, o, in.n_leak);
        InterlockedExchangeAdd64(&g_usLib100, (long long)(Us(t0, t1) * 100));
        if (g_traceLeft > 0) {
            AcquireSRWLockExclusive(&g_lock);
            if (g_traceLeft-- > 0) {
                const float z[3] = {0, 0, 0};
                TraceWrite(call, in, wc, cw, z, z, o.force, o.torque, ctrl, Field<uint8_t*>(ctrl, 0x1C) + 0x10D4, 0, 0);
            }
            ReleaseSRWLockExclusive(&g_lock);
        }
        Stats();
        return;
    }
    // shadow
    uint8_t* body = Field<uint8_t*>(ctrl, 0x2C);
    uint8_t* mot = Field<uint8_t*>(body, 4);
    uint8_t* L = Field<uint8_t*>(ctrl, 0x1C) + 0x10D4;
    float fB[3], tB[3], fA[3], tA[3];
    memcpy(fB, mot + 0x38, 12); memcpy(tB, mot + 0x44, 12);
    QueryPerformanceCounter(&t0);
    g_tramp(ctrl, dt);                                       // the game keeps the original result
    QueryPerformanceCounter(&t1);
    const uint64_t tAfterOrig = At<uint64_t>(kInterruptTime);
    const int rc = bsps_hydro(&in, WaterCb, &wc, &o);
    QueryPerformanceCounter(&t2);
    InterlockedExchangeAdd64(&g_usOrig100, (long long)(Us(t0, t1) * 100));
    InterlockedExchangeAdd64(&g_usLib100, (long long)(Us(t1, t2) * 100));
    memcpy(fA, mot + 0x38, 12); memcpy(tA, mot + 0x44, 12);
    uint32_t diff = 0;                                       // bit mask of differing groups
    if (rc != 0) diff |= 1;
    else if (o.disabled_path) {
        if (!(Field<uint32_t>(body, 0x50) & 4)) diff |= 2;
    } else {
        for (int k = 0; k < 3; ++k) {
            if (!Same(fB[k] + o.force[k], fA[k])) diff |= 4;   // AddForce: fld M.F ; fadd acc
            if (!Same(tB[k] + o.torque[k], tA[k])) diff |= 8;
        }
        for (int k = 0; k < 6; ++k) if (!Same(Field<float>(ctrl, 0x68 + 4 * k), o.scratch[k])) diff |= 16;
        if (Field<uint8_t>(L, 0x24) != o.leak_flag || !Same(Field<float>(L, 0x28), o.leak_total) ||
            !Same(Field<float>(L, 0x2C), o.leak_total_rate)) diff |= 32;
        for (uint32_t k = 0; k < in.n_leak; ++k)
            if (!Same(Field<float*>(L, 0x18)[k], o.leak_rate[k]) || !Same(Field<float*>(L, 0x1C)[k], o.leak_water[k])) diff |= 64;
    }
    const bool moved = tAfterOrig != in.patch.interrupt_time;
    if (diff == 8 && moved) { InterlockedIncrement(&g_timeMoved); diff = 0; }   // WAVEROLL read a later clock: not a real difference
    if (diff) InterlockedIncrement(&g_diffCalls);
    if (diff || g_traceLeft > 0) {
        AcquireSRWLockExclusive(&g_lock);
        if (diff && g_logged < 20) {
            ++g_logged;
            Log("shipphys: call %ld DIFF mask %02X: force orig %g %g %g lib %g %g %g; torque orig %g %g %g lib %g %g %g; n_elem %u, n_leak %u, cw %04X",
                call, diff, fA[0] - fB[0], fA[1] - fB[1], fA[2] - fB[2], o.force[0], o.force[1], o.force[2],
                tA[0] - tB[0], tA[1] - tB[1], tA[2] - tB[2], o.torque[0], o.torque[1], o.torque[2], in.n_elem, in.n_leak, cw);
        }
        if (g_traceLeft > 0 || diff) {
            if (g_traceLeft > 0) --g_traceLeft;
            TraceWrite(call, in, wc, cw, fB, tB, fA, tA, ctrl, L, Field<uint32_t>(body, 0x50), diff);
        }
        ReleaseSRWLockExclusive(&g_lock);
    }
    if (g_heelModel && rc == 0 && !o.disabled_path && !Field<uint8_t>(ctrl, 0x14)) {   // game dung HEEL2 thay HEEL cu
        float hq[3], old[3];
        if (HeelTorque(ctrl, in, wc, hq)) {
            bsps_heel_legacy(&in, old);                  // 0 neu exe khong co cave HEEL
            const float d[3] = {hq[0] - old[0], hq[1] - old[1], hq[2] - old[2]};
            reinterpret_cast<VecFn>(kAddTorque)(body, d);
        }
    }
    if (call == 1) {
        unsigned int c = 0; _controlfp_s(&c, 0, 0);
        Log("shipphys: first call, ctrl %p, n_elem %u, n_leak %u, x87 CW %04X (%s), MXCSR %08X, thread %lu, step %u",
            static_cast<void*>(ctrl), in.n_elem, in.n_leak, cw, (cw & 0x300) == 0 ? "PC24" : "not PC24", _mm_getcsr(),
            GetCurrentThreadId(), At<uint32_t>(kStepCounter));
    }
    Stats();
}

uint8_t* MakeTrampoline() {
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) return nullptr;
    memcpy(t, kOrig, 6);                                    // sub esp,25Ch
    t[6] = 0xE9;
    const int32_t rel = int32_t((kHydro + 6) - (uintptr_t(t) + 11));
    memcpy(t + 7, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 16);
    return t;
}

void ReadPatchConstants() {
    memset(&g_patch, 0, sizeof g_patch);
    const uint8_t* s = reinterpret_cast<const uint8_t*>(kHeelSite);
    if (s[0] == 0xE9 && kHeelSite + 5 + *reinterpret_cast<const int32_t*>(s + 1) == kHeelCave) {
        g_patch.heel = 1;
        memcpy(&g_patch.heel_k, reinterpret_cast<const void*>(0xCE1200), 20);
        const uint8_t* w = reinterpret_cast<const uint8_t*>(kWrSite);
        if (w[0] == 0xE9 && kWrSite + 5 + *reinterpret_cast<const int32_t*>(w + 1) == kWrCave) {
            g_patch.waveroll = 1;
            memcpy(&g_patch.wr_kh, reinterpret_cast<const void*>(0xCE1980), 24);
            memcpy(&g_patch.wr_roll, reinterpret_cast<const void*>(0xCE1998), 8);
            memcpy(&g_patch.wr_k1, reinterpret_cast<const void*>(0xCE19A0), 16);
            memcpy(&g_patch.wr_p1, reinterpret_cast<const void*>(0xCE19B0), 8);
        }
    }
}

// ---------------------------------------------------------------- P3c: lai 0x92E8C0 + toc do doc 0x92D300
constexpr uintptr_t kSteer = ::game::exe::fn::unitController::applySteering, kAxial = ::game::exe::fn::ship::drive, kYawRate = ::game::exe::fn::ship::yawRateNow, kAtanCrt = ::game::exe::fn::libcrt::atan;
const uint8_t kSteerOrig[7] = {0x83, 0xEC, 0x58, 0xD9, 0x44, 0x24, 0x60};   // sub esp,58h ; fld [esp+60h]
const uint8_t kAxialOrig[6] = {0x83, 0xEC, 0x44, 0x56, 0x8B, 0xF1};         // sub esp,44h ; push esi ; mov esi,ecx
using MotionFn = void(__thiscall*)(uint8_t*, float, float);
using YawFn = float(__thiscall*)(void*, float);
MotionFn g_steerTramp, g_axialTramp;

float __cdecl YawCb(void* unit, float rudder) { return reinterpret_cast<YawFn>(kYawRate)(unit, rudder); }
float __cdecl AtanCb(void*, float x) {                 // CRT _CIatan: doi so va ket qua o ST(0)
    float r;
    __asm {
        fld x
        mov eax, kAtanCrt
        call eax
        fstp r
    }
    return r;
}

MotionFn MakeTramp(const uint8_t* orig, size_t n, uintptr_t fn) {
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) return nullptr;
    memcpy(t, orig, n);
    t[n] = 0xE9;
    const int32_t rel = int32_t((fn + n) - (uintptr_t(t) + n + 5));
    memcpy(t + n + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return reinterpret_cast<MotionFn>(t);
}

void __fastcall SteerHook(uint8_t* ctrl, void*, float toTurn, float dt) {
    InterlockedIncrement(&g_steerCalls);
    uint8_t* unit = Field<uint8_t*>(ctrl, 0x1C);
    uint8_t* body = Field<uint8_t*>(ctrl, 0x2C);
    uint8_t* st = At<uint8_t*>(kShipGlobals);
    uint8_t* mot = Ptr(body) ? Field<uint8_t*>(body, 4) : nullptr;
    if (!Ptr(unit) || !Ptr(mot) || !Ptr(st)) { g_steerTramp(ctrl, toTurn, dt); return; }
    BspsSteerIn in{};
    in.dt = dt; in.to_turn = toTurn; in.rudder = Field<float>(ctrl, 0x80);
    memcpy(in.body, body + 8, 48);
    memcpy(in.w, mot + 0x0C, 12);
    void** vt = *reinterpret_cast<void***>(unit);
    in.kind0e = reinterpret_cast<KindFn>(vt[0x5C / 4])(unit, 0x0E) ? 1 : 0;
    in.unit_1030 = Field<float>(unit, 0x1030);
    in.g220 = Field<float>(st, 0x220); in.g224 = Field<float>(st, 0x224);
    BspsSteerOut o;
    if (g_replace) {
        bsps_steer(&in, YawCb, AtanCb, unit, &o);
        Field<float>(ctrl, 0x80) = o.rudder;
        reinterpret_cast<VecFn>(kSetAng)(body, o.w);
        return;
    }
    g_steerTramp(ctrl, toTurn, dt);
    bsps_steer(&in, YawCb, AtanCb, unit, &o);
    if (!Same(Field<float>(ctrl, 0x80), o.rudder) || !Same(Field<float>(mot, 0x0C), o.w[0]) ||
        !Same(Field<float>(mot, 0x10), o.w[1]) || !Same(Field<float>(mot, 0x14), o.w[2])) {
        if (InterlockedIncrement(&g_steerDiff) <= 10)
            Log("shipphys: steer DIFF: rudder orig %g lib %g, w orig %g %g %g lib %g %g %g", Field<float>(ctrl, 0x80), o.rudder,
                Field<float>(mot, 0x0C), Field<float>(mot, 0x10), Field<float>(mot, 0x14), o.w[0], o.w[1], o.w[2]);
    }
}

void __fastcall AxialHook(uint8_t* ctrl, void*, float target, float dt) {
    InterlockedIncrement(&g_axialCalls);
    uint8_t* unit = Field<uint8_t*>(ctrl, 0x1C);
    uint8_t* body = Field<uint8_t*>(ctrl, 0x2C);
    uint8_t* st = At<uint8_t*>(kShipGlobals);
    uint8_t* mot = Ptr(body) ? Field<uint8_t*>(body, 4) : nullptr;
    uint8_t* cls = Ptr(unit) ? Field<uint8_t*>(unit, 0x538) : nullptr;
    if (!Ptr(mot) || !Ptr(st) || !Ptr(cls)) { g_axialTramp(ctrl, target, dt); return; }
    BspsAxialIn in{};
    in.dt = dt; in.target = target;
    memcpy(in.body, body + 8, 48);
    memcpy(in.v, mot, 12);
    in.accel = Field<float>(cls, 0x504); in.retard = Field<float>(cls, 0x508);
    in.unit_1038 = Field<float>(unit, 0x1038); in.g228 = Field<float>(st, 0x228);
    BspsAxialOut o;
    if (g_replace) {
        bsps_axial(&in, &o);
        reinterpret_cast<VecFn>(kSetLin)(body, o.v);
        return;
    }
    g_axialTramp(ctrl, target, dt);
    bsps_axial(&in, &o);
    if (!Same(Field<float>(mot, 0), o.v[0]) || !Same(Field<float>(mot, 4), o.v[1]) || !Same(Field<float>(mot, 8), o.v[2])) {
        if (InterlockedIncrement(&g_axialDiff) <= 10)
            Log("shipphys: axial DIFF: v orig %g %g %g lib %g %g %g (target %g)", Field<float>(mot, 0), Field<float>(mot, 4),
                Field<float>(mot, 8), o.v[0], o.v[1], o.v[2], target);
    }
}

// COMP line (MOD/native/COMP_LINE.md, 09/12): chi doc bo dem. calls = hydro do C++ lam/so + lai + toc do doc;
// fallback = hydro tra ve ban goc (Snapshot that bai / lib rc != 0), chi tinh o replace (shadow thuan = 0).
// g_replace doc moi lan: SetReplace() co the doi sau Install.
void Comp(CompStats& s) {
    s.calls = (g_calls - g_fallback) + g_steerCalls + g_axialCalls;
    s.fallback = g_replace ? g_fallback : 0;
    s.bad = g_diffCalls + g_steerDiff + g_axialDiff;
    s.mode = g_replace ? "replace" : "shadow";
}
}  // namespace

void Install() {
    char mode[16] = {};
    IniString("shipphys", "mode", "shadow", mode, sizeof mode);
    g_replace = _stricmp(mode, "replace") == 0;
    g_traceLeft = IniInt("shipphys", "trace", 2000);
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_secStart);
    if (bsps_sizeof_in() != sizeof(BspsHydroIn)) { Log("shipphys: library struct size mismatch - NOT installed"); return; }
    ReadPatchConstants();
    HeelIni();
    g_tramp = reinterpret_cast<HydroFn>(MakeTrampoline());
    if (!g_tramp) { Log("shipphys: trampoline alloc failed - NOT installed"); return; }
    if (g_traceLeft > 0) g_trace = fopen("shiptrace.bin", "wb");
    if (!HookJmpCounted("shipphys", kHydro, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&HydroHook), &g_calls)) return;
    Log("shipphys: 0x9329C0 -> HydroHook, mode %s, HEEL %s, WAVEROLL %s, trace %ld calls -> shiptrace.bin, lib %08X",
        g_replace ? "replace" : "shadow", g_patch.heel ? "yes" : "no", g_patch.waveroll ? "yes" : "no", g_traceLeft, bsps_version());
    if (g_heelModel)
        Log("shipphys: [heel] model=1 (HEEL2 replaces the HEEL term%s): scale %.2f inward %.2f speed_loss %.2f zeta %.2f/%.2f fb %.2f turn_limit %u, sub_waveroll %d",
            g_replace ? "" : ", shadow: AddTorque(HEEL2 - HEEL)", g_heelP.scale, g_heelP.inward, g_heelP.speed_loss, g_heelP.zeta_cmd,
            g_heelP.zeta_body, g_heelP.fb, g_heelP.turn_limit, g_replace ? int(g_heelSubWr) : 0);
    CompRegister("shipphys", g_replace ? "replace" : "shadow", &Comp);
    if (IniInt("shipphys", "steer", 1)) {                // lai 0x92E8C0 (bo lai tre 0.5/s, yaw rate 2/s, chong lat 15 do)
        g_steerTramp = MakeTramp(kSteerOrig, sizeof kSteerOrig, kSteer);
        if (g_steerTramp && HookJmpCounted("shipphys steer", kSteer, kSteerOrig, sizeof kSteerOrig, reinterpret_cast<const void*>(&SteerHook), &g_steerCalls))
            Log("shipphys: 0x92E8C0 -> SteerHook");
    }
    if (IniInt("shipphys", "axial", 1)) {                // toc do doc 0x92D300 (gia toc +504h / ham +508h)
        g_axialTramp = MakeTramp(kAxialOrig, sizeof kAxialOrig, kAxial);
        if (g_axialTramp && HookJmpCounted("shipphys axial", kAxial, kAxialOrig, sizeof kAxialOrig, reinterpret_cast<const void*>(&AxialHook), &g_axialCalls))
            Log("shipphys: 0x92D300 -> AxialHook");
    }
}

void SetReplace(bool on) { g_replace = on; }
bool HeelLaw(BspsHeelParams& p, bool& subFade) { p = g_heelP; subFade = g_heelSubWr; return g_heelModel != 0; }
BspsHeelState* HeelOf(uint8_t* ctrl, uint8_t* unit, uint32_t& type) { HeelSlot* s = HeelFind(ctrl, unit); type = s->type; return &s->st; }
}  // namespace ultra::shipphys
