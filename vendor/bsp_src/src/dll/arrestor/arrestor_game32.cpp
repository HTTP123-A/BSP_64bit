// arrestor_game32.cpp - [arrestor] carrier arresting wires + tail hook in bsp_ultra.dll (arrestor_hybrid_p1, claude3
// 10/12/2026). CHUA THU in game. Design: MOD\agents\claude3\arrestor_wire_design (DESIGN.md, EXE_MAP.md); notes for the
// merge: HOOK_NOTES.md of the job. The decisions are in arrestor_host.cpp (pure C++, tested offline), the wire physics in
// arrestor_core.cpp; this file only reads the exe and owns the hooks.
//
// The exe already has one abstract wire that ALWAYS catches (disassembly 10/12, bytes equal in bsp_vanilla.exe,
// battlestationspacific.exe.orig and the installed F619B431 exe):
//   0x7C71E0 (plane attaches to the carrier deck) seeds it: 0x7C7417 call 0x7DB630 = thiscall(ctl, float seed) RET 4,
//            ctl+ACh = min(seed, MaxWireRope). ECX = ctl (plane+AB0h), ESI = plane, EDI = ship.
//   0x7DB680 PlaneFlight_CoreLaw thiscall(ctl, float dt, x, x, x) RET 10h, called at 0x7DC86E, 0x7DCD64, 0x7DD48E.
//            Runway mode ([ctl+FCh] == 1): wire += |v| x dt x WireRope (or 0 when +904h is clear), then at 0x7DC1A7
//            "if (wire > 0) dyn+0Ch -= wire" with dyn = [ctl+10h] = PlaneDynamics, +0Ch = body-z term that can only slow
//            the plane (0x7D8470: never reverses it) -> ctl+ACh is a deceleration in m/s^2.
// Hooks (all checked before any is written; all or none):
//   H-step  the 3 calls of 0x7DB680 -> CoreLawHook: core tick for planes with a slot, then the original.
//   H-seed  0x7C7417 call 0x7DB630 -> SeedHook: touchdown seed = core decision (0 until a pendant is caught).
//   H-wire  0x7DC1A7 (movss xmm1,[edi]; comiss xmm1,xmm0 = 7 bytes) -> WireThunk: [ctl+ACh] = core decision, then the
//           7 bytes, back to 0x7DC1AE. Registers, flags, x87/SSE kept (pushfd/pushad/fxsave like jetland).
//   H-rule  0x9B3F21 (land task rule call, shared with [ailand] through ailand::AddPreRule): slot per landing plane
//           (task+3FCh plane, task+428h ship = approach+30h, state = task+310h); wave-off/bolter -> done byte state+18h
//           of begin (task+5F0h) / final (task+610h) / park (task+638h): the exe rule switches to land/abort (throttle
//           1.0, climb, standby, queue again).
// Player-flown planes have no land task: no slot, stock wire (phase 2).
//   [arrestor]
//   enable=0            1 = install (default 0)
//   shadow=0            1 = hooks + core + log, but the game is not changed (stock wire, no abort)
//   config=arrestor.ini tables [arrestor.ww2]/[arrestor.jet] next to the exe; missing file = built-in tables
//   max_passes=2        failed passes of one plane, then the stock wire catches (0 = never)
//   log=1               0 outcomes only, 1 + pass/fallback/calibration lines, 2 + core trace
//   (more keys: arrestor_host.h Settings, ReadSettings below)
#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#include "arrestor_host.h"
#include "arrestor_visual.h"   // arrestor_p2_visual
#include "luabridge.h"        // arrestor_p2_visual: Ultra.ArrestorEvents

namespace ultra::arrestor {
namespace {
using ::arrestor::Pose;
using ::arrestor::V3;
namespace ah = ::arrestor::host;

constexpr uintptr_t kCoreLaw = 0x7DB680, kSeedFn = 0x7DB630, kSeedSite = 0x7C7417, kWireSite = 0x7DC1A7, kRefresh = 0x414DB0;
constexpr uintptr_t kCoreLawSites[3] = {0x7DC86E, 0x7DCD64, 0x7DD48E};
constexpr uint8_t kWireOrig[7] = {0xF3, 0x0F, 0x10, 0x0F, 0x0F, 0x2F, 0xC8};   // movss xmm1,[edi] / comiss xmm1,xmm0
constexpr uint32_t kStateOff[8] = {0x4C4, 0x500, 0x598, 0x5B8, 0x5D8, 0x5F8, 0x620, 0x64C};   // = ailand

using CoreLawFn = void(__thiscall*)(uint8_t* ctl, uint32_t dt, uint32_t a2, uint32_t a3, uint32_t a4);
using SeedFn = void(__thiscall*)(uint8_t* ctl, float seed);
using RefreshFn = void(__thiscall*)(void* ent);
const auto CoreLawOrig = reinterpret_cast<CoreLawFn>(kCoreLaw);
const auto SeedOrig = reinterpret_cast<SeedFn>(kSeedFn);
const auto RefreshOrig = reinterpret_cast<RefreshFn>(kRefresh);

ah::Host* g_host;            // created once in Install, never freed (exit: other threads may still step)
SRWLOCK g_lock = SRWLOCK_INIT;
volatile long g_active;      // slots in use (fast path without the lock)
volatile long g_faults, g_ruleFaults, g_writes;
bool g_shadow, g_refresh = true;
float g_jetMinMaxSpd = 110.f;
uintptr_t g_wireBack = kWireSite + 7;

struct Lock {
    Lock() { AcquireSRWLockExclusive(&g_lock); }
    ~Lock() { g_active = g_host->ActiveSlots(); ReleaseSRWLockExclusive(&g_lock); }
};

void HostLog(const char* line) { Log("%s", line); }

// world pose of an entity: 4x4 at +CCh, rows = model x / y / z axes in world, row 3 = translation (+FCh). Rows are
// normalised (some models carry a scale). The exe refreshes a stale matrix (+C8h == 0) with 0x414DB0 before reading
// it (0x7DBE1F, 0x6BEE4D, 0x7C5B01): done here the same way ([arrestor] refresh=1).
void ReadPose(uint8_t* e, Pose& p) {
    if (g_refresh && e[0xC8] == 0) RefreshOrig(e);
    const float* m = reinterpret_cast<const float*>(e + 0xCC);
    for (int c = 0; c < 3; ++c) {
        const float x = m[4 * c], y = m[4 * c + 1], z = m[4 * c + 2];
        const float l2 = x * x + y * y + z * z;
        const float inv = l2 > 1e-12f ? 1.f / sqrtf(l2) : 0.f;
        p.r[0][c] = x * inv; p.r[1][c] = y * inv; p.r[2][c] = z * inv;
    }
    p.t = {m[12], m[13], m[14]};
}

// everything the core needs from the exe; false = not readable / not a carrier runway (no exception escapes)
bool ReadGame(uint8_t* ctl, float dt, const void* shipKey, ah::PlaneIn& p, ah::ShipIn& s) {
    __try {
        uint8_t* plane = Field<uint8_t*>(ctl, 0x8);
        uint8_t* ship = static_cast<uint8_t*>(const_cast<void*>(shipKey));
        if (!Ptr(plane) || !Ptr(ship)) return false;
        uint8_t* cls = Field<uint8_t*>(plane, 0x538);
        uint8_t* scls = Field<uint8_t*>(ship, 0x538);
        if (!Ptr(cls) || !Ptr(scls)) return false;
        s.key = ship;
        s.runwayCenter = {Field<float>(scls, 0x814), Field<float>(scls, 0x818), Field<float>(scls, 0x81C)};
        s.runwayWidth = Field<float>(scls, 0x820);
        s.runwayLength = Field<float>(scls, 0x824);
        if (!(s.runwayLength > 50.f && s.runwayLength < 600.f && s.runwayWidth > 5.f && s.runwayWidth < 120.f)) return false;
        ReadPose(ship, s.pose);
        p.key = plane;
        p.cls = cls;
        p.dt = dt;
        ReadPose(plane, p.pose);
        p.stallSpd = Field<float>(cls, 0x184);
        p.jet = Field<uint8_t>(cls, 0x144) != 0 || (g_jetMinMaxSpd > 0.f && Field<float>(cls, 0x188) >= g_jetMinMaxSpd);
        p.wheelHeight = Field<float>(cls, 0x1FC);
        p.throttle = Field<float>(plane, 0x9F0);
        const uint8_t* act = Field<uint8_t*>(plane, 0xDEC);   // gear channel as 0x7C7220 reads it
        p.gearDown = !Ptr(act) || act[0x28] == 0 || Field<float>(act, 0x2C) >= 0.99f;
        p.onDeckMode = Field<int32_t>(ctl, 0xFC) == 1;
        p.landed = plane[0x904] != 0;
        p.overThisDeck = false;
        p.heightOverDeck = Field<float>(plane, 0xBFC);
        const uint8_t* holder = Field<uint8_t*>(plane, 0xBF4);
        if (plane[0xBF8] && Ptr(holder)) {
            const uint8_t* blk = Field<uint8_t*>(holder, 0x4);
            p.overThisDeck = Ptr(blk) && Field<uint8_t*>(blk, 0x7C) == ship;   // 0x7C7244: owner = [[holder+4]+7Ch]
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (InterlockedIncrement(&g_faults) <= 10) Log("arrestor: read fault (ctl %p)", static_cast<void*>(ctl));
        return false;
    }
}

// [ctl+8h] = plane (0x7DBE1C); nullptr on a fault
const void* PlaneOf(const uint8_t* ctl) {
    __try { return Field<void*>(ctl, 0x8); } __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}

void StepPre(uint8_t* ctl, float dt) {
    if (g_active == 0) return;
    const void* plane = PlaneOf(ctl);
    if (!plane) return;
    ah::PlaneIn p{};
    ah::ShipIn s{};
    Lock lk;
    const void* ship = g_host->ShipFor(plane);
    if (!ship) return;
    if (!ReadGame(ctl, dt, ship, p, s)) return;
    g_host->OnStep(p, s);
}

bool g_visHooks = false;   // arrestor_p2_visual ([arrestor] visual_hooks, VISUAL section below)
void VisPlane(uint8_t* ctl);
void __fastcall CoreLawHook(uint8_t* ctl, void*, uint32_t dt, uint32_t a2, uint32_t a3, uint32_t a4) {
    float fdt;
    memcpy(&fdt, &dt, 4);
    StepPre(ctl, fdt);
    CoreLawOrig(ctl, dt, a2, a3, a4);
    if (g_visHooks) VisPlane(ctl);   // arrestor_p2_visual
}

void __fastcall SeedHook(uint8_t* ctl, void*, float seed) {
    float use = seed;
    if (g_active) {
        const void* plane = PlaneOf(ctl);
        float v = 0.f;
        bool mine;
        { Lock lk; mine = g_host->OnSeed(plane, seed, &v); }
        if (mine && !g_shadow) use = v;
    }
    SeedOrig(ctl, use);
}

bool WriteWire(uint8_t* ctl, float v) {
    __try { Field<float>(ctl, 0xAC) = v; return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void __cdecl WireApply(uint8_t* ctl) {
    if (g_active == 0) return;
    const void* plane = PlaneOf(ctl);
    if (!plane) return;
    float v = 0.f;
    bool mine;
    { Lock lk; mine = g_host->OnDeckWire(plane, &v); }
    if (!mine || g_shadow) return;
    if (WriteWire(ctl, v)) InterlockedIncrement(&g_writes);
    else if (InterlockedIncrement(&g_faults) <= 10) Log("arrestor: wire write fault (ctl %p)", static_cast<void*>(ctl));
}

__declspec(naked) void WireThunk() {
    __asm {
        pushfd
        pushad
        cld
        mov ebx, esp
        sub esp, 512
        and esp, 0FFFFFFF0h
        fxsave [esp]
        push esi                    // ctl (0x7DB680: ESI = ctl through the whole runway branch)
        call WireApply
        add esp, 4
        fxrstor [esp]
        mov esp, ebx
        popad
        popfd
        movss xmm1, dword ptr [edi]  // the 7 replaced bytes (EDI = ctl+ACh since 0x7DBF06)
        comiss xmm1, xmm0
        jmp dword ptr [g_wireBack]
    }
}

int StateIdx(const uint8_t* task) {
    const uintptr_t st = Field<uintptr_t>(task, 0x310);
    for (int i = 0; i < 8; ++i) if (st == reinterpret_cast<uintptr_t>(task) + kStateOff[i]) return i;
    return ah::S_UNKNOWN;
}

bool ReadTask(const uint8_t* task, const void*& plane, const void*& ship, int& state) {
    __try {
        state = StateIdx(task);
        plane = Field<void*>(task, 0x3FC);
        ship = Field<void*>(task, 0x428);
        return Ptr(plane) && Ptr(ship);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (InterlockedIncrement(&g_ruleFaults) <= 10) Log("arrestor: land task read fault (task %p)", static_cast<const void*>(task));
        return false;
    }
}

bool SetDone(uint8_t* task, int state) {
    __try { task[kStateOff[state] + 0x18] = 1; return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void PreRule(uint8_t* task) {
    const void* plane = nullptr; const void* ship = nullptr;
    int state = ah::S_UNKNOWN;
    if (!ReadTask(task, plane, ship, state)) return;
    ah::Action a;
    { Lock lk; a = g_host->OnRule(task, plane, ship, state); }
    // done byte: begin 5F0h / final 610h / park 638h -> the exe rule -> land/abort
    if (a == ah::A_ABORT && !g_shadow && state >= ah::S_BEGIN && state <= ah::S_PARK && !SetDone(task, state))
        InterlockedIncrement(&g_ruleFaults);
}

bool CallTo(uintptr_t site, uintptr_t target) {
    const auto* c = reinterpret_cast<const uint8_t*>(site);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    return c[0] == 0xE8 && site + 5 + rel == target;
}

bool PatchCall(uintptr_t site, const void* fn) {
    auto* c = reinterpret_cast<uint8_t*>(site);
    DWORD old;
    if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("arrestor: VirtualProtect %08X failed %lu", site, GetLastError()); return false; }
    const int32_t nrel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(fn) - (site + 5));
    memcpy(c + 1, &nrel, 4);
    VirtualProtect(c, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), c, 5);
    return true;
}

ah::Settings ReadSettings() {
    ah::Settings s;
    s.maxPasses = IniInt("arrestor", "max_passes", s.maxPasses);
    s.thrustAcc = IniFloat("arrestor", "thrust_acc", s.thrustAcc);
    s.holdAcc = IniFloat("arrestor", "hold_acc", s.holdAcc);
    s.accelScale = IniFloat("arrestor", "accel_scale", s.accelScale);
    s.aiTolScale = IniFloat("arrestor", "ai_tol_scale", s.aiTolScale);
    s.aiWireHeight = IniFloat("arrestor", "ai_wire_height", s.aiWireHeight);
    s.hookFromGear = IniInt("arrestor", "hook_from_gear", s.hookFromGear) != 0;
    s.aiGlideGate = IniInt("arrestor", "ai_glide_gate", s.aiGlideGate) != 0;
    s.aiSinkMax = IniFloat("arrestor", "ai_sink_max", s.aiSinkMax);
    s.abortOnFail = IniInt("arrestor", "abort_on_fail", s.abortOnFail) != 0;
    s.syncSpeed = IniInt("arrestor", "sync_speed", s.syncSpeed) != 0;
    s.autoDeckY = IniInt("arrestor", "auto_deck_y", s.autoDeckY) != 0;
    s.deckDy = IniFloat("arrestor", "deck_dy", s.deckDy);
    s.deckDz = IniFloat("arrestor", "deck_dz", s.deckDz);
    s.hookMargin = IniFloat("arrestor", "hook_margin", s.hookMargin);
    s.staleSteps = IniInt("arrestor", "stale_steps", s.staleSteps);
    s.staleRules = IniInt("arrestor", "stale_rules", s.staleRules);
    s.wind = {IniFloat("arrestor", "wind_x", 0.f), 0.f, IniFloat("arrestor", "wind_z", 0.f)};
    s.logLevel = IniInt("arrestor", "log", s.logLevel);
    s.shadow = IniInt("arrestor", "shadow", 0) != 0;
    return s;
}

// ===================================================================== VISUAL (arrestor_p2_visual, claude3 10/12, CHUA THU)
// [arrestor] visual=1: pendants and tail hooks drawn from the core state by posing model items (no renderer of our own).
// Exe facts (capstone on battlestationspacific.exe, read only, 10/12):
//   0x71AD50 FindItem thiscall(holder, const char* note) RET 4 -> item* or 0. holder = [[entity+360h]+160h] for ships
//            (0x8346E0 "csavar_1..", rudders) and planes (0x7D0850 "engine"/"rotor"/"rotor_still").
//   item vtbl[38h] = 0xB6DB10 SetLocalMatrix thiscall(item, const float m[16]) RET 4: copies to item+B0h (rows,
//            translation +E0h), then the dirty/notify path. The stock rudder/radar code poses items this way, every frame,
//            from 0x834E90 (ship parts update, thiscall(ship, float dt) RET 4, one caller: 0x825D7E call 0x834E90).
//   Items without animation channels keep what was written (the wire / hook items are new: no channel).
// Hooks: 0x825D7E call -> ShipPartsHook (original first, then the wires of that ship); plane hook arms from CoreLawHook
// (after StepPre, planes the core manages only). Sounds: Lua Ultra.ArrestorEvents() (lua\arrestor_fx.lua of the job).
namespace av = ::arrestor::vis;
using ::arrestor::WireVisual;
using ::arrestor::kMaxWires;
constexpr int kMaxWiresVis = kMaxWires;   // wire pictures per model (make_wires.ps1 makes 6)
constexpr uintptr_t kFindItem = 0x71AD50, kSetLocal = 0xB6DB10, kShipParts = 0x834E90, kShipPartsSite = 0x825D7E;
constexpr uint8_t kFindItemOrig[7] = {0x83, 0xEC, 0x08, 0x55, 0x56, 0x57, 0x8B};
constexpr uint8_t kSetLocalOrig[8] = {0x8B, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1, 0x50};
using FindItemFn = void*(__thiscall*)(void* holder, const char* note);
using SetLocalFn = void(__thiscall*)(void* item, const float* m);
using ShipPartsFn = void(__thiscall*)(void* ship, float dt);
const auto FindItemOrig = reinterpret_cast<FindItemFn>(kFindItem);
const auto ShipPartsOrig = reinterpret_cast<ShipPartsFn>(kShipParts);

bool g_visWires = false, g_visEventsOn = false;
float g_visTol = 4.5f;
unsigned g_visEvAge = 3000;
volatile long g_visCarriers, g_visWirePoses, g_visWireRests, g_visHookPlanes, g_visHookPoses, g_visHookRests, g_visFaults, g_visLuaEvents;
volatile long g_visPosedPlanes;   // hook arms not at their stock picture now (fast path of the plane step)
volatile long g_visHookNoItem;    // arrestor_waveoff_1012: managed planes whose model has no "arrestor_hook" item (MERGE3: A6M zero.MMOD)
av::EventQueue g_events;          // under g_lock

void VisFault(const char* what, const void* p) {
    if (InterlockedIncrement(&g_visFaults) <= 10) Log("arrestor visual: %s (%p)", what, p);
}
void* HolderOf(const uint8_t* ent) {   // [[ent+360h]+160h], nullptr on a fault
    __try {
        const uint8_t* a = Field<uint8_t*>(ent, 0x360);
        if (!Ptr(a)) return nullptr;
        void* h = Field<void*>(a, 0x160);
        return Ptr(h) ? h : nullptr;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}
void* FindItemSafe(void* holder, const char* note) {
    __try { return FindItemOrig(holder, note); } __except (EXCEPTION_EXECUTE_HANDLER) { return reinterpret_cast<void*>(1); }
}
bool ReadLocal(const void* item, float m[16]) {
    __try { memcpy(m, static_cast<const uint8_t*>(item) + 0xB0, 64); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
// only through the stock vtable slot, and only when that slot is the known 0xB6DB10 (another item class: no write)
bool SetLocalSafe(void* item, const float m[16]) {
    __try {
        void** vt = *static_cast<void***>(item);
        if (!Ptr(vt) || reinterpret_cast<uintptr_t>(vt[0x38 / 4]) != kSetLocal) return false;
        reinterpret_cast<SetLocalFn>(vt[0x38 / 4])(item, m);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
V3 Tr(const float m[16]) { return {m[12], m[13], m[14]}; }
bool ReadPoseSafe(uint8_t* e, Pose& p) {
    __try { ReadPose(e, p); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ---- carriers
struct ShipVis {
    const void* ship = nullptr; const void* scls = nullptr; void* holder = nullptr;
    int state = 0;                  // 0 free, 1 no wire items, 2 wires
    void* item[kMaxWiresVis][2] = {};
    av::ShipPics pics;              // rest matrices, z, posed, edges (pure part: arrestor_visual.cpp PlanShip)
    unsigned long long use = 0;
};
ShipVis g_sv[16];
unsigned long long g_svClock;

bool CarrierClass(const uint8_t* ship, const void*& scls) {
    __try {
        scls = Field<void*>(ship, 0x538);
        if (!Ptr(scls)) return false;
        const float len = Field<float>(scls, 0x824);
        return len > 50.f && len < 600.f;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void BuildShip(ShipVis& e, const void* ship, const void* scls, void* holder) {
    e = ShipVis{};
    e.ship = ship; e.scls = scls; e.holder = holder; e.state = 1;
    char note[24];
    av::ShipPics& p = e.pics;
    for (int w = 1; w <= kMaxWiresVis; ++w) {
        void* it[2];
        for (int side = 0; side < 2; ++side) {
            snprintf(note, sizeof note, "arrestor_w%d%c", w, side ? 'b' : 'a');
            it[side] = FindItemSafe(holder, note);
            if (it[side] == reinterpret_cast<void*>(1)) { VisFault("FindItem fault", holder); return; }
        }
        if (!it[0] || !it[1]) continue;   // wire left out of this model (no deck under it)
        const int j = p.n;
        if (!ReadLocal(it[0], p.rest[j][0]) || !ReadLocal(it[1], p.rest[j][1])) { VisFault("item matrix read fault", it[0]); continue; }
        e.item[j][0] = it[0]; e.item[j][1] = it[1];
        p.z[j] = p.rest[j][0][14];
        ++p.n;
    }
    if (p.n > 0) {
        e.state = 2;
        InterlockedIncrement(&g_visCarriers);
        Log("arrestor visual: ship %p has %d wire picture(s), z %.1f .. %.1f", ship, p.n, double(p.z[0]), double(p.z[p.n - 1]));
    }
}

ShipVis* ShipEntry(const void* ship, const void* scls, void* holder) {
    ++g_svClock;
    ShipVis* old = &g_sv[0];
    for (ShipVis& e : g_sv) {
        if (e.state && e.ship == ship) {
            if (e.scls != scls || e.holder != holder) BuildShip(e, ship, scls, holder);   // a new ship at the same address
            e.use = g_svClock;
            return &e;
        }
        if (!e.state) old = &e;
        else if (old->state && e.use < old->use) old = &e;
    }
    BuildShip(*old, ship, scls, holder);
    old->use = g_svClock;
    return old;
}

void VisShip(uint8_t* ship, float dt) {
    const void* scls = nullptr;
    if (!CarrierClass(ship, scls)) return;
    void* holder = HolderOf(ship);
    if (!holder) return;
    ShipVis* e = ShipEntry(ship, scls, holder);
    if (e->state != 2) return;
    WireVisual wv[kMaxWires];
    int n;
    { Lock lk; n = g_host->WireVisuals(ship, dt, wv, kMaxWires); }
    av::PicWrite w[2 * kMaxWiresVis];
    av::PicEvent ev[kMaxWires];
    int nev = 0;
    av::PlanStats st;
    const int k = av::PlanShip(e->pics, wv, n, g_visTol, w, 2 * kMaxWiresVis, ev, kMaxWires, &nev, &st);
    for (int q = 0; q < k; ++q)
        if (!SetLocalSafe(e->item[w[q].j][w[q].side], w[q].m)) VisFault("SetLocalMatrix refused / fault (item class?)", e->item[w[q].j][w[q].side]);
    if (st.poses) InterlockedExchangeAdd(&g_visWirePoses, st.poses);
    if (st.rests) InterlockedExchangeAdd(&g_visWireRests, st.rests);
    if (st.faults) VisFault("model wire not across the core runway centre line", ship);
    if (nev && g_visEventsOn) {
        Pose pose{};
        if (!ReadPoseSafe(ship, pose)) { VisFault("ship pose read fault", ship); return; }
        Lock lk;
        for (int q = 0; q < nev; ++q) g_events.Push(ev[q].kind, pose.Apply(ev[q].local), GetTickCount());
    }
}

void __fastcall ShipPartsHook(uint8_t* ship, void*, float dt) {
    ShipPartsOrig(ship, dt);
    if (g_visWires) VisShip(ship, dt);
}

// ---- planes (cache under g_lock: plane steps may come from more than one thread)
struct PlaneVis {
    const void* plane = nullptr; const void* cls = nullptr; void* holder = nullptr;
    int state = 0;                  // 0 free, 1 no hook item, 2 arm
    void* arm = nullptr; void* base = nullptr;
    float beta = 0.f;               // Note angle of the base (hb), degrees
    bool posed = false;
    unsigned long long use = 0;
};
PlaneVis g_pv[48];
unsigned long long g_pvClock;
float g_hookOffsetDeg = 30.f;       // no base Note: the stock tip is taken as this far below the aft axis

void BuildPlane(PlaneVis& e, const void* plane, const void* cls, void* holder) {
    if (e.posed) InterlockedDecrement(&g_visPosedPlanes);
    e = PlaneVis{};
    e.plane = plane; e.cls = cls; e.holder = holder; e.state = 1;
    void* arm = FindItemSafe(holder, "arrestor_hook");
    if (!arm || arm == reinterpret_cast<void*>(1)) {
        // arrestor_waveoff_1012: was silent, so hook_planes=0 could not be told from "never armed" (MERGE3 TRN3 flies class
        // 150 A6M Zero = models/planes/japan/zero.MMOD, not one of the 13 make_hooks.ps1 models)
        if (!arm && InterlockedIncrement(&g_visHookNoItem) <= 5) Log("arrestor visual: plane %p class %p: model has no 'arrestor_hook' item - stock hook picture", plane, cls);
        return;
    }
    e.arm = arm; e.state = 2; e.beta = g_hookOffsetDeg;
    char note[24];
    for (int d = -45; d <= 60; ++d) {
        av::HookBaseNote(d, note, sizeof note);
        void* b = FindItemSafe(holder, note);
        if (b && b != reinterpret_cast<void*>(1)) { e.base = b; e.beta = float(d); break; }
    }
    InterlockedIncrement(&g_visHookPlanes);
}

PlaneVis* PlaneEntry(const void* plane, bool create) {   // g_lock held
    ++g_pvClock;
    PlaneVis* old = &g_pv[0];
    for (PlaneVis& e : g_pv) {
        if (e.state && e.plane == plane) { e.use = g_pvClock; return &e; }
        if (!e.state) old = &e;
        else if (old->state && e.use < old->use) old = &e;
    }
    if (!create) return nullptr;
    old->state = 0;
    return old;
}

bool PlaneClass(const uint8_t* plane, const void*& cls) {
    __try { cls = Field<void*>(plane, 0x538); return Ptr(cls); } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void VisPlane(uint8_t* ctl) {
    if (g_active == 0 && g_visPosedPlanes == 0) return;
    const void* plane = PlaneOf(ctl);
    if (!plane) return;
    Lock lk;
    float c = 1.f, s = 0.f;
    const bool managed = g_host->HookAngle(plane, &c, &s);
    PlaneVis* e = PlaneEntry(plane, managed);
    if (!e) return;
    if (!managed) {
        if (e->state == 2 && e->posed) {
            float id[16];
            av::Identity(id);
            if (!SetLocalSafe(e->arm, id)) VisFault("hook arm reset refused / fault", e->arm);
            e->posed = false;
            InterlockedDecrement(&g_visPosedPlanes);
            InterlockedIncrement(&g_visHookRests);
        }
        return;
    }
    const void* cls = nullptr;
    void* holder = HolderOf(static_cast<const uint8_t*>(plane));
    if (!PlaneClass(static_cast<const uint8_t*>(plane), cls) || !holder) return;
    if (!e->state || e->cls != cls || e->holder != holder) BuildPlane(*e, plane, cls, holder);
    if (e->state != 2) return;
    float bl[16];
    float cs = 1.f, ss = 0.f;
    if (e->base && ReadLocal(e->base, bl)) av::Sigma(bl, e->beta, &cs, &ss);
    else { av::Identity(bl); av::Sigma(bl, e->beta, &cs, &ss); }
    float m[16];
    av::HookArm(c, s, cs, ss, m);
    if (!SetLocalSafe(e->arm, m)) { VisFault("hook arm SetLocalMatrix refused / fault", e->arm); return; }
    if (!e->posed) { e->posed = true; InterlockedIncrement(&g_visPosedPlanes); }
    InterlockedIncrement(&g_visHookPoses);
}

// Lua: Ultra.ArrestorEvents() -> kind, x, y, z, kind, x, y, z ... (world points; 1 catch, 2 pendant parted, 3 released);
// nothing when the queue is empty. Events older than visual_event_age_ms are dropped.
int __fastcall LuaArrestorEvents(lua::State* L) {
    av::Event ev[8];
    int n;
    { Lock lk; n = g_events.Pop(ev, 8, GetTickCount(), g_visEvAge); }
    if (n == 0 || !lua::checkstack(L, 4 * n + 2)) return 0;
    for (int i = 0; i < n; ++i) {
        lua::pushnumber(L, double(ev[i].kind));
        lua::pushnumber(L, double(ev[i].x));
        lua::pushnumber(L, double(ev[i].y));
        lua::pushnumber(L, double(ev[i].z));
    }
    InterlockedExchangeAdd(&g_visLuaEvents, n);
    return 4 * n;
}

void InstallVisual() {
    if (!IniInt("arrestor", "visual", 0)) return;
    if (g_shadow && !IniInt("arrestor", "visual_shadow", 0)) { Log("arrestor visual: off in shadow mode ([arrestor] visual_shadow=1 to draw the core anyway)"); return; }
    if (!CallTo(kShipPartsSite, kShipParts)) { Log("arrestor visual: %08X is not call %08X - visual NOT installed", kShipPartsSite, kShipParts); return; }
    if (memcmp(reinterpret_cast<const void*>(kFindItem), kFindItemOrig, sizeof kFindItemOrig) != 0 ||
        memcmp(reinterpret_cast<const void*>(kSetLocal), kSetLocalOrig, sizeof kSetLocalOrig) != 0) {
        Log("arrestor visual: FindItem %08X / SetLocalMatrix %08X are not the stock bytes - visual NOT installed", kFindItem, kSetLocal);
        return;
    }
    g_visWires = IniInt("arrestor", "visual_wires", 1) != 0;
    g_visHooks = IniInt("arrestor", "visual_hooks", 1) != 0;
    g_visEventsOn = IniInt("arrestor", "visual_events", 1) != 0;
    g_visTol = IniFloat("arrestor", "visual_match_tol", 4.5f);
    g_visEvAge = static_cast<unsigned>(IniInt("arrestor", "visual_event_age_ms", 3000));
    g_hookOffsetDeg = IniFloat("arrestor", "visual_hook_offset_deg", 30.f);
    if (g_visWires) PatchCall(kShipPartsSite, reinterpret_cast<const void*>(&ShipPartsHook));
    if (g_visEventsOn) {
        luab::Add("ArrestorEvents", &LuaArrestorEvents);
        if (!luab::Install()) Log("arrestor visual: Lua bridge not installed - no catch sounds");
    }
    Log("arrestor visual: installed (wires %d via %08X -> %08X, hooks %d, events %d, match tol %.1f m) CHUA THU", int(g_visWires),
        kShipPartsSite, reinterpret_cast<uintptr_t>(&ShipPartsHook), int(g_visHooks), int(g_visEventsOn), double(g_visTol));
}
// =====================================================================

// <exe dir>\<config>; nullptr when missing (built-in tables then). Read once at Install.
char* ReadTables(char* path, unsigned cap) {
    char name[MAX_PATH];
    IniString("arrestor", "config", "arrestor.ini", name, sizeof name);
    GetModuleFileNameA(nullptr, path, cap);
    char* sl = strrchr(path, '\\');
    if (!sl || strlen(name) + 1 > cap - static_cast<unsigned>(sl + 1 - path)) return nullptr;
    lstrcpyA(sl + 1, name);
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return nullptr;
    const DWORD n = GetFileSize(h, nullptr);
    char* t = nullptr;
    if (n != INVALID_FILE_SIZE && n < (1u << 20)) {
        t = static_cast<char*>(HeapAlloc(GetProcessHeap(), 0, n + 1));
        DWORD got = 0;
        if (t && ReadFile(h, t, n, &got, nullptr) && got == n) t[n] = 0;
        else if (t) { HeapFree(GetProcessHeap(), 0, t); t = nullptr; }
    }
    CloseHandle(h);
    return t;
}
}  // namespace

void Install() {
    // 1. every site checked before anything is written
    bool ok = true;
    for (uintptr_t s : kCoreLawSites)
        if (!CallTo(s, kCoreLaw)) { Log("arrestor: %08X is not call %08X - NOT installed", s, kCoreLaw); ok = false; }
    if (!CallTo(kSeedSite, kSeedFn)) { Log("arrestor: %08X is not call %08X - NOT installed", kSeedSite, kSeedFn); ok = false; }
    if (memcmp(reinterpret_cast<const void*>(kWireSite), kWireOrig, sizeof kWireOrig) != 0) {
        Log("arrestor: bytes at %08X are not the stock movss/comiss - NOT installed", kWireSite);
        ok = false;
    }
    if (!ailand::CanAddPreRule()) { Log("arrestor: land task rule call 0x9B3F21 is not stock/ours - NOT installed"); ok = false; }
    if (!ok) return;

    g_shadow = IniInt("arrestor", "shadow", 0) != 0;
    g_refresh = IniInt("arrestor", "refresh", 1) != 0;
    g_jetMinMaxSpd = IniFloat("arrestor", "jet_min_maxspd", 110.f);
    const ah::Settings set = ReadSettings();
    char path[MAX_PATH];
    char* tables = ReadTables(path, sizeof path);
    static ah::Host* host = new ah::Host();   // leaked on purpose (see g_host)
    host->Init(set, tables, &HostLog);
    if (tables) { Log("arrestor: tables read from %s", path); HeapFree(GetProcessHeap(), 0, tables); }
    g_host = host;

    // 2. rule callback first (it creates the slots), then the per-step hooks
    if (!ailand::AddPreRule(&PreRule)) { Log("arrestor: pre-rule callback refused - NOT installed"); return; }
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(kWireSite), 7, PAGE_EXECUTE_READWRITE, &old)) {
        Log("arrestor: VirtualProtect %08X failed %lu - wire hook NOT installed (slots only log)", kWireSite, GetLastError());
    } else {
        uint8_t b[7] = {0xE9, 0, 0, 0, 0, 0x90, 0x90};
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&WireThunk) - (kWireSite + 5));
        memcpy(b + 1, &rel, 4);
        memcpy(reinterpret_cast<void*>(kWireSite), b, 7);
        VirtualProtect(reinterpret_cast<void*>(kWireSite), 7, old, &old);
        FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(kWireSite), 7);
    }
    PatchCall(kSeedSite, reinterpret_cast<const void*>(&SeedHook));
    for (uintptr_t s : kCoreLawSites) PatchCall(s, reinterpret_cast<const void*>(&CoreLawHook));
    Log("arrestor: installed%s: step calls %08X/%08X/%08X -> %08X, seed %08X, wire %08X -> %08X, rule via ailand (CHUA THU)",
        g_shadow ? " (SHADOW: game unchanged)" : "", kCoreLawSites[0], kCoreLawSites[1], kCoreLawSites[2],
        reinterpret_cast<uintptr_t>(&CoreLawHook), kSeedSite, kWireSite, reinterpret_cast<uintptr_t>(&WireThunk));
    // one COMP line: calls = landing outcomes, fallback = planes handed back to the stock wire, bad = read faults
    InstallVisual();   // arrestor_p2_visual: [arrestor] visual=1
    CompRegister("arrestor", g_shadow ? "shadow" : "replace", [](CompStats& c) {
        const ah::Stats& s = g_host->stats();   // counters only (reporter thread / exit): no lock, no exe call
        c.calls = s.landings;
        c.fallback = s.fallbacks;
        c.bad = g_faults + g_ruleFaults;
        Log("arrestor: summary rule %lld, steps %lld, core %lld, seeds %lld, wire writes %ld, aborts %lld, TRAP %lld, BOLTER %lld, "
            "WAVEOFF %lld, RAMP %lld, WIRE_BREAK %lld, DECK_IMPACT %lld, STOPPED %lld, fallback %lld, freed %lld",
            s.ruleCalls, s.steps, s.coreTicks, s.seeds, g_writes, s.aborts, s.outcome[1], s.outcome[2], s.outcome[3], s.outcome[4],
            s.outcome[5], s.outcome[6], s.stopped, s.fallbacks, s.freed);
        // L 10/12 (pipeline numeric checks): same counters as key=value; outcome 6 (core "Crash" = deck impact) is not a game crash
        Log("BSPCHECK arrestor_shadow=%d arrestor_rule=%lld arrestor_steps=%lld arrestor_core=%lld arrestor_touchdowns=%lld arrestor_landings=%lld "
            "arrestor_trap=%lld arrestor_bolter=%lld arrestor_waveoff=%lld arrestor_ramp=%lld arrestor_wire_break=%lld arrestor_deck_impact=%lld "
            "arrestor_stopped=%lld arrestor_unfinished=%lld arrestor_open=%lld arrestor_held_ticks=%lld arrestor_held_done=%lld arrestor_held_forced=%lld arrestor_foul_after_held=%lld arrestor_fallback=%lld arrestor_faults=%ld",
            g_shadow ? 1 : 0, s.ruleCalls, s.steps, s.coreTicks, s.touchdowns, s.landings, s.outcome[1], s.outcome[2], s.outcome[3], s.outcome[4],
            s.outcome[5], s.outcome[6], s.stopped, s.unfinished, g_host->LiveUnfinished(), s.heldTicks, s.heldDone, s.heldForced, s.foulAfterHeld, s.fallbacks, g_faults + g_ruleFaults);
        // arrestor_p2_visual: picture counters (pipeline numeric checks)
        Log("BSPCHECK arrestor_vis=%d arrestor_vis_carriers=%ld arrestor_vis_wire_poses=%ld arrestor_vis_wire_rests=%ld "
            "arrestor_vis_hook_planes=%ld arrestor_vis_hook_noitem=%ld arrestor_vis_hook_poses=%ld arrestor_vis_hook_rests=%ld arrestor_vis_events=%lld "
            "arrestor_vis_events_lua=%ld arrestor_vis_events_stale=%lld arrestor_vis_faults=%ld",
            int(g_visWires || g_visHooks), g_visCarriers, g_visWirePoses, g_visWireRests, g_visHookPlanes, g_visHookNoItem, g_visHookPoses, g_visHookRests,
            g_events.pushed(), g_visLuaEvents, g_events.stale() + g_events.dropped(), g_visFaults);
    });
}

}  // namespace ultra::arrestor
