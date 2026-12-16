// missile_flight.cpp - Missile shots in flight: the list of them (who fired each one at what) and one guidance tick after each air step.
// The law is msl::MissileTick through missile_host.h; this file gives it the rocket (RocketBody) and the game's Lua 5.1 (A51).
// A shot of a Missile class that gun fire did not announce (a plane's rack, another computer's shot) flies as a plain rocket.
// Threads (shot_inbox.h): the exe steps rockets on FrameJobPool workers (job wave 3 of the fixed step 875BB0) and runs smartweapons.lua only
// on the thread of the fixed step. launched() and afterAirStep() only leave a request in the inbox; the fixed step's own callback list
// (874DE0, after all job waves and before the mission's queued Lua calls) takes them out and does the list and the Lua work there.
#include <cstdio>
#include <cstring>
#include <mutex>
#include "../../shared/game.h"
#include "../../exe/addresses.h"
#include "missile_flight.h"
#include "shot_inbox.h"
#include "guest_text.h"
#include "cell_launch.h"
#include "launch_style.h"
#include "../shots/shots_types.h"
#include "gen_src/dll/features/lua51.h"
#include "missile_host.h"
#include "gen_src/modules/gui/mainmenu_map/missile_icons.h"

namespace x32 { void glog(const char* format, ...); Fn core_fn(u32 va); }

namespace weapons::missile {
namespace {
using namespace weapons::shots;
using GameVec3 = weapons::guns::Vec3;                                      // msl::Vec3 (doubles) is the law's, from missile_host.h
namespace lua = ultra::lua;
struct Rocket { u8 unknown000[0x54]; s32 side; u8 unknown058[0x310 - 0x58]; Flight flight; u8 unknown3E4[0x494 - 0x3E4]; u8 ignited; u8 unknown495[3]; };   // a rocket object (0x498 bytes)
static_assert(offsetof(Rocket, side) == 0x54 && offsetof(Rocket, flight) == 0x310 && offsetof(Rocket, ignited) == 0x494 && sizeof(Rocket) == 0x498);
struct GameLua { u8 unknown0000[0x1A0C]; u32 ownerTable; u32 state; };    // theGame: the mission's Lua owner at +1A0Ch, its lua_State after the table
static_assert(offsetof(GameLua, state) == 0x1A10);
constexpr s32 kEndsItself = 1;                                             // how a shot ends at its fuze (shots/impact.cpp: the same)
constexpr float kForgottenAfter = 2.0f;                                    // seconds without an air step: the rocket is gone
constexpr double kFirstId = 1e7;                                           // ID of a shot in Lua: above every unit number (int16)

// the guest stack of this thread, for texts above 4 GB that Lua must read (guest_text.h)
struct GuestStack {
    u32& top() { return game::cpu().esp; }
    char* at(u32 address) { return x32::gp<char>(address); }
};
template <class Use> decltype(auto) guestText(const char* text, Use&& use) { GuestStack stack; return withGuestText(stack, text, use); }

struct A51 {                                                               // msl_luahost.h over the game's Lua 5.1 (as src/game/features/msl_step.cpp)
    using S = lua::State;                                                  // every const char* given to Lua goes through guestText: the API reads 32-bit addresses
    static int gettop(S* L) { return lua::gettop(L); }
    static void settop(S* L, int i) { lua::settop(L, i); }
    static int type(S* L, int i) { return lua::type(L, i); }
    static double tonumber(S* L, int i) { return lua::tonumber(L, i); }
    static int toboolean(S* L, int i) { return lua::toboolean(L, i); }
    static const char* tostr(S* L, int i) { return lua::tolstring(L, i, nullptr); }
    static void pushnil(S* L) { lua::pushnil(L); }
    static void pushnumber(S* L, double v) { lua::pushnumber(L, v); }
    static void pushboolean(S* L, int b) { lua::pushboolean(L, b); }
    static void pushstring(S* L, const char* s) { guestText(s, [&](const char* t) { lua::pushstring(L, t); }); }
    static void pushvalue(S* L, int i) { lua::pushvalue(L, i); }
    static void getfield(S* L, int i, const char* k) { guestText(k, [&](const char* t) { lua::getfield(L, i, t); }); }
    static void setfield(S* L, int i, const char* k) { guestText(k, [&](const char* t) { lua::setfield(L, i, t); }); }
    static void gettable(S* L, int i) { lua::gettable(L, i); }
    static void getglobal(S* L, const char* n) { getfield(L, lua::kGlobalsIndex, n); }
    static void setglobal(S* L, const char* n) { setfield(L, lua::kGlobalsIndex, n); }
    static int pcall(S* L, int n, int r) { return lua::pcall(L, n, r, 0); }
    static void rawgeti(S* L, int i, int n) { lua::rawgeti(L, i, n); }
    static int rawequal(S* L, int a, int b) { return lua::rawequal(L, a, b); }
    static void createtable(S* L, int a, int b) { lua::createtable(L, a, b); }
    static void insert(S* L, int i) { lua::insert(L, i); }
    static int checkstack(S* L, int n) { return lua::checkstack(L, n); }
};

// ---- the list: only the Lua thread changes it (drainInbox and the Lua calls below); the map reads it under the same lock
struct InFlight {
    u32 flight = 0;                                                        // 0 = free
    s32 owner = 0, target = 0;                                             // unit numbers at launch
    bool outOfRange = false;                                               // the player's own shot out of reach: warned once, at its launch tick
    double id = 0;                                                         // its ID in Lua; key "s<id>" in SmartShots
    float lastStep = 0;                                                    // game seconds
    float launchedAt = 0;                                                  // game seconds when the fixed step thread took its launch
    bool born = false, gone = false, unguided = false;                     // gone: its Lua table waits to be dropped
    msl::GuideState guide{};
};
InFlight g_list[game::limits::kMissilesInFlight];
std::recursive_mutex g_listLock;                                           // recursive: a Lua call of a step (Ultra.ShotKill) reads the list again
double g_nextId = kFirstId;
bool g_fullLogged = false;
// ---- what the rocket threads leave for the Lua thread
ShotInbox<game::limits::kMissilesInFlight> g_inbox;
bool g_inboxFullLogged = false;
u32 g_refusedLogged = 0;
constexpr int kLaunchLogLines = 64;                                        // "MSL shot" lines in guest64.log (the gate counts them; luaSmartLog of a ship only renames it)
int g_launchLogged = 0;

float now() { return global<float>(game::exe::var::gameTime); }
InFlight* find(u32 flight) {
    for (InFlight& m : g_list) if (m.flight == flight && !m.gone) return &m;
    return nullptr;
}
msl::GuideState& guideOf(double id, double) {
    for (InFlight& m : g_list) if (m.flight && m.id == id) return m.guide;
    static msl::GuideState spare;                                          // never: every guided shot has its entry
    spare = {};
    return spare;
}
void keyOf(const InFlight& m, char (&key)[24]) { std::snprintf(key, sizeof key, "s%.0f", m.id); }
lua::State* luaState() {
    const GameLua* game = reinterpret_cast<const GameLua*>(static_cast<uintptr_t>(global<u32>(game::exe::var::theGame)));
    return game ? reinterpret_cast<lua::State*>(static_cast<uintptr_t>(game->state)) : nullptr;
}
// drops the Lua tables of shots that are gone and frees their places (a load or a new mission: the clock went back, all of them)
void sweep(lua::State* L) {
    const float t = now();
    for (InFlight& m : g_list) {
        if (!m.flight) continue;
        if (!m.gone && t >= m.lastStep && t - m.lastStep < kForgottenAfter) continue;
        if (L && m.born) {
            char key[24];
            keyOf(m, key);
            A51::getglobal(L, "SmartShots");
            if (A51::type(L, -1) == kTable) { A51::pushnil(L); A51::setfield(L, -2, key); }
            A51::settop(L, -2);
        }
        m = InFlight{};
    }
}
// pushes thisTable[tostring(number)] (nil when there is none); returns its stack index or 0
int pushUnit(lua::State* L, s32 number) {
    if (number == 0) return 0;
    char key[16];
    std::snprintf(key, sizeof key, "%d", number);
    A51::getglobal(L, "thisTable");
    if (A51::type(L, -1) != kTable) { A51::settop(L, -2); return 0; }
    A51::getfield(L, -1, key);
    A51::insert(L, -2);
    A51::settop(L, -2);
    if (A51::type(L, -1) != kTable) { A51::settop(L, -2); return 0; }
    return A51::gettop(L);
}

// ---- the shot as the law's missile
struct RocketBody {
    Entity* rocket;
    Flight* flight;
    bool ended = false;
    msl::Vec3 place() const { const GameVec3 p = worldOf(rocket).place; return {p.x, p.y, p.z}; }
    msl::Vec3 forward() const { const GameVec3 f = localOf(rocket).forward; return {f.x, f.y, f.z}; }
    void steer(const msl::Vec3& d) {                                       // the nose at once, the way with it
        Matrix& local = localOf(rocket);
        local.forward = GameVec3{static_cast<float>(d.x), static_cast<float>(d.y), static_cast<float>(d.z)};
        call(game::exe::fn::math::makeSquare, &local);
        forgetWorld(rocket);
        flight->velocity = local.forward * lengthOf(flight->velocity);
    }
    void setSpeed(double speed) { flight->velocity = localOf(rocket).forward * static_cast<float>(speed); }
    void end() { ended = true; }
};

// the number of the shot's vehicle class (SmartMissile / SmartSamProfiles / SmartAamFlights key), 0 = none
s32 vehicleIdOf(const Flight* flight) {
    const u8* cls = reinterpret_cast<const u8*>(flight->cls.get());
    const u32 vehicle = cls ? *reinterpret_cast<const u32*>(cls + kVehicleAt) : 0;
    return vehicle ? *reinterpret_cast<const s32*>(static_cast<uintptr_t>(vehicle) + kVehicleIdAt) : 0;
}

// ---- the Lua thread: the requests of this fixed step
void addLaunch(const LaunchRequest& r) {
    if (InFlight* old = find(r.flight)) old->gone = true;                  // a rocket gone without our notice, its memory used again
    for (InFlight& m : g_list) {
        if (m.flight) continue;
        m = InFlight{};
        m.flight = r.flight;
        m.owner = r.owner;
        m.target = r.target;
        m.outOfRange = r.outOfRange;
        m.id = g_nextId++;
        m.lastStep = m.launchedAt = now();
        return;
    }
    if (!g_fullLogged) { g_fullLogged = true; x32::glog("MSL shots full (%d): a new Missile shot is not guided", game::limits::kMissilesInFlight); }
}
// the player fired at a target the missile cannot reach (missile_reach.h): the HUD line of the scripts (MissionNarrative, as "AIM-9 HIT"),
// the shot flies on (owner 17/12: warning only). The text is a literal of this image, below 4 GB.
void warnOutOfRange(lua::State* L) {
    const int top = A51::gettop(L);
    A51::getglobal(L, "MissionNarrative");
    if (A51::type(L, -1) == kFunction) {
        A51::pushstring(L, "OUT OF RANGE");
        A51::pcall(L, 1, 0);
    }
    A51::settop(L, top);
}
// one guidance tick of the rocket that asked for it in this fixed step. Its entry and its life are checked again here: no pointer is kept
// from the worker's step except the rocket's address of this same fixed step (objects are released only at its end, 875BB0 World_ReleaseExpiredObjects)
void stepOne(lua::State* L, u32 rocket) {
    Rocket* const self = reinterpret_cast<Rocket*>(static_cast<uintptr_t>(rocket));
    InFlight* m = find(addressOf(&self->flight));
    if (!m || m->unguided) return;
    const Entity* e = reinterpret_cast<const Entity*>(static_cast<uintptr_t>(rocket));
    if (e->isDead || e->isDying || e->isLeaving) { m->gone = true; return; }   // its fuze against planes went off in this step
    const ShotClass* const shotClass = self->flight.cls.get();
    if (!shotClass || shotClass->kind != kMissileShot) { m->gone = true; return; }   // not the Missile shot of this entry any more
    if (!L) return;
    m->lastStep = now();
    if (!self->ignited) return;                                            // air-launched missile still falling clear during IgnitionDelay (OpenAfterTime)
    RocketBody body{reinterpret_cast<Entity*>(self), &self->flight};
    const s32 vehicleId = vehicleIdOf(body.flight);
    if (launch::inShipExit(m->born, isSwitchedAirMissile(vehicleId), static_cast<float>(body.forward().y), now() - m->launchedAt)) {
                                                                           // out of its cell / tube, slowly, along the launch direction (launch_style.h)
        body.setSpeed(cell::exitSpeed(now() - m->launchedAt));
        return;                                                            // the law's launch tick runs when the exit is over
    }
    char key[24];
    keyOf(*m, key);
    const int top = A51::gettop(L);
    A51::checkstack(L, 8);
    Launch launch;
    const bool first = !m->born;
    if (first) {
        launch.vehicle = vehicleId;
        launch.id = m->id;
        launch.owner = pushUnit(L, m->owner);
        launch.target = pushUnit(L, m->target);
    }
    const bool ok = stepShot<A51>(L, &guideOf, body, key, first ? &launch : nullptr);
    A51::settop(L, top);
    if (first && m->outOfRange) warnOutOfRange(L);
    if (first && g_launchLogged < kLaunchLogLines) {
        ++g_launchLogged;
        const msl::Vec3 at = body.place();
        // gun target: what the launcher aimed at (0 = none); target: what the launch tick took (also its own pick, 0 = none: the law ends it)
        x32::glog("MSL shot %s: vehicle %d owner %d gun target %d target %d at %.1f m, %.2f s after launch, guided %d", key, vehicleId, m->owner,
                  m->target, static_cast<s32>(launch.targetId), at.y, now() - m->launchedAt, ok ? 1 : 0);
    }
    m->born = true;
    if (!ok) m->unguided = true;                                           // no SmartMissile entry, or a Lua error (logged as MSLERR)
    if (body.ended) {
        m->gone = true;
        call(game::exe::fn::entity::remove, body.rocket, {kEndsItself});
    }
}
void drainInbox() {
    claimLuaThread();
    static LaunchRequest launches[game::limits::kMissilesInFlight];
    static StepRequest steps[game::limits::kMissilesInFlight];
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    const int launchCount = g_inbox.takeLaunches(launches);
    for (int i = 0; i < launchCount; ++i) addLaunch(launches[i]);
    const int stepCount = g_inbox.takeSteps(steps);
    const u32 step = global<u32>(game::exe::var::stepNumber);
    lua::State* const L = luaState();
    for (int i = 0; i < stepCount; ++i)
        if (steps[i].step == step) stepOne(L, steps[i].rocket);           // a request of an older step: its rocket may be gone, it is dropped
    if (L) sweep(L);
    if (!g_inboxFullLogged && g_inbox.dropped()) { g_inboxFullLogged = true; x32::glog("MSL inbox full (%d): some Missile shots were not guided in a step", game::limits::kMissilesInFlight); }
    if (const u32 refused = refusedOffLuaThread().load(std::memory_order_relaxed); refused != g_refusedLogged) {
        g_refusedLogged = refused;
        x32::glog("MSL stepShot refused %u calls off the Lua thread", refused);
    }
}
// the fixed step's callback list (874DE0): the game's callbacks first, then the Missile shots of this step (thiscall-free, no arguments)
void runFixedStepCallbacks(x32::Cpu& c) {
    x32::core_fn(game::exe::fn::other::BSP_FixedStepCallbackList_Run)(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    drainInbox();
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FixedStepCallbackList_Run), "missile_flight", "FixedStepCallbackList_Run", runFixedStepCallbacks},
};
const bool installed = game::install(rows);
}  // namespace

// gun fire, a plane's rack: any thread (a FrameJobPool worker too)
void launched(u32 flight, s32 ownerNumber, s32 targetNumber, bool outOfRange) { g_inbox.announce(flight, ownerNumber, targetNumber, outOfRange); }

// the rocket's air step on its worker: no Lua, no list; only "this Missile shot wants its guidance in this fixed step"
void afterAirStep(u32 rocket, float seconds) {
    const Rocket* const self = reinterpret_cast<const Rocket*>(static_cast<uintptr_t>(rocket));
    const ShotClass* const shotClass = self->flight.cls.get();
    if (!shotClass || shotClass->kind != kMissileShot) return;             // a plain rocket
    g_inbox.askStep(rocket, global<u32>(game::exe::var::stepNumber), seconds);
}
// ---- the list as data: for the map, the AA choice and Lua (M3)
int missilesInFlight(ShotView* out, int max) {
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    int n = 0;
    for (const InFlight& m : g_list) {
        if (!m.flight || m.gone || n >= max) continue;
        Rocket* const rocket = reinterpret_cast<Rocket*>(static_cast<uintptr_t>(m.flight - offsetof(Rocket, flight)));
        const Entity* const e = reinterpret_cast<const Entity*>(rocket);
        if (e->isDead || e->isDying || e->isLeaving) continue;
        const Matrix& world = worldOf(reinterpret_cast<Entity*>(rocket));
        const GameVec3 at = world.place, forward = world.forward;
        const u8* const cls = reinterpret_cast<const u8*>(rocket->flight.cls.get());
        const u32 vehicle = cls ? *reinterpret_cast<const u32*>(cls + kVehicleAt) : 0;
        ShotView& v = out[n++];
        v.id = m.id; v.owner = m.owner; v.target = m.target; v.side = rocket->side;
        v.x = at.x; v.y = at.y; v.z = at.z; v.fx = forward.x; v.fz = forward.z;
        v.vehicleClass = vehicle ? *reinterpret_cast<const s32*>(static_cast<uintptr_t>(vehicle) + kVehicleIdAt) : 0;
        v.look = missile_icons::lookOf(v.vehicleClass);
        v.icon = missile_icons::iconOf(static_cast<missile_icons::Look>(v.look));
    }
    return n;
}

// Ultra.GetMissilesInFlight([party [, own]]): the Missile shots as a list like recon.kamikaze, for the scripts that count / choose among missiles.
// party given: the shots of other parties (the enemies of party), or with own = true those of party itself; no party: all of them.
// An entry: ID (number, "s<ID>" in SmartShots), Dead = false, Class = {ID = vehicle class}, Party, Owner / Target (the unit tables), x y z, Look, Icon, Shot = true.
// Data only: it changes nothing in the game; GetPosition and the like do not take these entries (M5 adds the shot-aware calls with the data switch).
int luaMissilesInFlight(lua::State* L) {
    const int top = A51::gettop(L);
    const bool hasParty = top >= 1 && A51::type(L, 1) == lua::kNumber;
    const double party = hasParty ? A51::tonumber(L, 1) : 0;
    const bool ownOnly = top >= 2 && A51::toboolean(L, 2);
    A51::checkstack(L, 16);
    A51::createtable(L, 0, 0);
    const int list = A51::gettop(L);
    A51::getglobal(L, "table");
    A51::getfield(L, -1, "insert");
    const int insertAt = A51::gettop(L);
    static ShotView views[game::limits::kMissilesInFlight];
    const int count = missilesInFlight(views, game::limits::kMissilesInFlight);
    for (int i = 0; i < count; ++i) {
        const ShotView& v = views[i];
        const int base = A51::gettop(L);
        const int owner = pushUnit(L, v.owner);
        bool hasOwnerParty = false;
        double ownerParty = 0;
        if (owner) {
            A51::getfield(L, owner, "Party");
            if (A51::type(L, -1) == lua::kNumber) { hasOwnerParty = true; ownerParty = A51::tonumber(L, -1); }
            A51::settop(L, -2);
        }
        if (hasParty && hasOwnerParty && ((ownerParty == party) != ownOnly)) { A51::settop(L, base); continue; }
        const int target = pushUnit(L, v.target);
        A51::pushvalue(L, insertAt);
        A51::pushvalue(L, list);
        A51::createtable(L, 0, 12);
        const int e = A51::gettop(L);
        A51::pushnumber(L, v.id); A51::setfield(L, e, "ID");
        A51::pushboolean(L, 0); A51::setfield(L, e, "Dead");
        A51::createtable(L, 0, 1);
        A51::pushnumber(L, v.vehicleClass); A51::setfield(L, -2, "ID");
        A51::setfield(L, e, "Class");
        if (hasOwnerParty) { A51::pushnumber(L, ownerParty); A51::setfield(L, e, "Party"); }
        if (owner) { A51::pushvalue(L, owner); A51::setfield(L, e, "Owner"); }
        if (target) { A51::pushvalue(L, target); A51::setfield(L, e, "Target"); }
        A51::pushnumber(L, v.x); A51::setfield(L, e, "x");
        A51::pushnumber(L, v.y); A51::setfield(L, e, "y");
        A51::pushnumber(L, v.z); A51::setfield(L, e, "z");
        A51::pushnumber(L, v.look); A51::setfield(L, e, "Look");
        A51::pushnumber(L, v.icon); A51::setfield(L, e, "Icon");
        A51::pushboolean(L, 1); A51::setfield(L, e, "Shot");
        A51::pcall(L, 2, 0);
        A51::settop(L, base);
    }
    A51::settop(L, list);
    return 1;
}
// Ultra.ShotPosition(id): x, y, z of the Missile shot with that ID now (the ID of GetMissilesInFlight), or nothing when it is gone.
// Ultra.ShotKill(id): the shot ends at once as at its fuze (the AA shoots it down); true when there was such a shot. Both read the same list as above.
int luaShotPosition(lua::State* L) {
    static ShotView views[game::limits::kMissilesInFlight];
    const double id = A51::tonumber(L, 1);
    const int count = missilesInFlight(views, game::limits::kMissilesInFlight);
    for (int i = 0; i < count; ++i) {
        if (views[i].id != id) continue;
        A51::pushnumber(L, views[i].x); A51::pushnumber(L, views[i].y); A51::pushnumber(L, views[i].z);
        return 3;
    }
    return 0;
}
int luaShotKill(lua::State* L) {
    const double id = A51::tonumber(L, 1);
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    for (InFlight& m : g_list) {
        if (!m.flight || m.gone || m.id != id) continue;
        Rocket* const rocket = reinterpret_cast<Rocket*>(static_cast<uintptr_t>(m.flight - offsetof(Rocket, flight)));
        m.gone = true;
        call(game::exe::fn::entity::remove, reinterpret_cast<Entity*>(rocket), {kEndsItself});
        A51::pushboolean(L, 1);
        return 1;
    }
    A51::pushboolean(L, 0);
    return 1;
}
}  // namespace weapons::missile
