// flight_sim.cpp - offline flight of ship-launched Missile shots from their real launchers (owner 17/12 01:40: "simulate the flight path from the
// positions of the inclined and the VLS launchers before any Lenovo run"). Linux, the game's Lua 5.1.5 and smartweapons.lua, the fake engine of
// MOD\native\test\msl\step\step_world.lua (run by flight_sim.sh on big). Everything that flies is the game's own code, not a copy:
//   launch direction   own/weapons/missiles/launch_style.h  shipLaunchDirection (gun_fire.h fire)
//   cell / tube exit   launch_style.h inShipExit + cell_launch.h exitSpeed      (missile_flight.cpp stepOne)
//   guidance           own/weapons/missiles/missile_host.h stepShot -> src/shared/msl_step.h / msl_sam.h on smartweapons.lua
//   fire gate          own/weapons/missiles/missile_reach.h estimate          (gun.h crewAcceptsTarget)
// The body is a point whose nose and speed change at once (what the engine does with a shot, as in shot_test.cpp).
// Launchers: ship-local mounts (x starboard, y up, z bow) from the ship models / smartweapons.lua (Burke slot points #5/#6 of burke_ultra.mmod,
// SmartTubesBurkeMk141); the Kirov / Slava / OHP mounts and every superstructure box are rough (read off the models by eye, +-5 m).
// Each launcher shoots at targets on 4 bearings (ahead, starboard, astern, port). Asserts per case (PASS / FAIL lines, then a total):
//   exit >= 10 deg; the first 4 s stay out of the superstructure box and above the deck; no sea contact before the target area;
//   a target the estimate calls reachable is hit; a target beyond margin x range is refused by the estimate;
//   a SAM sent anyway at a receding plane reaches fuel cutoff only after its flightRange.
// Output: flight_sim.csv (case,t,x,y,z,tx,ty,tz) for tools/msl_groups/flight_sim_plot.py (top + side PNG per launcher).
//   flight_sim smartweapons.lua step_world.lua out.csv
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "msl_luahost.h"
#include "missile_host.h"
#include "launch_style.h"
#include "missile_reach.h"

extern "C" {
typedef struct lua_State lua_State;
lua_State* luaL_newstate(void);
void luaL_openlibs(lua_State*);
void lua_close(lua_State*);
int lua_gettop(lua_State*);
void lua_settop(lua_State*, int);
int lua_type(lua_State*, int);
int lua_toboolean(lua_State*, int);
const char* lua_tolstring(lua_State*, int, size_t*);
void lua_pushnil(lua_State*);
void lua_pushnumber(lua_State*, double);
void lua_pushboolean(lua_State*, int);
const char* lua_pushstring(lua_State*, const char*);
void lua_pushvalue(lua_State*, int);
void lua_getfield(lua_State*, int, const char*);
void lua_setfield(lua_State*, int, const char*);
void lua_gettable(lua_State*, int);
void lua_rawgeti(lua_State*, int, int);
int lua_rawequal(lua_State*, int, int);
void lua_createtable(lua_State*, int, int);
void lua_insert(lua_State*, int);
int lua_checkstack(lua_State*, int);
int luaL_loadbuffer(lua_State*, const char*, size_t, const char*);
double lua_tonumber(lua_State*, int);
int lua_pcall(lua_State*, int, int, int);
}
static const int kGlobals = -10002;
struct A51 {
    using S = lua_State;
    static int gettop(S* L) { return lua_gettop(L); }
    static void settop(S* L, int i) { lua_settop(L, i); }
    static int type(S* L, int i) { return lua_type(L, i); }
    static double tonumber(S* L, int i) { return lua_tonumber(L, i); }
    static int toboolean(S* L, int i) { return lua_toboolean(L, i); }
    static const char* tostr(S* L, int i) { return lua_tolstring(L, i, nullptr); }
    static void pushnil(S* L) { lua_pushnil(L); }
    static void pushnumber(S* L, double v) { lua_pushnumber(L, v); }
    static void pushboolean(S* L, int b) { lua_pushboolean(L, b); }
    static void pushstring(S* L, const char* s) { lua_pushstring(L, s); }
    static void pushvalue(S* L, int i) { lua_pushvalue(L, i); }
    static void getfield(S* L, int i, const char* k) { lua_getfield(L, i, k); }
    static void setfield(S* L, int i, const char* k) { lua_setfield(L, i, k); }
    static void gettable(S* L, int i) { lua_gettable(L, i); }
    static void getglobal(S* L, const char* n) { lua_getfield(L, kGlobals, n); }
    static void setglobal(S* L, const char* n) { lua_setfield(L, kGlobals, n); }
    static int pcall(S* L, int n, int r) { return lua_pcall(L, n, r, 0); }
    static void rawgeti(S* L, int i, int n) { lua_rawgeti(L, i, n); }
    static int rawequal(S* L, int a, int b) { return lua_rawequal(L, a, b); }
    static void createtable(S* L, int a, int b) { lua_createtable(L, a, b); }
    static void insert(S* L, int i) { lua_insert(L, i); }
    static int checkstack(S* L, int n) { return lua_checkstack(L, n); }
};

using msl::Vec3;
namespace ls = weapons::missile::launch;
namespace rc = weapons::missile::reach;
struct Point {
    Vec3 p{}, f{0, 0, 1};
    double v = 0;
    bool ended = false;
    Vec3 place() const { return p; }
    Vec3 forward() const { return f; }
    void steer(const Vec3& d) { f = d; }
    void setSpeed(double s) { v = s; }
    void end() { ended = true; }
    void fly(double dt) { if (!ended) { p.x += f.x * v * dt; p.y += f.y * v * dt; p.z += f.z * v * dt; } }
};
static std::map<double, msl::GuideState> g_guide;
static msl::GuideState& GuideFor(double key, double) { return g_guide[key]; }
static std::string ReadFile(const char* p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
static bool Run(lua_State* L, const std::string& src, const char* name) {
    if (luaL_loadbuffer(L, src.data(), src.size(), name) != 0 || lua_pcall(L, 0, 0, 0) != 0) {
        std::printf("%s: %s\n", name, lua_tolstring(L, -1, nullptr));
        lua_settop(L, -2);
        return false;
    }
    return true;
}

// one launcher on one ship; box = its superstructure (ship-local, metres), deck = the deck height the shot must stay above near the ship
struct Box { double x0, x1, y0, y1, z0, z1; };
struct Launcher { const char* name; const char* ship; int vehicle; Vec3 mount; Box superstructure; double deck, halfLength; };
static const Launcher kLaunchers[] = {
    {"burke_vls_fore_tomahawk", "Burke 969", 972, {0.0, 8.9, 39.0}, {-7, 7, 0, 22, -25, 28}, 7.0, 77},      // slot #6 (7.9 m) + kCellLift
    {"burke_vls_aft_standard", "Burke 969", 973, {0.0, 8.8, -42.3}, {-7, 7, 0, 22, -25, 28}, 7.0, 77},      // slot #5
    {"burke_mk141_harpoon", "Burke 969", 970, {0.819, 10.764, -34.672}, {-7, 7, 0, 22, -25, 28}, 7.0, 77},   // SmartTubesBurkeMk141[1]
    {"kirov_inclined_p700", "Kirov 976", 983, {0.0, 9.0, 55.0}, {-9, 9, 0, 32, -45, 35}, 8.0, 126},         // rough
    {"slava_canister_p1000", "Slava 977", 980, {7.0, 9.0, 22.0}, {-6, 6, 0, 28, -35, 15}, 8.0, 93},         // rough, starboard pair
    {"ohp_mk13_arm_standard", "OHP", 973, {0.0, 7.0, 40.0}, {-6, 6, 0, 20, -20, 30}, 6.0, 68},              // rough; Mk 13 arm fires 973 = vertical
};

static const char* kScenario = R"(
function Setup(vehicle, tx, ty, tz, heading, speed, air)
	World.ships, World.squads, World.planes, World.units, World.missiles = {}, {}, {}, {}, {}
	thisTable = {}
	O = { ["ID"] = 7001, ["Name"] = "launcher", ["Party"] = PARTY_ALLIED, ["Type"] = "SHIP", ["_kind"] = "ship", ["_cat"] = "destroyer",
		["Class"] = { ["ID"] = 969, ["Length"] = 154 }, ["_p"] = { ["x"] = 0, ["y"] = 0, ["z"] = 0 }, ["_h"] = 0, ["_v"] = 0 }
	thisTable[7001] = O
	local p = { ["x"] = tx, ["y"] = ty, ["z"] = tz }
	if air then
		T = { ["ID"] = 7002, ["Name"] = "2xB6N", ["Party"] = PARTY_JAPANESE, ["Type"] = "PLANESQUADRON", ["_cat"] = "torpedobomber",
			["Class"] = { ["ID"] = 103, ["NumEngines"] = 1 }, ["_p"] = p, ["_h"] = heading, ["_v"] = speed, ["_planes"] = { 7003 } }
		local pl = { ["ID"] = 7003, ["Name"] = "B6N_1", ["Party"] = PARTY_JAPANESE, ["Type"] = "Fighter", ["Class"] = T.Class,
			["_p"] = { ["x"] = tx, ["y"] = ty, ["z"] = tz }, ["_h"] = heading, ["_off"] = { ["x"] = 0, ["y"] = 0, ["z"] = 0 } }
		thisTable[7003] = pl
		World.squads[1] = T; World.planes[1] = pl
	else
		T = { ["ID"] = 7002, ["Name"] = "Kongo", ["Party"] = PARTY_JAPANESE, ["Type"] = "SHIP", ["_kind"] = "ship", ["_cat"] = "destroyer",
			["Class"] = { ["ID"] = 520, ["Length"] = 120 }, ["_p"] = p, ["_h"] = heading, ["_v"] = speed }
		World.ships[1] = T
	end
	thisTable[7002] = T
	World.ships[#World.ships + 1] = O
	recon = { [PARTY_ALLIED] = { ["own"] = { ["destroyer"] = { O } }, ["enemy"] = {} }, [PARTY_JAPANESE] = { ["own"] = {}, ["enemy"] = { ["destroyer"] = { O } } } }
	recon[PARTY_ALLIED].enemy[T._cat] = { T }
	recon[PARTY_ALLIED].own.kamikaze = {}
	luaSmartLauncherAt = function(q) return O end
	World.now = 0
	World.selected = nil
	REC = {}
end
function MoveTarget(dt)
	World.now = World.now + dt
	local h = math.rad(T._h)
	T._p.x = T._p.x + math.sin(h) * T._v * dt
	T._p.z = T._p.z + math.cos(h) * T._v * dt
	if T._planes then for _, id in ipairs(T._planes) do local pl = thisTable[id]; pl._p.x, pl._p.y, pl._p.z = T._p.x, T._p.y, T._p.z end end
	T.Dead = nil
end
-- what the C++ tick did: 1 = an aircraft impact / big plane burst / damage on the target, effect names, fuel cutoff seen
function TakeRec()
	local hit, names, cutoff = 0, "", 0
	for _, c in ipairs(REC) do
		if c.k == "impact" or (c.k == "effect" and c.s == "ExplosionBigPlane") or c.k == "damage" then hit = 1 end
		if c.k == "effect" and c.s then names = names .. c.s .. ";" end
		if c.k == "log" and c.s and string.find(c.s, "fuel cutoff", 1, true) then cutoff = 1 end
	end
	REC = {}
	return hit, names, cutoff
end
)";

struct Outcome { bool exitOk = true, clear = true, deckOk = true, seaEarly = false, hit = false, ended = false, cutoff = false; double cutoffFlown = -1, minExitPitch = 90, endDist = 0; std::string fx; };

static bool Fly(const std::string& sw, const std::string& world, const Launcher& ln, double bearingDeg, double dist, double ty, double heading, double speed,
                bool air, const char* label, std::FILE* csv, Outcome& out, bool gate, bool& gateSays) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    if (!Run(L, sw, "smartweapons.lua") || !Run(L, world, "step_world.lua") || !Run(L, kScenario, "scenario")) { lua_close(L); return false; }
    lua_getfield(L, kGlobals, "World"); lua_getfield(L, -1, "init"); lua_pushnumber(L, 1); lua_pcall(L, 1, 0, 0); lua_settop(L, 0);
    const double b = bearingDeg * msl::kRadPerDeg;
    const Vec3 t0{std::sin(b) * dist, ty, std::cos(b) * dist};
    lua_getfield(L, kGlobals, "Setup"); lua_pushnumber(L, ln.vehicle); lua_pushnumber(L, t0.x); lua_pushnumber(L, t0.y); lua_pushnumber(L, t0.z);
    lua_pushnumber(L, heading); lua_pushnumber(L, speed); lua_pushboolean(L, air);
    if (lua_pcall(L, 7, 0, 0)) { std::printf("Setup: %s\n", lua_tolstring(L, -1, nullptr)); lua_close(L); return false; }
    // the fire gate as gun.h asks it
    const double hd = heading * msl::kRadPerDeg;
    const rc::Row* row = rc::rowOf(ln.vehicle);
    gateSays = row && rc::estimate(*row, rc::V{float(ln.mount.x), float(ln.mount.y), float(ln.mount.z)}, rc::V{float(t0.x), float(t0.y), float(t0.z)},
                                   rc::V{float(std::sin(hd) * speed), 0.0f, float(std::cos(hd) * speed)}).hits;
    if (gate && !gateSays) { lua_close(L); return true; }
    Point shot;
    shot.p = ln.mount;
    const Vec3 to{t0.x - ln.mount.x, t0.y - ln.mount.y, t0.z - ln.mount.z};
    const double tl = std::sqrt(to.x * to.x + to.z * to.z);
    const ls::Dir aim{float(to.x / tl), 0.02f, float(to.z / tl)};                // the launcher aims nearly flat at a far target (B10.42)
    const ls::Dir d = ls::shipLaunchDirection(ln.vehicle, aim, ls::Dir{0.0f, 0.0f, 1.0f});   // the ship lies bow +z
    shot.f = Vec3{d.x, d.y, d.z};
    out.minExitPitch = ls::pitchDegOf(d);
    out.exitOk = out.minExitPitch >= ls::kLowestLaunchDeg - 0.01;
    g_guide.clear();
    const double dt = 0.05;                                                      // the fixed step
    bool born = false;
    double flown = 0;
    Vec3 tp = t0;
    for (int k = 0; k < 6000 && !shot.ended; ++k) {
        const double age = k * dt;
        lua_getfield(L, kGlobals, "MoveTarget"); lua_pushnumber(L, dt); lua_pcall(L, 1, 0, 0);
        lua_getfield(L, kGlobals, "T"); lua_getfield(L, -1, "_p");
        lua_getfield(L, -1, "x"); tp.x = lua_tonumber(L, -1); lua_getfield(L, -2, "y"); tp.y = lua_tonumber(L, -1); lua_getfield(L, -3, "z"); tp.z = lua_tonumber(L, -1);
        lua_settop(L, 0);
        if (ls::inShipExit(born, false, float(shot.f.y), float(age))) {
            shot.setSpeed(weapons::missile::cell::exitSpeed(float(age)));
        } else {
            weapons::missile::Launch launch;
            launch.vehicle = ln.vehicle; launch.id = 900002;
            lua_getfield(L, kGlobals, "O"); launch.owner = lua_gettop(L);
            lua_getfield(L, kGlobals, "T"); launch.target = lua_gettop(L);
            if (!weapons::missile::stepShot<A51>(L, &GuideFor, shot, "s1", born ? nullptr : &launch)) { std::printf("%s: stepShot stopped\n", label); lua_close(L); return false; }
            born = true;
            lua_settop(L, 0);
            lua_getfield(L, kGlobals, "TakeRec");
            lua_pcall(L, 0, 3, 0);
            if (lua_tonumber(L, -3) > 0) out.hit = true;
            if (const char* fx = lua_tolstring(L, -2, nullptr)) out.fx += fx;
            if (lua_tonumber(L, -1) > 0 && !out.cutoff) { out.cutoff = true; out.cutoffFlown = flown; }
            lua_settop(L, 0);
        }
        const Vec3 before = shot.p;
        shot.fly(dt);
        flown += std::sqrt((shot.p.x - before.x) * (shot.p.x - before.x) + (shot.p.y - before.y) * (shot.p.y - before.y) + (shot.p.z - before.z) * (shot.p.z - before.z));
        const Vec3 p = shot.p;
        const Box& s = ln.superstructure;
        if (age < 4.0 && p.x > s.x0 && p.x < s.x1 && p.y > s.y0 && p.y < s.y1 && p.z > s.z0 && p.z < s.z1) out.clear = false;
        if (age < 4.0 && std::fabs(p.z) < ln.halfLength && std::fabs(p.x) < 10 && p.y < ln.deck) out.deckOk = false;
        const double ex = tp.x - p.x, ez = tp.z - p.z, toTarget = std::sqrt(ex * ex + ez * ez);
        if (p.y <= 0.5 && toTarget > 300 && !out.cutoff) out.seaEarly = true;
        if (csv && k % 4 == 0) std::fprintf(csv, "%s,%.2f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f\n", label, age, p.x, p.y, p.z, tp.x, tp.y, tp.z);
        out.endDist = std::sqrt(ex * ex + (tp.y - p.y) * (tp.y - p.y) + ez * ez);
        if (p.y < -5) break;
    }
    if (!air && shot.ended && out.endDist < 120) out.hit = true;            // ship targets: SmartFuze ends it at the hull (AddDamage in the fake world)
    out.ended = shot.ended;
    lua_close(L);
    return true;
}

int main(int argc, char** argv) {
    if (argc < 4) { std::printf("usage: flight_sim smartweapons.lua step_world.lua out.csv\n"); return 2; }
    weapons::missile::claimLuaThread();
    const std::string sw = ReadFile(argv[1]), world = ReadFile(argv[2]);
    std::FILE* csv = std::fopen(argv[3], "w");
    std::fprintf(csv, "case,t,x,y,z,tx,ty,tz\n");
    int cases = 0, fails = 0;
    auto verdict = [&](bool ok, const std::string& what) { ++cases; if (!ok) ++fails; std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str()); };
    const double bearings[] = {0, 90, 180, 270};
    for (const Launcher& ln : kLaunchers) {
        const rc::Row* row = rc::rowOf(ln.vehicle);
        const bool sam = ln.vehicle == 973 || ln.vehicle == 997 || ln.vehicle == 998;
        for (double br : bearings) {
            char label[96];
            std::snprintf(label, sizeof label, "%s_b%03d", ln.name, int(br));
            Outcome o;
            bool gate = false;
            // inside: 70 % of margin x range; SAM: a crossing B6N formation at 600 m, 110 m/s; ships: a destroyer at 8 m/s
            const double dist = 0.7 * row->margin * row->range;
            if (!Fly(sw, world, ln, br, dist, sam ? 600 : 0, br + 90, sam ? 110 : 8, sam, label, csv, o, false, gate)) return 2;
            char what[400];
            std::snprintf(what, sizeof what, "%s (%s, %d) bearing %03.0f, %.0f m: exit %.1f deg, clear %d, deck %d, sea-early %d, gate %d, hit %d (end %.0f m) %s",
                          ln.name, ln.ship, ln.vehicle, br, dist, o.minExitPitch, o.clear, o.deckOk, o.seaEarly, gate, o.hit, o.endDist, o.fx.c_str());
            verdict(o.exitOk && o.clear && o.deckOk && !o.seaEarly && gate && o.hit, what);
        }
        // beyond the gate: 1.2 x range, a fire must be refused
        {
            Outcome o;
            bool gate = true;
            char label[96];
            std::snprintf(label, sizeof label, "%s_far", ln.name);
            if (!Fly(sw, world, ln, 45, 1.2 * row->range, sam ? 600 : 0, 135, sam ? 110 : 8, sam, label, nullptr, o, true, gate)) return 2;
            char what[200];
            std::snprintf(what, sizeof what, "%s at 1.2 x range (%.0f m): fire gate refuses (%d)", ln.name, 1.2 * row->range, gate ? 0 : 1);
            verdict(!gate, what);
        }
    }
    // fuel-out only beyond range: a Standard sent anyway (gate off) at a B6N flying straight away at 200 m/s from 6 km
    {
        Outcome o;
        bool gate = false;
        if (!Fly(sw, world, kLaunchers[1], 0, 6000, 600, 0, 200, true, "burke_vls_aft_standard_receding", csv, o, false, gate)) return 2;
        char what[300];
        std::snprintf(what, sizeof what, "SAM 973 at a receding plane (6 km, 200 m/s away): gate %d (must refuse), fuel cutoff %d after %.0f m (>= 7200 * 0.98)",
                      gate, o.cutoff, o.cutoffFlown);
        verdict(!gate && o.cutoff && o.cutoffFlown >= 7200 * 0.98, what);
    }
    std::fclose(csv);
    std::printf("flight_sim: %d cases, %d failed\n%s\n", cases, fails, fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}
