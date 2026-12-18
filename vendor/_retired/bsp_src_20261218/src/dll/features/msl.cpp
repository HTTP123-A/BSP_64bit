// MSL step 1 (MIGRATE_NEXT 07/12 step 2): guidance of the smart anti-ship / cruise missiles in C++.
// Lua (scripts\global\smartweapons.lua) keeps the configuration (SmartGuide table), the target choice and the engine calls;
// the DLL keeps the per-missile track state (Lua: unit.MgP/MgTP/MgTV/MgT) and does the math (src\shared\msl_core.h).
//   Ultra.MslGuide(key, now, px, py, pz, tx, ty, tz, cruise, born, boostT [, SmartGuide])
//     -> ax, ay, az, dot   (point for EntityTurnToPosition, unit.MgAlign)   or nothing (no turn this call)
// Switch: bsp_ultra.ini [msl] enabled=1 (registers the Ultra table through the Lua bridge). Lua side: SmartGuide.native =
// "shadow" (both run, Lua steers, differences logged as MSLCHK), true (C++ steers), false (Lua only).
#include "ultra.h"
#include "luabridge.h"
#include "luacall.h"
#include "msl_core.h"

namespace ultra::msl {
GuideObserver g_guideObserver = nullptr;
namespace {
struct Slot {
    double key;
    double last;      // game time of the last call
    ::msl::GuideState st;
    uint32_t used;
};
constexpr int kSlots = 512;
Slot g_slot[kSlots];
uint32_t g_calls, g_steer, g_reused;

void ResetAll() {   // new Lua state (mission): the Lua unit tables are new, so is our state
    for (auto& s : g_slot) s = Slot{};
}

Slot& Find(double key, double now) {
    Slot* freeSlot = nullptr;
    Slot* oldest = nullptr;
    for (auto& s : g_slot) {
        if (s.used && s.key == key) {
            if (now + 1.0 < s.last) { s = Slot{}; s.used = 1; s.key = key; }   // game time went back: a new missile
            return s;
        }
        if (!s.used) { if (!freeSlot) freeSlot = &s; }
        else if (!oldest || s.last < oldest->last) oldest = &s;
    }
    Slot* s = freeSlot ? freeSlot : oldest;
    if (!freeSlot) ++g_reused;
    *s = Slot{};
    s->used = 1;
    s->key = key;
    return *s;
}

double Num(lua::State* L, int i) { return lua::tonumber(L, i); }   // never raises (0 for non-numbers)

void CfgField(lua::State* L, int t, const char* k, double& v) {
    lua::getfield(L, t, k);
    if (lua::type(L, -1) == lua::kNumber) v = lua::tonumber(L, -1);
    lua::settop(L, -2);
}

int __fastcall MslGuide(lua::State* L) {
    ::msl::GuideCfg cfg;
    if (lua::type(L, 12) == lua::kTable) {
        CfgField(L, 12, "turn", cfg.turn);
        CfgField(L, 12, "pitchOver", cfg.pitchOver);
        CfgField(L, 12, "dive", cfg.dive);
        CfgField(L, 12, "climb", cfg.climb);
        CfgField(L, 12, "glide", cfg.glide);
        CfgField(L, 12, "lead", cfg.lead);
    }
    const ::msl::GuideIn in{Num(L, 2), Num(L, 3), Num(L, 4), Num(L, 5), Num(L, 6), Num(L, 7), Num(L, 8), Num(L, 9), Num(L, 10), Num(L, 11)};
    Slot& s = Find(Num(L, 1), in.now);
    s.last = in.now;
    ::msl::GuideOut out;
    ::msl::GuideStep(s.st, in, cfg, out);
    // LOGIC64 (session G): sees every guidance call; with [logic64] guide=1 it may replace out by the 64-bit worker's answer
    // (only when it agrees within 1e-6 and on the steer flag), else out stays the 32-bit result
    if (g_guideObserver) g_guideObserver(Num(L, 1), in, cfg, out);
    ++g_calls;
    if ((g_calls & 0x3FFF) == 1) Log("msl: %u guidance calls, %u steering, %u slots reused", g_calls, g_steer, g_reused);
    if (!out.steer) return 0;
    ++g_steer;
    lua::pushnumber(L, out.ax);
    lua::pushnumber(L, out.ay);
    lua::pushnumber(L, out.az);
    lua::pushnumber(L, out.dot);
    return 4;
}
// MSL2 2a probe: Ultra.ProbePos(unit) -> x, y, z read by C++ through the GetPosition binding (lua_pcall), or nothing.
// In game: compare with GetPosition(unit) called from Lua (must be identical).
int __fastcall ProbePos(lua::State* L) {
    luac::Vec3 p{};
    if (lua::gettop(L) < 1 || !luac::GetPosition(L, 1, p)) return 0;
    lua::pushnumber(L, p.x);
    lua::pushnumber(L, p.y);
    lua::pushnumber(L, p.z);
    return 3;
}
}  // namespace

// MSL2 2b (msl_step.cpp): the C++ tick uses the same per-missile guidance state as Ultra.MslGuide
::msl::GuideState& GuideSlot(double key, double now) {
    Slot& s = Find(key, now);
    s.last = now;
    return s.st;
}
const ::msl::GuideState* PeekSlot(double key) {   // dry-run: read only (nullptr = no state yet)
    for (auto& s : g_slot) if (s.used && s.key == key) return &s.st;
    return nullptr;
}
void InstallStep();   // msl_step.cpp

void Install() {
    InstallStep();
    luab::Add("ProbePos", &ProbePos);
    luab::Add("MslGuide", &MslGuide);
    luab::OnNewState(&ResetAll);
    if (luab::Install()) Log("msl: Ultra.MslGuide available to Lua (smartweapons.lua SmartGuide.native)");
}
}  // namespace ultra::msl
