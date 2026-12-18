// MSL2 step 2b (07/12, session L): the per-tick logic of the smart anti-ship / cruise missiles in C++ (src\shared\msl_step.h)
// on the exe's Lua 5.1. The Lua-facing functions are src\shared\msl_stepglue.h (the same code runs in the Linux test).
// Lua side (staged smartweapons.lua, test\msl\make_lua_stage.ps1): SmartStep.native =
//   "shadow": Ultra.MslStepDry computes the tick's commands without running them; the Lua tick then runs as before with
//             recording wrappers (Ultra.MslRec); Ultra.MslStepCheck compares -> MSLSTEP lines in bsp_ultra.log
//   true:     Ultra.MslStep(unit, spec, full) runs the tick (returns ok)
//   false / no Ultra: Lua only.
// The same for 2c (SamStep), 2d (AamStep) and 2e (TorpStep / TorpStepDry: SmartTorpStep.native, luaTorpShip).
// Offline proof: test\msl\step (the real smartweapons.lua in Lua 5.2 vs this code). Needs SmartGuide.native ~= false.
#include "ultra.h"
#include "luabridge.h"
#include "lua51.h"
#include "msl_stepglue.h"

namespace weapons::missile { int luaMissilesInFlight(ultra::lua::State* L); int luaShotPosition(ultra::lua::State* L); int luaShotKill(ultra::lua::State* L); int luaSalvoRoom(ultra::lua::State* L); }   // own/weapons/missiles/missile_flight.cpp (M3)

namespace ultra::msl {
::msl::GuideState& GuideSlot(double key, double now);   // msl.cpp
const ::msl::GuideState* PeekSlot(double key);           // msl.cpp

namespace {
struct A51 {   // msl_luahost.h adapter over the exe's Lua 5.1 API (lua51.h)
    using S = lua::State;
    static int gettop(S* L) { return lua::gettop(L); }
    static void settop(S* L, int i) { lua::settop(L, i); }
    static int type(S* L, int i) { return lua::type(L, i); }
    static __forceinline double tonumber(S* L, int i) { const volatile double v = lua::tonumber(L, i); return v; }   // st(0) -> memory at once (game x87 runs PC24)
    static int toboolean(S* L, int i) { return lua::toboolean(L, i); }
    static const char* tostr(S* L, int i) { return lua::tolstring(L, i, nullptr); }
    static void pushnil(S* L) { lua::pushnil(L); }
    static void pushnumber(S* L, double v) { lua::pushnumber(L, v); }
    static void pushboolean(S* L, int b) { lua::pushboolean(L, b); }
    static void pushstring(S* L, const char* s) { lua::pushstring(L, s); }
    static void pushvalue(S* L, int i) { lua::pushvalue(L, i); }
    static void getfield(S* L, int i, const char* k) { lua::getfield(L, i, k); }
    static void setfield(S* L, int i, const char* k) { lua::setfield(L, i, k); }
    static void getglobal(S* L, const char* n) { lua::getfield(L, lua::kGlobalsIndex, n); }
    static void setglobal(S* L, const char* n) { lua::setfield(L, lua::kGlobalsIndex, n); }
    static int pcall(S* L, int n, int r) { return lua::pcall(L, n, r, 0); }
    static void rawgeti(S* L, int i, int n) { lua::rawgeti(L, i, n); }
    static int rawequal(S* L, int a, int b) { return lua::rawequal(L, a, b); }
    static void createtable(S* L, int a, int b) { lua::createtable(L, a, b); }
    static void insert(S* L, int i) { lua::insert(L, i); }
    static int checkstack(S* L, int n) { return lua::checkstack(L, n); }
};
using G = ::msl::StepGlue<A51>;
int __fastcall MslStep(lua::State* L) { return G::Step(L); }
int __fastcall MslStepDry(lua::State* L) { return G::Dry(L); }
int __fastcall MslRec(lua::State* L) { return G::Rec(L); }
int __fastcall MslStepCheck(lua::State* L) { return G::Check(L); }
int __fastcall SamStep(lua::State* L) { return G::SamStep(L); }      // 2c: Standard / 5V55R SAM tick after launch
int __fastcall SamStepDry(lua::State* L) { return G::SamDry(L); }
int __fastcall AamStep(lua::State* L) { return G::AamStep(L); }      // 2d: smart AAM tick after release
int __fastcall AamStepDry(lua::State* L) { return G::AamDry(L); }
int __fastcall TorpStep(lua::State* L) { return G::TorpStep(L); }    // 2e: smart torpedo tick with state
int __fastcall TorpStepDry(lua::State* L) { return G::TorpDry(L); }
int __fastcall VlsStart(lua::State* L) { return G::VlsStart(L); }
int __fastcall FcCan(lua::State* L) { return G::FcCan(L); }          // fire-control channels (msl_fc.h, table SmartFc)
int __fastcall FcLaunch(lua::State* L) { return G::FcLaunch(L); }
int __fastcall FcSeen(lua::State* L) { return G::FcSeen(L); }      // SAM out of the VLS cell ([msl] vls_launch=1)
}  // namespace

void InstallStep() {
    G::log = &Log;
    G::guide = &GuideSlot;
    G::peek = &PeekSlot;
    G::summaryEvery = 100;
    {   // [msl] aam_law = pursuit (default, the Lua) | lead | pn: the Codex control library plugs in at msl_aam.h AamAim
        char law[16] = "";
        IniString("msl", "aam_law", "pursuit", law, sizeof law);
        G::aamLaw = (strcmp(law, "lead") == 0) ? ::msl::kAamLead : (strcmp(law, "pn") == 0) ? ::msl::kAamPN : ::msl::kAamPursuit;
        if (G::aamLaw != ::msl::kAamPursuit) Log("msl: aam_law=%s requested; only pursuit exists until the control library is plugged in", law);
    }   // per-class coverage lines often enough for short shadow runs
    G::vls = IniInt("msl", "vls_launch", 0) != 0;   // 08/12: SAM from the VLS cell + vertical phase (SmartSamStep.native = true only)
    G::vlsClimbSpeed = IniFloat("msl", "vls_climb_speed", 0);   // 08/12: VLS climb speed (0 = the launch speed, as before)
    G::vlsClimbTime = IniFloat("msl", "vls_climb_time", 0);     // 08/12: VLS climb length (0 = SmartVls[class].up)
    if (G::vls && G::vlsClimbSpeed > 0) Log("msl: vls_climb_speed=%.1f vls_climb_time=%.2f", G::vlsClimbSpeed, G::vlsClimbTime);
    G::trace.on = IniInt("msl", "flight_trace", 0) != 0;   // 08/12: one CSV per missile, for the control analysis (msl_trace.h)
    if (G::trace.on) {
        char dir[260] = "";
        IniString("msl", "flight_trace_dir", "flight_trace", dir, sizeof dir);
        G::trace.dir = dir;
        Log("msl: flight_trace=1 -> %s\\<class>_<id>.csv", dir);
    }
    if (G::vls) Log("msl: vls_launch=1 (SAM: cell start + vertical phase in the native SAM step; the shadow compares without it)");
    luab::Add("MslStep", &MslStep);
    luab::Add("MslStepDry", &MslStepDry);
    luab::Add("MslRec", &MslRec);
    luab::Add("MslStepCheck", &MslStepCheck);
    luab::Add("SamStep", &SamStep);
    luab::Add("SamStepDry", &SamStepDry);
    luab::Add("AamStep", &AamStep);
    luab::Add("AamStepDry", &AamStepDry);
    luab::Add("TorpStep", &TorpStep);
    luab::Add("TorpStepDry", &TorpStepDry);
    luab::Add("VlsStart", &VlsStart);
    luab::Add("FcCan", &FcCan);
    luab::Add("FcLaunch", &FcLaunch);
    luab::Add("FcSeen", &FcSeen);
    luab::Add("ShotPosition", &::weapons::missile::luaShotPosition);   // M5: GetPosition / Kill on a shot entry
    luab::Add("ShotKill", &::weapons::missile::luaShotKill);
    luab::Add("GetMissilesInFlight", &::weapons::missile::luaMissilesInFlight);   // M3: Missile shots as a list like recon.kamikaze
    luab::Add("SalvoRoom", &::weapons::missile::luaSalvoRoom);   // salvo plan: how many the next salvo may launch (lua_sys_auto.h)
    luab::OnNewState(&G::Reset);
}
}  // namespace ultra::msl
