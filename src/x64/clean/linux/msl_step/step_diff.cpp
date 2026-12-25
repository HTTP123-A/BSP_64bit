// MSL2 2b offline differential test (Linux, g++, system liblua5.2, or Lua 5.1 = the game's version with -DLUA51): the REAL smartweapons.lua (stage copy) runs
// luaMissileStep + luaMissileBoost in Lua 5.2; the C++ (src/shared/msl_step.h through msl_luahost.h, the same host code as
// bsp_ultra.dll but on the Lua 5.2 API) runs the same tick on the same world; command lists + unit fields must match.
// Also: the dry-run host (msl_dryhost.h) must produce the C++ command list without touching anything.
//   step_diff <smartweapons.lua> <step_world.lua> [seeds] [ticks] [old=new mutation of the Lua source]
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "msl_dryhost.h"
#include "msl_luahost.h"
#include "msl_stepglue.h"

extern "C" {
typedef struct lua_State lua_State;
typedef int (*lua_CFunction)(lua_State*);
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
void lua_rawgeti(lua_State*, int, int);
int lua_rawequal(lua_State*, int, int);
void lua_createtable(lua_State*, int, int);
void lua_insert(lua_State*, int);
int lua_checkstack(lua_State*, int);
void lua_rawseti(lua_State*, int, int);
#ifdef LUA51   // Lua 5.1 = the game's version (apt liblua5.1-0): g++ -DLUA51 ... -l:liblua5.1.so.0
int luaL_loadbuffer(lua_State*, const char*, size_t, const char*);
double lua_tonumber(lua_State*, int);
int lua_pcall(lua_State*, int, int, int);
size_t lua_objlen(lua_State*, int);
#else          // Lua 5.2 (liblua5.2.so.0)
int luaL_loadbufferx(lua_State*, const char*, size_t, const char*, const char*);
double lua_tonumberx(lua_State*, int, int*);
int lua_pcallk(lua_State*, int, int, int, int, lua_CFunction);
size_t lua_rawlen(lua_State*, int);
void lua_getglobal(lua_State*, const char*);
void lua_setglobal(lua_State*, const char*);
#endif
}
#ifdef LUA51
static const int kGlobals = -10002;   // LUA_GLOBALSINDEX
static int Lload(lua_State* L, const char* b, size_t n, const char* name) { return luaL_loadbuffer(L, b, n, name); }
static double Lnum(lua_State* L, int i) { return lua_tonumber(L, i); }
static int Lpcall(lua_State* L, int n, int r) { return lua_pcall(L, n, r, 0); }
static size_t Llen(lua_State* L, int i) { return lua_objlen(L, i); }
static void Lgetglobal(lua_State* L, const char* n) { lua_getfield(L, kGlobals, n); }
static void Lsetglobal(lua_State* L, const char* n) { lua_setfield(L, kGlobals, n); }
static const char* kCompat = "";   // 5.1 has table.getn and unpack
#else
static int Lload(lua_State* L, const char* b, size_t n, const char* name) { return luaL_loadbufferx(L, b, n, name, nullptr); }
static double Lnum(lua_State* L, int i) { return lua_tonumberx(L, i, nullptr); }
static int Lpcall(lua_State* L, int n, int r) { return lua_pcallk(L, n, r, 0, 0, nullptr); }
static size_t Llen(lua_State* L, int i) { return lua_rawlen(L, i); }
static void Lgetglobal(lua_State* L, const char* n) { lua_getglobal(L, n); }
static void Lsetglobal(lua_State* L, const char* n) { lua_setglobal(L, n); }
static const char* kCompat = "table.getn = table.getn or function(t) return #t end; unpack = unpack or table.unpack";
#endif

struct A52 {
    using S = lua_State;
    static int gettop(S* L) { return lua_gettop(L); }
    static void settop(S* L, int i) { lua_settop(L, i); }
    static int type(S* L, int i) { return lua_type(L, i); }
    static double tonumber(S* L, int i) { return Lnum(L, i); }
    static int toboolean(S* L, int i) { return lua_toboolean(L, i); }
    static const char* tostr(S* L, int i) { return lua_tolstring(L, i, nullptr); }
    static void pushnil(S* L) { lua_pushnil(L); }
    static void pushnumber(S* L, double v) { lua_pushnumber(L, v); }
    static void pushboolean(S* L, int b) { lua_pushboolean(L, b); }
    static void pushstring(S* L, const char* s) { lua_pushstring(L, s); }
    static void pushvalue(S* L, int i) { lua_pushvalue(L, i); }
    static void getfield(S* L, int i, const char* k) { lua_getfield(L, i, k); }
    static void setfield(S* L, int i, const char* k) { lua_setfield(L, i, k); }
    static void getglobal(S* L, const char* n) { Lgetglobal(L, n); }
    static void setglobal(S* L, const char* n) { Lsetglobal(L, n); }
    static int pcall(S* L, int n, int r) { return Lpcall(L, n, r); }
    static void rawgeti(S* L, int i, int n) { lua_rawgeti(L, i, n); }
    static int rawequal(S* L, int a, int b) { return lua_rawequal(L, a, b); }
    static void createtable(S* L, int a, int b) { lua_createtable(L, a, b); }
    static void insert(S* L, int i) { lua_insert(L, i); }
    static int checkstack(S* L, int n) { return lua_checkstack(L, n); }
};
using Host = msl::LuaHost<A52>;

static std::map<double, msl::GuideState> g_guide;
static msl::GuideState& GuideFor(double key, double) { return g_guide[key]; }
static const msl::GuideState* Peek(double key) { auto it = g_guide.find(key); return it == g_guide.end() ? nullptr : &it->second; }

static std::string ReadFile(const char* p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
static bool Load(lua_State* L, const std::string& src, const char* name) {
    if (Lload(L, src.data(), src.size(), name) != 0 || Lpcall(L, 0, 0) != 0) {
        std::printf("load %s: %s\n", name, lua_tolstring(L, -1, nullptr));
        lua_settop(L, -2);
        return false;
    }
    return true;
}
static double NumAt(lua_State* L, int t, const char* k, double def) {
    lua_getfield(L, t, k);
    const double v = lua_type(L, -1) == 3 ? Lnum(L, -1) : def;
    lua_settop(L, -2);
    return v;
}
// REC (global) -> commands, REC emptied
static std::vector<msl::Cmd> TakeRec(lua_State* L) {
    std::vector<msl::Cmd> out;
    Lgetglobal(L, "REC");
    const int t = lua_gettop(L);
    const int n = static_cast<int>(Llen(L, t));
    for (int i = 1; i <= n; ++i) {
        lua_rawgeti(L, t, i);
        const int e = lua_gettop(L);
        msl::Cmd c;
        lua_getfield(L, e, "k");
        c.kind = msl::CmdKindOf(lua_tolstring(L, -1, nullptr));
        lua_settop(L, -2);
        lua_getfield(L, e, "id");   // the raw e.ID (number or numeric string) -> lua_tonumber, like IdOf
        c.id = (lua_type(L, -1) == 3 || lua_type(L, -1) == 4) ? Lnum(L, -1) : std::nan("");
        lua_settop(L, -2);
        c.n[0] = NumAt(L, e, "a", 0); c.n[1] = NumAt(L, e, "b", 0); c.n[2] = NumAt(L, e, "c", 0);
        lua_getfield(L, e, "s");
        if (lua_type(L, -1) == 4) c.s = lua_tolstring(L, -1, nullptr);
        lua_settop(L, e - 1);
        out.push_back(c);
    }
    lua_settop(L, t - 1);
    lua_createtable(L, 0, 0);
    Lsetglobal(L, "REC");
    return out;
}
static bool CallWorld(lua_State* L, const char* fn, int nargs, int nres) {   // World.fn(args on top)
    Lgetglobal(L, "World");
    lua_getfield(L, -1, fn);
    lua_insert(L, -nargs - 2);
    lua_settop(L, -2);   // drop World: fn, args
    if (Lpcall(L, nargs, nres) != 0) { std::printf("World.%s: %s\n", fn, lua_tolstring(L, -1, nullptr)); lua_settop(L, -2); return false; }
    return true;
}

struct Totals {
    long ticks = 0, missiles = 0, cmds = 0, logs = 0, fuzes = 0, turns = 0, speeds = 0, tomEnd = 0, sprint = 0, pilots = 0;
    long dryDiff = 0, dryTouched = 0, luaDiff = 0, okDiff = 0, sams = 0, samDiff = 0, impacts = 0, cutoffs = 0, missed = 0;
    long aams = 0, aamDiff = 0, aamHits = 0, aamTimeouts = 0, aamDeparted = 0, aamLost = 0;
    long torps = 0, torpDiff = 0, torpSkip = 0, torpPick = 0, torpAsw = 0, torpAvoid = 0, torpDecoy = 0, torpLost = 0, torpDepth = 0, torpRelease = 0, torpReport = 0;
    double maxNum = 0;
    int shown = 0;
};

static int RunSeed(const std::string& sw, const std::string& world, unsigned seed, int ticks, Totals& T) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    // Lua 5.1 names the stage file uses, before loading it
    Load(L, kCompat, "compat");
    if (!Load(L, sw, "smartweapons.lua") || !Load(L, world, "step_world.lua")) { lua_close(L); return 2; }
    g_guide.clear();
    lua_pushnumber(L, seed);
    if (!CallWorld(L, "init", 1, 0)) { lua_close(L); return 2; }
    Host host{L, &GuideFor, {}};
    for (int k = 0; k < ticks; ++k) {
        if (!CallWorld(L, "tick", 0, 2)) { lua_close(L); return 2; }
        const bool full = lua_toboolean(L, -1) != 0;
        lua_settop(L, -2);
        const int list = lua_gettop(L);
        const int n = static_cast<int>(Llen(L, list));
        ++T.ticks;
        for (int i = 1; i <= n; ++i) {
            lua_checkstack(L, 60);
            lua_rawgeti(L, list, i);
            const int entry = lua_gettop(L);
            lua_getfield(L, entry, "unit");
            const int U = lua_gettop(L);
            lua_getfield(L, entry, "spec");
            const int P = lua_gettop(L);
            lua_getfield(L, entry, "kind");
            const std::string kind = lua_type(L, -1) == 4 ? lua_tolstring(L, -1, nullptr) : "";
            const bool sam = kind == "sam", aam = kind == "aam", torp = kind == "torp";   // 2c Standard / 2d AAM / 2e torpedo tick
            lua_settop(L, P);
            int K = 0, B = P, FB = U;   // 2e: K = the torpedo kind (string), FB = its state table SmartTorp[key], B = stack base
            if (torp) {
                lua_getfield(L, entry, "side");
                lua_getfield(L, entry, "tkind");
                K = lua_gettop(L);
                lua_pushvalue(L, K - 1);
                CallWorld(L, "setSide", 1, 0);
                FB = host.TorpState(U);
                if (!FB) { std::printf("torpedo without state in the list\n"); lua_settop(L, list); continue; }
                B = FB;
            }
            const msl::FieldSpec* spec = sam ? msl::kSamSpec : aam ? msl::kAamSpec : torp ? msl::kTorpSpec : msl::kStepSpec;
            const int nspec = sam ? msl::kSamSpecCount : aam ? msl::kAamSpecCount : torp ? msl::kTorpSpecCount : msl::kStepSpecCount;
            if (aam) ++T.aams;
            if (torp) ++T.torps;
            ++T.missiles;
            if (sam) ++T.sams;
            TakeRec(L);
            msl::FieldVal f0[msl::kMaxFields], fd[msl::kMaxFields], fd1[msl::kMaxFields], fc[msl::kMaxFields], fl[msl::kMaxFields];
            msl::SnapshotFields(host, FB, spec, nspec, f0);
            lua_settop(L, B);
            Lgetglobal(L, "SmartRandSeed");
            const double seed0 = Lnum(L, -1);
            lua_settop(L, B);
            std::string sig0;
            if (torp) { lua_pushvalue(L, U); CallWorld(L, "torpSig", 1, 1); sig0 = lua_tolstring(L, -1, nullptr); lua_settop(L, B); }
            // 1. dry run: commands recorded, nothing written
            msl::DryHost<Host> dry(host, FB, &Peek);
            if (aam) dry.extra = host.Get(U, "SmartAamShot");
            const bool okD = sam ? msl::SamStepBody(dry, U) : aam ? msl::AamStepBody(dry, U, P, host.Now()) : torp ? msl::TorpStepBody(dry, P, U, K, host.Now()) : msl::MissileTick(dry, U, P, full);
            msl::SnapshotFields(dry, FB, spec, nspec, fd);
            lua_settop(L, B);
            msl::SnapshotFields(host, FB, spec, nspec, fd1);
            lua_settop(L, B);
            Lgetglobal(L, "SmartRandSeed");
            const bool seedMoved = Lnum(L, -1) != seed0;
            lua_settop(L, B);
            if (torp) {
                lua_pushvalue(L, U); CallWorld(L, "torpSig", 1, 1);
                if (sig0 != lua_tolstring(L, -1, nullptr)) { ++T.dryTouched; if (T.shown < 12) { ++T.shown; std::printf("dry-run changed the world: %s\n   now %s\n", sig0.c_str(), lua_tolstring(L, -1, nullptr)); } }
                lua_settop(L, B);
            }
            const std::vector<msl::Cmd> recD = TakeRec(L);
            const msl::StepDiff dUnchanged = msl::CompareStep({}, {}, f0, fd1, spec, nspec, 0);
            if (seedMoved) ++T.dryTouched;
            if (!recD.empty() || msl::StepDiffAny(dUnchanged)) ++T.dryTouched;
            const bool drySkip = torp && dry.skip;
            if (drySkip) ++T.torpSkip;
            // 2. C++ for real
            lua_pushvalue(L, U);
            CallWorld(L, torp ? "copyTorp" : "copyUnit", 1, 1);
            const int copy = lua_gettop(L);
            const bool okC = sam ? msl::SamStepBody(host, U) : aam ? msl::AamStepBody(host, U, P, host.Now()) : torp ? msl::TorpStepBody(host, P, U, K, host.Now()) : msl::MissileTick(host, U, P, full);
            lua_settop(L, copy);
            msl::SnapshotFields(host, FB, spec, nspec, fc);
            lua_settop(L, copy);
            const std::vector<msl::Cmd> recC = TakeRec(L);
            lua_pushvalue(L, U); lua_pushvalue(L, copy);
            CallWorld(L, torp ? "restoreTorp" : "restoreUnit", 2, 0);
            // 3. the Lua
            if (sam) { lua_pushvalue(L, U); CallWorld(L, "luaTickSam", 1, 1); }
            else if (torp) { lua_pushvalue(L, P); lua_pushvalue(L, U); lua_pushvalue(L, K); CallWorld(L, "luaTickTorp", 3, 1); }
            else if (aam) { lua_pushvalue(L, U); lua_pushvalue(L, P); CallWorld(L, "luaTickAam", 2, 1); }
            else { lua_pushvalue(L, U); lua_pushvalue(L, P); lua_pushboolean(L, full); CallWorld(L, "luaTick", 3, 1); }
            const bool okL = lua_toboolean(L, -1) != 0;
            lua_settop(L, copy);
            msl::SnapshotFields(host, FB, spec, nspec, fl);
            lua_settop(L, copy);
            const std::vector<msl::Cmd> recL = TakeRec(L);
            const msl::StepDiff dd = drySkip ? msl::StepDiff{} : msl::CompareStep(dry.cmds, recC, fd, fc, spec, nspec, 0);
            std::vector<msl::Cmd> said = recC;                                  // the C++ says "%1 MISS" + the name apart (player_text.h), the script the whole text
            for (msl::Cmd& c : said) if (c.kind == msl::kCmdNarr) c.s = text::inEnglish(c.s);
            const msl::StepDiff dl = msl::CompareStep(said, recL, fc, fl, spec, nspec, 1e-12);
            if (msl::StepDiffAny(dd) || (!drySkip && okD != okC)) ++T.dryDiff;
            if (msl::StepDiffAny(dl)) { ++T.luaDiff; if (sam) ++T.samDiff; if (aam) ++T.aamDiff; if (torp) ++T.torpDiff; }
            if (torp) { lua_pushnil(L); CallWorld(L, "setSide", 1, 0); }
            if (okC != okL) ++T.okDiff;
            if (dl.maxNum > T.maxNum) T.maxNum = dl.maxNum;
            if ((msl::StepDiffAny(dl) || msl::StepDiffAny(dd) || okC != okL) && T.shown < 12) {
                ++T.shown;
                std::printf("seed %u tick %d %s %d full %d ok c++ %d lua %d dry %d: %s | dry: %s\n", seed, k, sam ? "SAM" : aam ? "AAM" : torp ? "torpedo" : "missile", i, full, okC, okL, okD,
                            dl.first.c_str(), dd.first.c_str());
                if (T.shown <= 3) {
                    for (auto& c : recC) std::printf("   c++ %s\n", msl::CmdText(c).c_str());
                    for (auto& c : recL) std::printf("   lua %s\n", msl::CmdText(c).c_str());
                }
            }
            for (auto& c : recL) {
                ++T.cmds;
                if (c.kind == msl::kCmdLog) {
                    ++T.logs;
                    if (c.s.find("FUZE") != std::string::npos) ++T.fuzes;
                    if (c.s.find("Tomahawk end") != std::string::npos) ++T.tomEnd;
                    if (c.s.find("sprint") != std::string::npos) ++T.sprint;
                }
                if (c.kind == msl::kCmdTurn) ++T.turns;
                if (c.kind == msl::kCmdSpeed) ++T.speeds;
                if (c.kind == msl::kCmdPilot) ++T.pilots;
                if (c.kind == msl::kCmdImpact) ++T.impacts;
                if (c.kind == msl::kCmdMoveTo) ++T.cutoffs;
                if (c.kind == msl::kCmdLog && c.s.find("missed pass") != std::string::npos) ++T.missed;
                if (c.kind == msl::kCmdAamLog && c.s.find("hit lock") != std::string::npos) ++T.aamHits;
                if (c.kind == msl::kCmdAamLog && c.s.find("timeout") != std::string::npos) ++T.aamTimeouts;
                if (c.kind == msl::kCmdAamLog && c.s.find("departure") != std::string::npos) ++T.aamDeparted;
                if (c.kind == msl::kCmdAamLog && c.s.find("target lost") != std::string::npos) ++T.aamLost;
                if (torp && c.kind == msl::kCmdTorpDepth) ++T.torpDepth;
                if (torp && c.kind == msl::kCmdLog) {
                    if (c.s.find(" -> ") != std::string::npos) ++T.torpPick;
                    if (c.s.find(" ASW") != std::string::npos) ++T.torpAsw;
                    if (c.s.find("AVOID torp") != std::string::npos) ++T.torpAvoid;
                    if (c.s.find("the decoy") != std::string::npos) ++T.torpDecoy;
                    if (c.s.find("lost the trail") != std::string::npos) ++T.torpLost;
                    if (c.s.find("DECOY") != std::string::npos) ++T.torpRelease;
                    if (c.s.find(" m/s, moves ") != std::string::npos) ++T.torpReport;
                }
            }
            // the world goes on with the Lua run's commands
            Lgetglobal(L, "World"); lua_pushvalue(L, U); lua_setfield(L, -2, "cur"); lua_settop(L, -2);
            lua_createtable(L, static_cast<int>(recL.size()), 0);
            const int rt = lua_gettop(L);
            for (size_t j = 0; j < recL.size(); ++j) {
                lua_createtable(L, 0, 6);
                lua_pushstring(L, msl::CmdName(recL[j].kind)); lua_setfield(L, -2, "k");
                if (!std::isnan(recL[j].id)) { lua_pushnumber(L, recL[j].id); lua_setfield(L, -2, "id"); }
                lua_pushnumber(L, recL[j].n[0]); lua_setfield(L, -2, "a");
                lua_pushnumber(L, recL[j].n[1]); lua_setfield(L, -2, "b");
                lua_pushnumber(L, recL[j].n[2]); lua_setfield(L, -2, "c");
                if (!recL[j].s.empty()) { lua_pushstring(L, recL[j].s.c_str()); lua_setfield(L, -2, "s"); }
                lua_rawseti(L, rt, static_cast<int>(j + 1));
            }
            CallWorld(L, "apply", 1, 0);
            lua_settop(L, list);
        }
        lua_settop(L, 0);
    }
    Lgetglobal(L, "World");
    const double ie = NumAt(L, -1, "initErrors", 0), le = NumAt(L, -1, "luaErrors", 0);
    lua_getfield(L, -1, "lastLuaError");
    if (le > 0 && seed < 3) std::printf("seed %u: %g Lua step errors (last: %s), %g launch errors\n", seed, le, lua_tolstring(L, -1, nullptr), ie);
    lua_close(L);
    return 0;
}

// ---------------------------------------------------------------- --control: the staged luaMissileControl with a real Ultra table
using Glue = msl::StepGlue<A52>;
extern "C" void lua_pushcclosure(lua_State*, lua_CFunction, int);
static int UStep(lua_State* L) { return Glue::Step(L); }
static int UDry(lua_State* L) { return Glue::Dry(L); }
static int URec(lua_State* L) { return Glue::Rec(L); }
static int UCheck(lua_State* L) { return Glue::Check(L); }
static int UGuide(lua_State* L) { return Glue::Guide(L); }
static int USam(lua_State* L) { return Glue::SamStep(L); }
static int USamDry(lua_State* L) { return Glue::SamDry(L); }
static int UAam(lua_State* L) { return Glue::AamStep(L); }
static int UAamDry(lua_State* L) { return Glue::AamDry(L); }
static int UTorp(lua_State* L) { return Glue::TorpStep(L); }
static int UTorpDry(lua_State* L) { return Glue::TorpDry(L); }
static int UVls(lua_State* L) { return Glue::VlsStart(L); }
static int UFcCan(lua_State* L) { return Glue::FcCan(L); }
static int UFcLaunch(lua_State* L) { return Glue::FcLaunch(L); }
static int UFcSeen(lua_State* L) { return Glue::FcSeen(L); }
static long g_glueLog;
static void GlueLog(const char* f, ...) {
    if (++g_glueLog > 40) return;
    va_list a;
    va_start(a, f);
    std::vprintf(f, a);
    va_end(a);
    std::printf("\n");
}

struct Ctl { double fcFull = 0, fcCoast = 0, putto = 0, puttoBad = 0, tdepth = 0, errors = 0, mslerr = 0, fuze = 0, turn = 0, kill = 0, impact = 0, chkN = 0, chkMax = 0, chkMiss = 0; std::string lastErr; };
static int RunControl(const std::string& sw, const std::string& world, unsigned seed, int ticks, bool native, Ctl& C) {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    Load(L, kCompat, "compat");
    if (!Load(L, sw, "smartweapons.lua") || !Load(L, world, "step_world.lua")) { lua_close(L); return 2; }
    g_guide.clear();
    Glue::dry.clear(); Glue::rec.clear(); Glue::dryValid = false; { const uint32_t r = Glue::fcm.refused, g = Glue::fcm.granted, c = Glue::fcm.coasting; Glue::fcm.Reset(); Glue::fcm.refused = r; Glue::fcm.granted = g; Glue::fcm.coasting = c; }
    Load(L, native ? "World.control = true; SmartGuide.native = 'shadow'; SmartStep.native = true; SmartSamStep.native = true; SmartAamStep.native = true; SmartTorpStep.native = true"
                   : "World.control = true; SmartGuide.native = 'shadow'; SmartStep.native = 'shadow'; SmartSamStep.native = 'shadow'; SmartAamStep.native = 'shadow'; SmartTorpStep.native = 'shadow'", "mode");
    lua_createtable(L, 0, 9);
    const struct { const char* n; lua_CFunction f; } fns[] = {{"MslStep", UStep}, {"MslStepDry", UDry}, {"MslRec", URec}, {"MslStepCheck", UCheck}, {"MslGuide", UGuide}, {"SamStep", USam}, {"SamStepDry", USamDry}, {"AamStep", UAam}, {"AamStepDry", UAamDry}, {"TorpStep", UTorp}, {"TorpStepDry", UTorpDry}, {"VlsStart", UVls}, {"FcCan", UFcCan}, {"FcLaunch", UFcLaunch}, {"FcSeen", UFcSeen}};
    for (auto& f : fns) { lua_pushcclosure(L, f.f, 0); lua_setfield(L, -2, f.n); }
    Lsetglobal(L, "Ultra");
    lua_pushnumber(L, seed);
    if (!CallWorld(L, "init", 1, 0)) { lua_close(L); return 2; }
    for (int k = 0; k < ticks; ++k) {
        if (!CallWorld(L, "tick", 0, 2)) { lua_close(L); return 2; }
        const bool full = lua_toboolean(L, -1) != 0;
        lua_settop(L, 0);
        lua_pushboolean(L, full);
        if (!CallWorld(L, "controlTick", 1, 0)) { lua_close(L); return 2; }
        lua_settop(L, 0);
    }
    Lgetglobal(L, "World");
    lua_getfield(L, -1, "ctl");
    C.errors += NumAt(L, -1, "errors", 0); C.mslerr += NumAt(L, -1, "mslerr", 0); C.fuze += NumAt(L, -1, "fuze", 0);
    C.turn += NumAt(L, -1, "turn", 0); C.kill += NumAt(L, -1, "kill", 0); C.impact += NumAt(L, -1, "impact", 0); C.tdepth += NumAt(L, -1, "tdepth", 0); C.putto += NumAt(L, -1, "putto", 0); C.fcFull += NumAt(L, -1, "fcFull", 0); C.fcCoast += NumAt(L, -1, "fcCoast", 0); C.puttoBad += NumAt(L, -1, "puttoBad", 0);
    lua_getfield(L, -1, "lastErr");
    if (lua_type(L, -1) == 4 && *lua_tolstring(L, -1, nullptr)) C.lastErr = lua_tolstring(L, -1, nullptr);
    lua_settop(L, 0);
    Lgetglobal(L, "SmartGuideCheck");
    C.chkN += NumAt(L, -1, "n", 0); C.chkMiss += NumAt(L, -1, "miss", 0);
    const double mx = NumAt(L, -1, "max", 0);
    if (mx > C.chkMax) C.chkMax = mx;
    lua_close(L);
    return 0;
}

int main(int argc, char** argv) {
    if (argc >= 4 && std::strcmp(argv[1], "--control") == 0) {   // step_diff --control shadow|native smartweapons.lua step_world.lua [seeds] [ticks]
        const bool native = std::strcmp(argv[2], "native") == 0;
        const std::string sw = ReadFile(argv[3]), world = ReadFile(argv[4]);
        const int seeds = argc > 5 ? std::atoi(argv[5]) : 30, ticks = argc > 6 ? std::atoi(argv[6]) : 600;
        Glue::log = &GlueLog; Glue::guide = &GuideFor; Glue::peek = &Peek; Glue::tol = 1e-12; Glue::summaryEvery = 1u << 30;
        { const char* v = std::getenv("MSL_VLS"); Glue::vls = v && *v == '1'; }
        { const char* d = std::getenv("MSL_TRACE"); if (d && *d) { Glue::trace.on = true; Glue::trace.dir = d; } }
        Ctl C;
        for (int s = 1; s <= seeds; ++s)
            if (RunControl(sw, world, static_cast<unsigned>(s * 7919 + 13), ticks, native, C) != 0) return 2;
        std::printf("control %s: Lua errors %g, MSLERR/SMERR logs %g (last: %s), fuzes %g, SAM impacts %g, kills %g, turns %g\n", native ? "native" : "shadow", C.errors, C.mslerr,
                    C.lastErr.c_str(), C.fuze, C.impact, C.kill, C.turn);
        if (Glue::trace.on) std::printf("  flight trace: %u rows, %u files in %s\n", Glue::trace.rowsTotal, Glue::trace.files, Glue::trace.dir.c_str());
        std::printf("  FC: %g launches refused (log), %g coast logs; manager: refused %u, channels given %u, coasting ticks %u\n", C.fcFull, C.fcCoast, Glue::fcm.refused, Glue::fcm.granted, Glue::fcm.coasting);
        std::printf("  VLS (MSL_VLS=%d): %g SAMs put on a cell, %g not on a cell of their launcher\n", Glue::vls ? 1 : 0, C.putto, C.puttoBad);
        std::printf("  torpedo depth commands %g; torpedo ticks not compared (decoy) %u\n", C.tdepth, Glue::skipped);
        std::printf("  SmartGuide check (MslGuide vs Lua): %g, max %.3g m, steer mismatch %g\n", C.chkN, C.chkMax, C.chkMiss);
        std::printf("  MslStepCheck: %u checks, %u ticks differ (count %u kind %u num %u log %u field %u ok %u), max %.3g, no dry-run %u; native ticks %u (%u stopped)\n",
                    Glue::checks, Glue::diffTicks, Glue::diffCount, Glue::diffKind, Glue::diffNum, Glue::diffLog, Glue::diffField, Glue::diffOk, Glue::maxNum,
                    Glue::noDry, Glue::native, Glue::nativeFail);
        const bool pass = C.puttoBad == 0 && (!Glue::vls || !native || C.putto > 0) && C.errors == 0 && C.mslerr == 0 && Glue::diffTicks == 0 && Glue::noDry == 0 && Glue::nativeFail == 0 &&
                          (native ? Glue::native > 0 : Glue::checks > 0);
        std::printf("%s\n", pass ? "PASS" : "FAIL");
        return pass ? 0 : 1;
    }
    if (argc < 3) { std::printf("usage: step_diff smartweapons.lua step_world.lua [seeds] [ticks] [old=>new]\n"); return 2; }
    std::string sw = ReadFile(argv[1]);
    const std::string world = ReadFile(argv[2]);
    const int seeds = argc > 3 ? std::atoi(argv[3]) : 50, ticks = argc > 4 ? std::atoi(argv[4]) : 600;
    if (argc > 5) {   // mutation of the Lua reference: the test must then report differences
        const std::string m = argv[5];
        const size_t eq = m.find("=>");
        const std::string from = m.substr(0, eq), to = m.substr(eq + 2);
        const size_t at = sw.find(from);
        if (eq == std::string::npos || at == std::string::npos) { std::printf("mutation text not found: %s\n", from.c_str()); return 2; }
        sw.replace(at, from.size(), to);
        std::printf("mutation: '%s' -> '%s'\n", from.c_str(), to.c_str());
    }
    Totals T;
    for (int s = 1; s <= seeds; ++s)
        if (RunSeed(sw, world, static_cast<unsigned>(s * 7919 + 13), ticks, T) != 0) return 2;
    std::printf("ticks %ld, missile ticks %ld, Lua commands %ld (turn %ld, speed %ld, pilot %ld, logs %ld: fuze %ld, tomahawk end %ld, sprint %ld)\n",
                T.ticks, T.missiles, T.cmds, T.turns, T.speeds, T.pilots, T.logs, T.fuzes, T.tomEnd, T.sprint);
    std::printf("SAM ticks %ld (impact %ld, fuel cutoff %ld, missed pass %ld), SAM ticks differ %ld\n", T.sams, T.impacts, T.cutoffs, T.missed, T.samDiff);
    std::printf("AAM ticks %ld (departure %ld, hit %ld, timeout %ld, target lost %ld), AAM ticks differ %ld\n", T.aams, T.aamDeparted, T.aamHits, T.aamTimeouts, T.aamLost, T.aamDiff);
    std::printf("torpedo ticks %ld (pick %ld, ASW log %ld, avoid %ld, decoy follow/ignore %ld, trail lost %ld, decoy release log %ld, report %ld, depth %ld), torpedo ticks differ %ld, dry-run skipped (decoy) %ld\n",
                T.torps, T.torpPick, T.torpAsw, T.torpAvoid, T.torpDecoy, T.torpLost, T.torpRelease, T.torpReport, T.torpDepth, T.torpDiff, T.torpSkip);
    std::printf("C++ vs Lua: %ld missile ticks differ, %ld ok-flag differs, max number diff %.3g\n", T.luaDiff, T.okDiff, T.maxNum);
    std::printf("dry-run vs C++: %ld differ; dry-run touched the world/unit in %ld\n", T.dryDiff, T.dryTouched);
    const bool pass = T.luaDiff == 0 && T.okDiff == 0 && T.dryDiff == 0 && T.dryTouched == 0;
    std::printf("%s\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
