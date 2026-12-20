// shot_test.cpp - M2 offline: a Missile shot guided by own/weapons/missiles/missile_host.h flies like the Lua missile of today.
// Linux, the game's Lua 5.1.5, the game's smartweapons.lua and the fake engine of MOD\native\test\msl\step\step_world.lua (run by msl_step_gate.sh).
// Each case: one enemy ship of the step world (moving at 4..14 m/s) is the target, a missile of one class starts 6..16 km away at sea level
// pointing at it. Twice on the same world:
//   Lua  = luaMissileStep + luaMissileBoost on a missile table; its commands (EntityTurnToPosition, SquadronSetSpeed, Kill) move a point,
//   C++  = weapons::missile::stepShot on a Body that is the same point (nose at once, speed at once: what the engine does with both, BURKE_MSL).
// PASS: every case ends the same way (fuze / kill / still flying at 300 s) within 0.3 s, and the two paths stay within 1 m of each other.
// Then the lost-target policy (owner 18/12, src/shared/msl_policy.h): the target dies in flight, both paths must do what the table says:
//   Tomahawk (datalink): retargets the ship ahead and fuzes it;  Harpoon (none): climbs and bursts, no new target;
//   Standard SAM: its target dies, it bursts high ("lost"), no new target (C++ only);  a salvo of unplanned ship missiles is spread over 3 ships.
//   shot_test smartweapons.lua step_world.lua [cases]
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <algorithm>
#include <string>
#include <tuple>
#include <vector>
#include "msl_luahost.h"
#include "missile_host.h"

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
struct Point {   // the Body of missile_host.h: a point whose nose and speed change at once
    Vec3 p{}, f{0, 0, 1};
    double v = 0;
    bool ended = false;
    const char* why = nullptr;                                              // why it ended (missile_host.h ShotHost)
    bool hasEffect(int) const { return false; }                             // no class effects in the test: the host falls back to the stock burst / blast
    void endWith(int, const Vec3&) {}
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
static bool Run(lua_State* L, const std::string& src, const char* name, int nres = 0) {
    if (luaL_loadbuffer(L, src.data(), src.size(), name) != 0 || lua_pcall(L, 0, nres, 0) != 0) {
        std::printf("%s: %s\n", name, lua_tolstring(L, -1, nullptr));
        lua_settop(L, -2);
        return false;
    }
    return true;
}

// the scenario and the Lua side of one tick (globals set by Setup: T = target, M = the Lua missile, O = an allied ship)
static const char* kScenario = R"(
function Setup(seed, cid, dist, killAt)
	local W = World
	T, O, T2, KILLT = nil, nil, nil, nil
	for _, s in ipairs(W.ships) do
		if s.Party == PARTY_JAPANESE and s.Class and not T then T = s end
		if s.Party == PARTY_ALLIED and not O then O = s end
	end
	T.Dead = nil
	T._v = 4 + (seed % 6) * 2
	local a = math.rad((seed * 37) % 360)
	local sx, sz = T._p.x + math.sin(a) * dist, T._p.z + math.cos(a) * dist
	O._p = { ["x"] = sx, ["y"] = 0, ["z"] = sz }
	-- the launcher: a shot knows who fired it; the Lua guesses it from the place (nearest ship of luaSmartShipList, else the player's
	-- launcher). The case gives the Lua the same answer, so both read SmartSub[launcher].cruise of the same ship.
	luaSmartLauncherAt = function(p) return O end
	M = { ["ID"] = 900001, ["Name"] = "ref", ["Party"] = O.Party, ["Class"] = { ["ID"] = cid, ["Length"] = 6 }, ["Type"] = "PLANESQUADRON",
		["_p"] = { ["x"] = sx, ["y"] = 10, ["z"] = sz }, ["_h"] = 0, ["_pitch"] = 0, ["_speed"] = 0, ["_attack"] = T, ["MslAirTarget"] = T }
	thisTable[900001] = M; thisTable["900001"] = M
	W.selected = nil
	if killAt then   -- the target dies killAt s after the start; a second ship lies ahead of the missile, 300 m off its line (the retarget cone)
		KILLT = W.now + killAt
		for _, s in ipairs(W.ships) do if not T2 and s ~= T and s.Party == PARTY_JAPANESE and s.Class then T2 = s end end
		local fx, fz = T._p.x - sx, T._p.z - sz
		local fl = math.sqrt(fx * fx + fz * fz)
		T._kind, T2._kind, T2.Dead, T2._v = "ship", "ship", nil, 0
		T2._p = { ["x"] = sx + fx * 0.4 - fz / fl * 300, ["y"] = 0, ["z"] = sz + fz * 0.4 + fx / fl * 300 }
		recon[PARTY_ALLIED].enemy = { ["destroyer"] = { T, T2 } }
	end
	return sx, sz
end
function Doomed() return (KILLT and World.now >= KILLT) or nil end
-- how many log lines of one side (cpp = true: the C++ path) contain pat
function CountLogs(cpp, pat)
	local n = 0
	for _, l in ipairs(LOGS) do
		local c = l:find(" c++ ", 1, true) ~= nil
		if c == cpp and l:find(pat, 1, true) then n = n + 1 end
	end
	return n
end
LOGS = {}
function CollectLogs()
	for _, c in ipairs(REC) do if c.k == "log" then LOGS[#LOGS + 1] = string.format("%.1f c++ %s", World.now, tostring(c.s)) end end
	REC = {}
end
function MoveTarget(dt)
	World.now = World.now + dt
	local h = math.rad(T._h)
	T._p.x = T._p.x + math.sin(h) * T._v * dt
	T._p.z = T._p.z + math.cos(h) * T._v * dt
	T.Dead = Doomed()
end
-- the Lua missile's tick; returns its last turn point (or nil), its last speed (or nil), killed
function LuaTick(x, y, z, heading)
	M._p.x, M._p.y, M._p.z, M._h = x, y, z, heading   -- GetRotation(M).y: the nose, as the engine would give it
	REC = {}
	local ok, err = pcall(luaMissileStep, M)
	if ok and M.MslBorn then ok, err = pcall(luaMissileBoost, M, SmartMissile[M.Class.ID]) end
	if not ok then error(err) end
	local tx, ty, tz, sp, killed
	for _, c in ipairs(REC) do
		if c.k == "turn" and c.id == M.ID then tx, ty, tz = c.a, c.b, c.c end
		if (c.k == "speed") and c.u == M.ID then sp = c.a end
		if c.k == "kill" and c.id == M.ID then killed = true end
		if c.k == "log" then LOGS[#LOGS + 1] = string.format("%.1f %s", World.now, tostring(c.s)) end
	end
	REC = {}
	T.Dead = Doomed()   -- the fake AddDamage may sink it: both missiles must see the same target
	return tx, ty, tz, sp, killed
end
)";

struct Result { double end = -1; bool fuzed = false; };
struct Expect { const char* pat; bool want; };                              // a log line text that both paths must (not) have written
static int CountLogs(lua_State* L, bool cpp, const char* pat) {
    lua_getfield(L, kGlobals, "CountLogs"); lua_pushboolean(L, cpp); lua_pushstring(L, pat);
    if (lua_pcall(L, 2, 1, 0)) { std::printf("CountLogs: %s\n", lua_tolstring(L, -1, nullptr)); lua_settop(L, 0); return -1; }
    const int n = static_cast<int>(lua_tonumber(L, -1));
    lua_settop(L, 0);
    return n;
}
static std::vector<std::string> g_planLog;                                       // what the shot host writes to guest64.log (planEnv().log)
static void PlanLog(const char* line) { g_planLog.emplace_back(line); }
static int Case(const std::string& sw, const std::string& world, int seed, double cid, double dist, double& maxGap, Result& rl, Result& rc,
                double killAt = -1, const Expect* expect = nullptr, int expects = 0, int* expectBad = nullptr) {
    g_planLog.clear();
    weapons::missile::planEnv().log = &PlanLog;
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    if (!Run(L, sw, "smartweapons.lua") || !Run(L, world, "step_world.lua") || !Run(L, kScenario, "scenario")) { lua_close(L); return 2; }
    lua_getfield(L, kGlobals, "World"); lua_getfield(L, -1, "init"); lua_pushnumber(L, seed); if (lua_pcall(L, 1, 0, 0)) { std::printf("init: %s\n", lua_tolstring(L, -1, nullptr)); return 2; }
    lua_settop(L, 0);
    lua_getfield(L, kGlobals, "Setup"); lua_pushnumber(L, seed); lua_pushnumber(L, cid); lua_pushnumber(L, dist);
    if (killAt >= 0) lua_pushnumber(L, killAt); else lua_pushnil(L);
    if (lua_pcall(L, 4, 2, 0)) { std::printf("Setup: %s\n", lua_tolstring(L, -1, nullptr)); return 2; }
    const double sx = lua_tonumber(L, -2), sz = lua_tonumber(L, -1);
    lua_settop(L, 0);
    Point ref, shot;
    ref.p = shot.p = Vec3{sx, 10, sz};
    lua_getfield(L, kGlobals, "T"); lua_getfield(L, -1, "_p");
    { lua_getfield(L, -1, "x"); const double tx = lua_tonumber(L, -1); lua_getfield(L, -2, "z"); const double tz = lua_tonumber(L, -1);
      const double l = std::hypot(tx - sx, tz - sz); ref.f = shot.f = Vec3{(tx - sx) / l, 0, (tz - sz) / l}; }
    lua_settop(L, 0);
    g_guide.clear();
    const double dt = 0.1;
    for (int k = 0; k < 3000 && (rl.end < 0 || rc.end < 0); ++k) {
        lua_getfield(L, kGlobals, "MoveTarget"); lua_pushnumber(L, dt); lua_pcall(L, 1, 0, 0);
        if (rl.end < 0) {   // Lua
            lua_getfield(L, kGlobals, "LuaTick"); lua_pushnumber(L, ref.p.x); lua_pushnumber(L, ref.p.y); lua_pushnumber(L, ref.p.z); lua_pushnumber(L, std::atan2(ref.f.x, ref.f.z) / msl::kRadPerDeg);
            if (lua_pcall(L, 4, 5, 0)) { std::printf("LuaTick: %s\n", lua_tolstring(L, -1, nullptr)); lua_close(L); return 2; }
            if (lua_type(L, -5) == 3) {
                const double x = lua_tonumber(L, -5) - ref.p.x, y = lua_tonumber(L, -4) - ref.p.y, z = lua_tonumber(L, -3) - ref.p.z, l = std::sqrt(x * x + y * y + z * z);
                if (l > 1e-6) ref.f = Vec3{x / l, y / l, z / l};
            }
            if (lua_type(L, -2) == 3) ref.v = lua_tonumber(L, -2);
            if (lua_toboolean(L, -1)) { ref.end(); rl.end = k * dt; }
            lua_settop(L, 0);
        }
        if (rc.end < 0) {   // C++
            weapons::missile::Launch launch;
            launch.vehicle = cid; launch.id = 900002;
            launch.ordered = true;   // the Lua missile keeps its launcher's lock (T); with ordered the shot keeps T too. Unordered, a ship's missile takes the salvo plan (B10.50), which the Lua missile has not: a different target, not a different law
            lua_getfield(L, kGlobals, "O"); launch.owner = lua_gettop(L);
            lua_getfield(L, kGlobals, "T"); launch.target = lua_gettop(L);
            if (!weapons::missile::stepShot<A51>(L, &GuideFor, shot, "s1", k == 0 ? &launch : nullptr)) { std::printf("stepShot stopped (case %d class %g)\n", seed, cid); lua_close(L); return 1; }
            lua_settop(L, 0);
            lua_getfield(L, kGlobals, "CollectLogs"); lua_pcall(L, 0, 0, 0);
            if (shot.ended) rc.end = k * dt;
        }
        ref.fly(dt); shot.fly(dt);
        if (rl.end < 0 && rc.end < 0) maxGap = std::fmax(maxGap, std::sqrt((ref.p.x - shot.p.x) * (ref.p.x - shot.p.x) + (ref.p.y - shot.p.y) * (ref.p.y - shot.p.y) + (ref.p.z - shot.p.z) * (ref.p.z - shot.p.z)));
    }
    for (int i = 0; i < expects; ++i)
        for (const bool cpp : {false, true}) {
            const int n = CountLogs(L, cpp, expect[i].pat);
            if (n < 0 || (n > 0) != expect[i].want) {
                if (expectBad) ++*expectBad;
                std::printf("  %s path: log \"%s\" %s (%d lines)\n", cpp ? "C++" : "Lua", expect[i].pat, expect[i].want ? "missing" : "present", n);
            }
        }
    if (killAt >= 0) {   // the RETARGET line of guest64.log (tools/checks/grade_retarget.py reads it): a datalink class writes one with a new target, the others none
        int found = 0, other = 0;
        for (const std::string& l : g_planLog) {
            if (l.rfind("RETARGET ", 0) != 0) continue;
            if (l.find(" -> id ") != std::string::npos) { ++found; if (found == 1) std::printf("  guest64.log line: %s\n", l.c_str()); } else ++other;
        }
        const bool want = msl::policy::retargets(static_cast<int>(cid));
        if ((found > 0) != want) { if (expectBad) ++*expectBad; std::printf("  C++ path: %d RETARGET line(s) with a target, class %g %s\n", found, cid, want ? "should write one" : "must write none"); }
    }
    weapons::missile::planEnv().log = nullptr;
    if (std::getenv("SHOT_DEBUG") && std::atoi(std::getenv("SHOT_DEBUG")) == seed) {
        Run(L, "for i = math.max(1, #LOGS - 50), #LOGS do print(LOGS[i]) end", "logs");
    }
    lua_close(L);
    return 0;
}

// ---- the lost-target policy cases (msl_policy.h). The first needs the Lua side of both paths: Case() with killAt.
// SAM: only the C++ shot (the Lua SAM is covered by msl_step_gate.sh): a Standard fired at one plane, the plane dies 2 s later.
static const char* kSamScenario = R"(
function SetupSam()
	local W = World
	O = nil
	for _, s in ipairs(W.ships) do if s.Party == PARTY_ALLIED and not O then O = s end end
	SAMP = { ["ID"] = 900050, ["Name"] = "bandit", ["Party"] = PARTY_JAPANESE, ["Type"] = "Fighter", ["Class"] = { ["ID"] = 101 },
		["_p"] = { ["x"] = O._p.x + 2500, ["y"] = 900, ["z"] = O._p.z + 2500 }, ["_h"] = 0, ["_v"] = 0 }
	thisTable[900050] = SAMP; thisTable["900050"] = SAMP
	SAMKILL = W.now + 2
	return O._p.x, O._p.z
end
function SamTick(dt)
	World.now = World.now + dt
	if World.now >= SAMKILL then SAMP.Dead = true end
end
-- three enemy ships of one kind lie ahead of the launcher O; the salvo plan shares the missiles out
function SetupSalvo(kind)
	local W = World
	O = nil
	for _, s in ipairs(W.ships) do if s.Party == PARTY_ALLIED and not O then O = s end end
	local n = 0
	local list = {}
	for _, s in ipairs(W.ships) do
		if n < 3 and s.Party == PARTY_JAPANESE and s.Class then
			n = n + 1
			s.Dead, s._kind = nil, "ship"
			s._p = { ["x"] = O._p.x + 3000 + n * 400, ["y"] = 0, ["z"] = O._p.z + n * 700 }
			list[n] = s
		end
	end
	recon[PARTY_ALLIED].enemy = { [kind] = list }
	return list[1].ID, list[2].ID, list[3].ID
end
)";
static std::map<int, int> g_committed;                                         // missiles flying at each ship (the side's shot list in the game)
static int Committed(int32_t target, int32_t) { return g_committed[target]; }

static int SamCase(const std::string& sw, const std::string& world, bool& ok) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    if (!Run(L, sw, "smartweapons.lua") || !Run(L, world, "step_world.lua") || !Run(L, kScenario, "scenario") || !Run(L, kSamScenario, "samscenario")) { lua_close(L); return 2; }
    lua_getfield(L, kGlobals, "World"); lua_getfield(L, -1, "init"); lua_pushnumber(L, 7); if (lua_pcall(L, 1, 0, 0)) { lua_close(L); return 2; }
    lua_settop(L, 0);
    lua_getfield(L, kGlobals, "SetupSam");
    if (lua_pcall(L, 0, 2, 0)) { std::printf("SetupSam: %s\n", lua_tolstring(L, -1, nullptr)); lua_close(L); return 2; }
    Point shot;
    shot.p = Vec3{lua_tonumber(L, -2), 10, lua_tonumber(L, -1)};
    shot.f = Vec3{0.6, 0.5, 0.6};
    lua_settop(L, 0);
    g_guide.clear();
    double ended = -1;
    for (int k = 0; k < 600 && ended < 0; ++k) {
        lua_getfield(L, kGlobals, "SamTick"); lua_pushnumber(L, 0.1); lua_pcall(L, 1, 0, 0);
        weapons::missile::Launch launch;
        launch.vehicle = 973; launch.id = 900003;
        lua_getfield(L, kGlobals, "O"); launch.owner = lua_gettop(L);
        lua_getfield(L, kGlobals, "SAMP"); launch.target = lua_gettop(L);
        if (!weapons::missile::stepShot<A51>(L, &GuideFor, shot, "sam1", k == 0 ? &launch : nullptr)) { std::printf("sam: stepShot stopped\n"); lua_close(L); return 1; }
        lua_settop(L, 0);
        lua_getfield(L, kGlobals, "CollectLogs"); lua_pcall(L, 0, 0, 0);
        if (shot.ended) ended = k * 0.1;
        shot.fly(0.1);
    }
    const int retargets = CountLogs(L, true, "retarget"), burst = CountLogs(L, true, "burst at");
    ok = ended >= 1.8 && ended <= 2.0 + 6.0 + 1.0 &&   // not before its target died, and the burst comes at once (it is already above kBurstHeight)
          retargets == 0 && burst >= 1 && shot.why && std::strcmp(shot.why, "lost") == 0;
    std::printf("  SAM: target dies at 2 s, the missile ended at %.1f s (%s), %d burst line, %d retarget line\n", ended, shot.why ? shot.why : "-", burst, retargets);
    if (!ok) Run(L, "for i = 1, #LOGS do print(LOGS[i]) end", "logs");
    lua_close(L);
    return 0;
}

// n unplanned Harpoon shots of one ship at 3 ships of `kind`: how many ships got a missile, the most one ship got
static int SalvoCase(const std::string& sw, const std::string& world, const char* kind, int n, int& distinct, int& most) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    if (!Run(L, sw, "smartweapons.lua") || !Run(L, world, "step_world.lua") || !Run(L, kScenario, "scenario") || !Run(L, kSamScenario, "samscenario")) { lua_close(L); return 2; }
    lua_getfield(L, kGlobals, "World"); lua_getfield(L, -1, "init"); lua_pushnumber(L, 7); if (lua_pcall(L, 1, 0, 0)) { lua_close(L); return 2; }
    lua_settop(L, 0);
    lua_getfield(L, kGlobals, "SetupSalvo"); lua_pushstring(L, kind);
    if (lua_pcall(L, 1, 3, 0)) { std::printf("SetupSalvo: %s\n", lua_tolstring(L, -1, nullptr)); lua_close(L); return 2; }
    lua_settop(L, 0);
    g_committed.clear();
    weapons::missile::planEnv().committedOn = &Committed;
    g_guide.clear();
    for (int i = 0; i < n; ++i) {
        Point shot;
        shot.p = Vec3{0, 10, 0};
        shot.f = Vec3{0, 0, 1};
        char key[16];
        std::snprintf(key, sizeof key, "salvo%d", i);
        weapons::missile::Launch launch;
        launch.vehicle = 970; launch.id = 900100 + i;                          // unordered: the plan picks (ordered would keep the launcher's lock)
        lua_getfield(L, kGlobals, "O"); launch.owner = lua_gettop(L);
        if (!weapons::missile::stepShot<A51>(L, &GuideFor, shot, key, &launch)) { std::printf("salvo: stepShot stopped\n"); lua_close(L); return 1; }
        lua_settop(L, 0);
        ++g_committed[static_cast<int>(launch.targetId)];
    }
    distinct = static_cast<int>(g_committed.size());
    most = 0;
    for (const auto& kv : g_committed) most = std::max(most, kv.second);
    weapons::missile::planEnv().committedOn = nullptr;
    lua_close(L);
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 3) { std::printf("usage: shot_test smartweapons.lua step_world.lua [cases]\n"); return 2; }
    weapons::missile::claimLuaThread();                                  // this thread owns the Lua state, as the fixed step's thread in the game
    const std::string sw = ReadFile(argv[1]), world = ReadFile(argv[2]);
    const int cases = argc > 3 ? std::atoi(argv[3]) : 24;
    const double classes[] = {970, 972, 980, 983, 981};
    int same = 0, ended = 0, bad = 0;
    double worstGap = 0, worstEnd = 0;
    for (int c = 1; c <= cases; ++c) {
        const double cid = classes[c % 5], dist = 6000 + (c * 1237) % 10000;
        double gap = 0;
        Result rl, rc;
        if (const int r = Case(sw, world, c, cid, dist, gap, rl, rc)) return r;
        const double dEnd = (rl.end < 0) != (rc.end < 0) ? 1e9 : std::fabs(rl.end - rc.end);
        const bool ok = dEnd <= 0.3 && gap <= 1.0;
        same += ok; ended += rc.end >= 0; worstGap = std::fmax(worstGap, gap); worstEnd = std::fmax(worstEnd, dEnd);
        if (!ok && ++bad <= 8) std::printf("case %d class %g %.0f m: Lua end %.1f s, C++ end %.1f s, gap %.2f m\n", c, cid, dist, rl.end, rc.end, gap);
    }
    std::printf("shot_test: %d cases, %d alike, %d ended (fuze / kill) within 300 s, worst end difference %.2f s, worst gap %.3f m\n", cases, same, ended, worstEnd, worstGap);
    bool pass = same == cases && ended > 0;
    // lost target (msl_policy.h): the datalink class retargets and fuzes the ship ahead, the fire-and-forget class climbs and bursts
    std::printf("lost-target policy:\n");
    const Expect retarget[] = {{" retarget -> ", true}, {"climbing to burst", false}, {"FUZE", true}};
    const Expect forgets[] = {{" retarget -> ", false}, {"climbing to burst", true}, {"burst at", true}, {"FUZE", false}};
    int policyBad = 0;
    for (const double cid : {972.0, 970.0, 980.0, 981.0, 994.0}) {   // ship-launched classes (the air-launched AGM-109 / Kh-55 rows: msl_rule_drift.py)
        const bool datalink = cid == 972;
        double gap = 0;
        Result rl, rc;
        int expectBad = 0;
        if (const int r = Case(sw, world, 11, cid, 12000, gap, rl, rc, 10, datalink ? retarget : forgets, datalink ? 3 : 4, &expectBad)) return r;
        const double dEnd = (rl.end < 0) != (rc.end < 0) ? 1e9 : std::fabs(rl.end - rc.end);
        const bool ok = expectBad == 0 && dEnd <= 0.3 && gap <= 1.0 && rc.end >= 0;
        std::printf("  class %g target dies at 10 s: %s, Lua end %.1f s, C++ end %.1f s, gap %.2f m, %d log mismatches\n", cid, datalink ? "retargets" : "climbs and bursts", rl.end, rc.end, gap, expectBad);
        policyBad += !ok;
    }
    { bool ok = false; if (const int r = SamCase(sw, world, ok)) return r; policyBad += !ok; }
    for (const auto& c : {std::make_tuple("destroyer", 3, 3, 1), std::make_tuple("cruiser", 9, 3, 3)}) {
        int distinct = 0, most = 0;
        if (const int r = SalvoCase(sw, world, std::get<0>(c), std::get<1>(c), distinct, most)) return r;
        const bool ok = distinct == std::get<2>(c) && most == std::get<3>(c);
        std::printf("  salvo of %d at 3 %ss: %d ships got a missile, most on one %d (wanted %d / %d)\n", std::get<1>(c), std::get<0>(c), distinct, most, std::get<2>(c), std::get<3>(c));
        policyBad += !ok;
    }
    pass = pass && policyBad == 0;
    std::printf("%s\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
