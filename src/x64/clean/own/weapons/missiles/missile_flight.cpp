// missile_flight.cpp - Missile shots in flight: the list of them (who fired each one at what) and one guidance tick after each air step.
// The law is msl::MissileTick through missile_host.h; this file gives it the rocket (RocketBody) and the game's Lua 5.1 (A51).
// A shot of a Missile class that gun fire did not announce (a plane's rack, another computer's shot) flies as a plain rocket.
// Threads (shot_inbox.h): the exe steps rockets on FrameJobPool workers (job wave 3 of the fixed step 875BB0) and runs smartweapons.lua only
// on the thread of the fixed step. launched() and afterAirStep() only leave a request in the inbox; the fixed step's own callback list
// (874DE0, after all job waves and before the mission's queued Lua calls) takes them out and does the list and the Lua work there.
#include "../../shared/owners.h"
#include "../../shared/exe_fields.h"
#include <cstdio>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cstring>
#include <mutex>
#include "../../shared/game.h"
#include "../../exe/addresses.h"
#include "missile_flight.h"
#include "player_shot.h"
#include "target_rule.h"
#include "own/shared/mission_end.h"
#include "../clock.h"
#include "missile_inbox.h"
#include "missile_look_game.h"
#include "rocket_object.h"
#include "guest_text.h"
#include "cell_launch.h"
#include "vls_lid.h"
#include "launch_style.h"
#include "aam_lock.h"
#include "../shots/shots_types.h"
#include "gen_src/dll/features/lua51.h"
#include "missile_host.h"
#include "missile_reach.h"
#include "lua_types.h"   // lua_cpp::unitByNumber
#include "../under_keel.h"   // [realism] switches (missile_terrain*)
#include "gen_src/modules/gui/mainmenu_map/missile_icons.h"

namespace x32 { void glog(const char* format, ...); Fn core_fn(u32 va); }

namespace weapons::missile {
// the salvo plan's hooks, defined below outside the anonymous namespace (declared here so the plan setup inside it binds to them)
void refreshRooms(ultra::lua::State* L);
void planLog(const char* line);
namespace {
using namespace weapons::shots;
using GameVec3 = weapons::guns::Vec3;                                      // msl::Vec3 (doubles) is the law's, from missile_host.h
namespace lua = ultra::lua;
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
    bool ordered = false;                                                  // the player's own trigger: its target is not re-planned
    bool sam = false;                                                      // a SAM (salvo_plan.h), for guidedBy
    s32 side = -1;                                                         // the launcher's, for committedOn
    s32 plane = 0;                                                         // a SAM: the plane it flies at, for committedOn (target may be its squadron)
    double id = 0;                                                         // its ID in Lua; key "s<id>" in SmartShots
    float lastStep = 0;                                                    // game seconds
    float launchedAt = 0;                                                  // game seconds when the fixed step thread took its launch
    float lidWaited = 0;                                                   // seconds it waited in its cell for the lid (vls_lid.h)
    bool born = false, gone = false, unguided = false;                     // gone: its Lua table waits to be dropped
    bool endLogged = false;                                                // its "MSL ... end:" line is written
    s32 vehicle = 0;                                                       // its vehicle class, once stepped
    msl::GuideState guide{};
};
InFlight g_list[game::limits::kMissilesInFlight];
std::recursive_mutex g_listLock;                                           // recursive: a Lua call of a step (Ultra.ShotKill) reads the list again
double g_nextId = kFirstId;
bool g_fullLogged = false;
// ---- what the rocket threads leave for the Lua thread
MissileInbox& g_inbox = missileInbox();                                    // missile_inbox.cpp: the rocket threads fill it
bool g_inboxFullLogged = false;
u32 g_refusedLogged = 0;
constexpr int kLaunchLogLines = 64;                                        // "MSL shot" lines in guest64.log (the gate counts them; luaSmartLog of a ship only renames it)
int g_launchLogged = 0;

float now() { return ::weapons::gameTime(); }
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
const bool endsAreHeard = [] {                                             // ended(): the memory of the rocket goes back now; the sweep of the next step drops the Lua table
    endedInList.store([](u32 rocket) {
        const std::lock_guard<std::recursive_mutex> guard(g_listLock);
        if (InFlight* const m = find(rocket + static_cast<u32>(offsetof(Rocket, flight)))) m->gone = true;
    }, std::memory_order_release);
    return true;
}();
const bool idsAreTold = [] {                                               // for the log lines of missile_look.cpp
    look::idInList.store([](u32 flight) {
        const std::lock_guard<std::recursive_mutex> guard(g_listLock);
        const InFlight* const m = find(flight);
        return m ? m->id : 0.0;
    }, std::memory_order_release);
    return true;
}();
void keyOf(const InFlight& m, char (&key)[24]) { std::snprintf(key, sizeof key, "s%.0f", m.id); }
lua::State* luaState() {
    const GameLua* game = reinterpret_cast<const GameLua*>(static_cast<uintptr_t>(owners::game<u32>()));
    return game ? reinterpret_cast<lua::State*>(static_cast<uintptr_t>(game->state)) : nullptr;
}
// drops the Lua tables of shots that are gone and frees their places (a load or a new mission: the clock went back, all of them)
// one line per missile when it ends (lane B grades hits and the SAMs in the air from them; cheap: one glog per missile, at most kEndLines)
constexpr int kEndLines = 4000;
int g_endLogged = 0;
const char* missileName(s32 vehicle) {
    switch (vehicle) {
    case 970: return "Harpoon"; case 972: return "Tomahawk"; case 973: return "Standard"; case 997: return "5V55R"; case 998: return "S-300F";
    case 980: return "P-1000"; case 981: return "YJ-18"; case 983: return "P-700"; case 994: return "Kalibr"; case 995: return "Granat";
    case 1000: return "AGM-109"; case 1001: return "Kh-55"; case 1010: return "AIM-9"; case 1029: return "AIM-120C";
    default: return "missile";
    }
}
void logEnd(InFlight& m, s32 vehicle, const char* why, float height) {
    if (m.endLogged) return;
    if (vehicle == 0) vehicle = m.vehicle;
    m.endLogged = true;
    if (g_endLogged >= kEndLines) return;
    ++g_endLogged;
    char key[24];
    keyOf(m, key);
    x32::glog("MSL %s %s end: %s at t=%.1f after %.1f s (vehicle %d owner %d target %d, %.0f m)", missileName(vehicle), key, why, now(),
              now() - m.launchedAt, vehicle, m.owner, m.target, height);
}
void sweep(lua::State* L) {
    const float t = now();
    for (InFlight& m : g_list) {
        if (!m.flight) continue;
        if (!m.gone && t >= m.lastStep && t - m.lastStep < kForgottenAfter) continue;
        logEnd(m, 0, "gone", 0.0f);                                        // not stepped for a while (unguided, or ended without our notice)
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
// The rockets go with their mission; until the sweep above noticed, the map read their places in freed memory (missilesInFlight). Their Lua tables went with the Lua.
void clearRooms();
void missionEnds() {
    clearRooms();
    selectNoMissiles();
    releaseHold();
    rule::takeNotice();
    firedByHand().unit.store(0);
    firedByHand().until.store(0.0f);
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    static LaunchRequest launches[game::limits::kMissilesInFlight];
    static StepRequest steps[game::limits::kMissilesInFlight];
    g_inbox.takeLaunches(launches);
    g_inbox.takeSteps(steps);
    for (InFlight& m : g_list) m = InFlight{};
}
const game::mission_end::Registered kMissionEnd("missiles", &missionEnds);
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
        ::game::callVia<u32>(k3_0085DC80, game::exe::fn::math::makeSquare, &local);
        forgetWorld(rocket);
        flight->velocity = local.forward * lengthOf(flight->velocity);
    }
    void setSpeed(double speed) { flight->velocity = localOf(rocket).forward * static_cast<float>(speed); }
    void end() { ended = true; }
    const char* why = nullptr;                                             // how its law ended it (ShotHost): hit / miss / fuze / lost
    int endsWith = 0;                                                      // kEndsInAir (msl_step.h LostClimb), kEndsOnShip (MissileFuze)
    msl::Vec3 endAt{};
    const Counted<Effect>* endEffect(int how) const {                      // its class's own: ExplAirEfx, ExplArmorEfx
        const ShotClass* const c = flight->cls.get();
        return c == nullptr ? nullptr : how == kEndsInAir ? &c->airBurst : how == kEndsOnShip ? &c->unitImpactInAir : nullptr;
    }
    bool hasEffect(int how) const { const Counted<Effect>* const e = endEffect(how); return e && e->get(); }
    void endWith(int how, const msl::Vec3& at) { endsWith = how; endAt = at; }
    // terrain following (src/shared/msl_terrain.h): the world's ground at x, z (World_GroundHeightAt 903860: the highest landscape there,
    // false = none: the sea) and the [realism] numbers. Locals lie on our stack, below 4 GB (guest_text.h).
    static bool groundAt(double x, double z, double& h) {
        const u32 theGame = owners::game<u32>();
        const u32 world = theGame ? *x32::gp<u32>(theGame + kWorldAt) : 0;
        if (!world) return false;
        GameVec3 point{static_cast<float>(x), 0.0f, static_cast<float>(z)};
        float height = 0.0f;
        if (!(::game::callVia<u32>(k3_00903860, game::exe::fn::planes::groundHeight, world, {&point, &height}) & 0xFF)) return false;
        h = height;
        return true;
    }
    static bool terrainCfg(bool land, msl::TerrainCfg& c) {
        const under_keel::Settings& s = under_keel::settings();
        if (!s.terrain) return false;
        c.on = true;
        c.clearance = land ? s.clearCruise : s.clearSkim;
        c.lookahead = s.lookahead;
        c.step = s.step;
        c.climbDeg = s.climbDeg;
        return true;
    }
    static bool samTerrainCfg(msl::TerrainCfg& c) { return under_keel::samTerrain(c); }
    static constexpr u32 kWorldAt = offsetof(exe_fields::Game, world);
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
        m.ordered = r.ordered;
        m.sam = r.sam;
        m.side = r.side;
        m.plane = r.plane;
        m.id = g_nextId++;
        m.lastStep = m.launchedAt = now();
        if (r.rail.isArm) {                                                // the rail as it was drawn at the shot: the missile has to leave along it
            char key[24];
            keyOf(m, key);
            x32::glog("MSL arm %s: yaw %.1f pitch %.1f at %.1f %.1f %.1f", key, r.rail.yaw, r.rail.pitch, r.rail.x, r.rail.y, r.rail.z);
        }
        return;
    }
    if (!g_fullLogged) { g_fullLogged = true; x32::glog("MSL shots full (%d): a new Missile shot is not guided", game::limits::kMissilesInFlight); }
}
// the player fired at a target the missile cannot reach (missile_reach.h): the HUD line of the scripts (MissionNarrative, as "AIM-9 HIT"),
// the shot flies on (owner 17/12: warning only). The text is a literal of this image, below 4 GB.
void sayToPlayer(lua::State* L, const char* text) {
    const int top = A51::gettop(L);
    A51::getglobal(L, "MissionNarrative");
    if (A51::type(L, -1) == kFunction) {
        A51::pushstring(L, text);
        A51::pcall(L, 1, 0);
    }
    A51::settop(L, top);
}
void warnOutOfRange(lua::State* L) { sayToPlayer(L, "OUT OF RANGE"); }
// why his missile was not fired (target_rule.h): left by the player's trigger, said here because only this thread may call Lua
void sayRefusal(lua::State* L) {
    if (const char* const text = rule::textOf(rule::takeNotice())) sayToPlayer(L, text);
}
// one guidance tick of the rocket that asked for it in this fixed step. Its entry and its life are checked again here: no pointer is kept
// from the worker's step except the rocket's address of this same fixed step (objects are released only at its end, 875BB0 World_ReleaseExpiredObjects)
void stepOne(lua::State* L, u32 rocket) {
    Rocket* const self = reinterpret_cast<Rocket*>(static_cast<uintptr_t>(rocket));
    InFlight* m = find(addressOf(&self->flight));
    if (!m || m->unguided) return;
    const Entity* e = reinterpret_cast<const Entity*>(static_cast<uintptr_t>(rocket));
    if (e->isDead || e->isDying || e->isLeaving) {                         // the game ended it: its impact or its fuze against planes in this step
        const float y = worldOf(reinterpret_cast<Entity*>(self)).place.y;
        logEnd(*m, vehicleIdOf(&self->flight), y <= 3.0f ? "miss" : "hit", y);   // on the sea = a miss
        m->gone = true;
        return;
    }
    const ShotClass* const shotClass = self->flight.cls.get();
    if (!shotClass || shotClass->kind != kMissileShot) { logEnd(*m, 0, "gone", 0.0f); m->gone = true; return; }   // not the Missile shot of this entry any more
    if (!L) return;
    m->lastStep = now();
    if (!self->ignited) return;                                            // air-launched missile still falling clear during IgnitionDelay (OpenAfterTime)
    RocketBody body{reinterpret_cast<Entity*>(self), &self->flight};
    const s32 vehicleId = vehicleIdOf(body.flight);
    m->vehicle = vehicleId;
    const float age = now() - m->launchedAt;
    if (launch::inShipExit(m->born, isSwitchedAirMissile(vehicleId), static_cast<float>(body.forward().y), age - m->lidWaited)) {
                                                                           // out of its cell / tube, slowly, along the launch direction (launch_style.h)
        const msl::Vec3 at = body.place();                                 // first its cell's lid opens (vls_lid.h; no lid: no wait)
        const lid::Wait wait = lid::waitInCell(age, m->lidWaited, now(), lid::cellWaits().openAt(lid::Place{static_cast<float>(at.x), static_cast<float>(at.y), static_cast<float>(at.z)}, now()));
        m->lidWaited = wait.waited;
        body.setSpeed(wait.waits ? 0.0 : cell::exitSpeed(age - m->lidWaited));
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
        launch.noLock = m->target == aam::kNoLock;                         // the player's AAM fired without a lock (aam_lock.h): it flies straight
        launch.ordered = m->ordered;
    }
    const bool ok = stepShot<A51>(L, &guideOf, body, key, first ? &launch : nullptr);
    A51::settop(L, top);
    if (first && m->outOfRange) warnOutOfRange(L);
    if (first && g_launchLogged < kLaunchLogLines) {
        ++g_launchLogged;
        const msl::Vec3 at = body.place();
        // gun target: what the launcher aimed at (0 = none); target: what the launch tick took (also its own pick, 0 = none: the law ends it)
        x32::glog("MSL shot %s: vehicle %d owner %d gun target %d target %d at %.1f m, %.2f s after launch, guided %d, plane %d, side %d", key, vehicleId, m->owner,
                  m->target, static_cast<s32>(launch.targetId), at.y, now() - m->launchedAt, ok ? 1 : 0, static_cast<s32>(launch.planeId), m->side);
    }
    if (first && m->sam) m->plane = static_cast<s32>(launch.planeId);      // 0 = no lock: it climbs and bursts, on its way to nobody
    if (first && launch.targetId > 0) m->target = static_cast<s32>(launch.targetId);   // the plan's target: the side's count per target
    m->born = true;
    if (!ok) m->unguided = true;                                           // no SmartMissile entry, or a Lua error (logged as MSLERR)
    if (body.ended) {
        logEnd(*m, vehicleId, body.why ? body.why : "miss", static_cast<float>(body.place().y));
        m->gone = true;
        if (const Counted<Effect>* const effect = body.endsWith ? body.endEffect(body.endsWith) : nullptr; effect && effect->get()) {
            const GameVec3 at{static_cast<float>(body.endAt.x), static_cast<float>(body.endAt.y), static_cast<float>(body.endAt.z)};
            const GameVec3 along = localOf(body.rocket).forward;           // its own effect, loaded with the class (never made mid-battle)
            callRegisters(game::exe::fn::shot::endEffect, effect, &at, {&along});
        }
        ::game::callVia<u32>(k3_00926D90, game::exe::fn::entity::remove, body.rocket, {kEndsItself});
    }
}
void drainInbox() {
    claimLuaThread();
    planEnv().committedOn = [](int32_t target, int32_t side) { return committedOn(target, side, false); };                                  // the salvo plan's count and log (missile_host.h)
    planEnv().gunReaches = [](int32_t ship, int32_t target) {
        const auto reaches = gunReachesHook().load();
        const u32 from = addressOf(lua_cpp::unitByNumber(static_cast<uint16_t>(ship))), at = addressOf(lua_cpp::unitByNumber(static_cast<uint16_t>(target)));
        return reaches && from && at && reaches(from, at);
    };
    planEnv().log = &planLog;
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
    if (L) sayRefusal(L);
    if (L) refreshRooms(L);
    if (!g_inboxFullLogged && g_inbox.dropped()) { g_inboxFullLogged = true; x32::glog("MSL inbox full (%d): some Missile shots were not guided in a step", game::limits::kMissilesInFlight); }
    if (const u32 refused = refusedOffLuaThread().load(std::memory_order_relaxed); refused != g_refusedLogged) {
        g_refusedLogged = refused;
        x32::glog("MSL stepShot refused %u calls off the Lua thread", refused);
    }
}
// The fixed step's callback list (874DE0): a chain of objects, each called once per fixed step with the step length. One that does
// not keep its place (keep == 0) leaves the chain after its call. The chain starts at the word data_E0B748 and ends at the object
// data_E0B76C. The exe reads `next` after the call, because a callback may change the chain.
struct StepCallback {
    u32 table;                                                             // slot 4: run(float seconds)
    u8 unknown04[8];
    Ref<StepCallback> previous;
    Ref<StepCallback> next;
    u8 unknown14[4];
    u8 inChain;                                                            // cleared when it leaves the chain
    u8 keep;                                                               // 0 = leaves after this call
};
static_assert(offsetof(StepCallback, previous) == 0xC && offsetof(StepCallback, next) == 0x10 && offsetof(StepCallback, inChain) == 0x18 &&
              offsetof(StepCallback, keep) == 0x19);
void runStepCallbacks(x32::Cpu& c) {
    const float seconds = global<float>(game::exe::var::rdata::rdata_D0DE84);   // the fixed step, 1/20 s
    u32 at = global<u32>(game::exe::var::data::data_E0B748);
    if (at == game::exe::var::data::data_E0B76C) return;
    do {
        StepCallback* callback = reinterpret_cast<StepCallback*>(static_cast<uintptr_t>(at));
        callVirtual(callback, 4, {seconds});
        const Ref<StepCallback> next = callback->next;
        if (!callback->keep) {                                             // unlink: previous->next = next, next->previous = previous
            callback->inChain = 0;
            callback->previous->next = next;
            callback->next->previous = callback->previous;
            c.edx = callback->next.address;
            c.ecx = callback->previous.address;
        }
        at = next.address;
    } while (at != game::exe::var::data::data_E0B76C);
    c.eax = game::exe::var::data::data_E0B76C;
}
// 874DE0 (no arguments, plain ret): the game's callbacks first, then the Missile shots of this step
void runFixedStepCallbacks(x32::Cpu& c) {
    const u32 esi = c.esi;
    runStepCallbacks(c);
    c.esi = esi;
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    drainInbox();
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
    c.esp += 4;                                                            // ret
}
x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FixedStepCallbackList_Run), "missile_flight", "FixedStepCallbackList_Run", runFixedStepCallbacks},
};
const bool installed = game::install(rows);
}  // namespace

// launched() and afterAirStep(): missile_inbox.cpp (the rocket threads; it links without Lua)
// ---- the list as data: for the map, the AA choice and Lua (M3)
int guidedBy(int32_t ownerNumber, bool sam) {
    if (ownerNumber == 0) return 0;
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);       // the same order as drainInbox: the list, then the inbox
    int n = 0;
    for (const InFlight& m : g_list) n += m.flight && !m.gone && !m.unguided && m.owner == ownerNumber && m.sam == sam ? 1 : 0;
    return n + g_inbox.waitingBy(ownerNumber, sam);
}
// missile_flight.h. The one count of the salvo plan (planEnv) and of the crews' SAMs (gun.h hasEnoughSams)
int committedOn(int32_t targetNumber, int32_t side, bool sam) {
    if (targetNumber == 0) return 0;
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    const float t = now();
    int n = 0;
    for (const InFlight& m : g_list) {
        if (!m.flight || m.gone) continue;
        const reach::Row* const row = m.sam ? reach::rowOf(m.vehicle) : nullptr;
        n += msl::salvo::countsOn({m.sam, m.born, m.target, m.plane, m.side, t - m.launchedAt, row ? row->lifetime : 0.0}, targetNumber, side, sam) ? 1 : 0;
    }
    return sam ? n + g_inbox.waitingAt(targetNumber, side) : n;
}
// anti-ship missiles of `side` whose target is not chosen yet: still in the inbox or in their cells (not born)
int unbornOf(int32_t side) {
    const std::lock_guard<std::recursive_mutex> guard(g_listLock);
    int n = 0;
    for (const InFlight& m : g_list) n += m.flight && !m.gone && !m.sam && !m.born && m.side == side ? 1 : 0;
    return n + g_inbox.waitingOf(side);
}
// shipHasRoom: the gun threads ask, the fixed step (Lua thread) answers with planTargets
namespace {
struct RoomAsk {
    int32_t owner = 0, vehicle = 0;
    float asked = -1e9f, at = -1e9f, refusedSaid = -1e9f;
    msl::salvo::Share room{};
    s32 side = 0;
    int samCap = msl::salvo::kSamPerShip;
    int capFrom = 0;                                                       // 0 not read yet, 1 the SmartFc row, 2 the default (salvo_plan.h)
    char name[32] = {};                                                    // the ship's Name (for the FC line)
};
constexpr float kRefusedEvery = 5.0f;                                      // game seconds between two "refused" FC lines of one ship
constexpr float kRoomFresh = 0.5f, kRoomAskedLately = 3.0f;               // game seconds
RoomAsk g_rooms[game::limits::kMissilesInFlight];
unsigned g_granted[3] = {};                                                // anti-ship launches allowed per side, ever (under g_roomLock)
unsigned& grantedOf(s32 side) { return g_granted[side >= 0 && side < 3 ? side : 2]; }
std::mutex g_roomLock;
void clearRooms() {
    const std::lock_guard<std::mutex> guard(g_roomLock);
    for (RoomAsk& r : g_rooms) r = RoomAsk{};
    for (unsigned& n : g_granted) n = 0;
}
}
bool shipHasRoom(int32_t ownerNumber, int32_t vehicle) {
    const float t = now();
    const bool sam = msl::salvo::isSam(vehicle);
    int samCap = msl::salvo::kSamPerShip, capFrom = 0;
    char name[40];
    std::snprintf(name, sizeof name, "ship %d", ownerNumber);
    {
        const std::lock_guard<std::mutex> guard(g_roomLock);
        RoomAsk* found = nullptr;
        RoomAsk* free = nullptr;
        for (RoomAsk& r : g_rooms) {
            if (t < r.asked || t < r.at) r = RoomAsk{};
            if (r.owner == ownerNumber && r.vehicle == vehicle) { found = &r; break; }
            if (!free && (r.owner == 0 || t - r.asked > kRoomAskedLately)) free = &r;
        }
        if (!found && free) { *free = RoomAsk{ownerNumber, vehicle, t}; found = free; }
        if (found) found->asked = t;
        if (!sam) return found && t >= found->at && t - found->at <= kRoomFresh && msl::salvo::take(found->room, grantedOf(found->side));   // not worked out yet: it holds one step
        if (found) { samCap = found->samCap; capFrom = found->capFrom; if (found->name[0]) std::snprintf(name, sizeof name, "%s", found->name); }
    }
    const int inUse = guidedBy(ownerNumber, true);
    const bool ok = inUse < samCap;
    bool say = ok;
    if (!ok) {                                                             // crews ask every step: one refused line per ship every kRefusedEvery
        const std::lock_guard<std::mutex> guard(g_roomLock);
        for (RoomAsk& r : g_rooms)
            if (r.owner == ownerNumber && r.vehicle == vehicle && (t < r.refusedSaid || t - r.refusedSaid >= kRefusedEvery)) { r.refusedSaid = t; say = true; }
    }
    if (say)
        x32::glog("FC %s SAM channels in use %d/cap %d (cap from %s) %s at t=%.1f", name[0] ? name : "ship", inUse, samCap,
                  capFrom == 1 ? "SmartFc row" : capFrom == 2 ? "default" : "default, row not read yet", ok ? "launch" : "refused", t);
    return ok;
}
void refreshRooms(lua::State* L) {
    const float t = now();
    RoomAsk asks[game::limits::kMissilesInFlight];
    int n = 0;
    {
        const std::lock_guard<std::mutex> guard(g_roomLock);
        for (const RoomAsk& r : g_rooms)
            if (r.owner != 0 && t >= r.asked && t - r.asked <= kRoomAskedLately && (t < r.at || t - r.at > kRoomFresh / 2)) asks[n++] = r;
    }
    for (int i = 0; i < n; ++i) {
        unsigned granted[3];                                               // before the counts below: a launch in between counts twice for a moment, never not at all
        { const std::lock_guard<std::mutex> guard(g_roomLock); std::memcpy(granted, g_granted, sizeof granted); }
        const int top = A51::gettop(L);
        A51::checkstack(L, 48);
        msl::LuaHost<A51> h{};
        h.L = L;
        int need = 0;
        s32 side = 0;
        int samCap = msl::salvo::kSamPerShip, capFrom = 0;
        char name[32] = {};
        if (const int owner = pushUnit(L, asks[i].owner)) {
            if (msl::salvo::isSam(asks[i].vehicle)) {
                bool fromRow = false;
                samCap = samCapOf<A51>(h, owner, &fromRow);
                capFrom = fromRow ? 1 : 2;
                std::snprintf(name, sizeof name, "%s", h.Str(owner, "Name").c_str());
            } else {
                msl::Vec3 p{};
                PlanResult r;
                if (h.Pos(owner, p)) planTargets<A51>(h, owner, asks[i].vehicle, p, r);
                side = static_cast<s32>(r.side);
                need = r.room - unbornOf(side);
            }
        }
        A51::settop(L, top);
        const std::lock_guard<std::mutex> guard(g_roomLock);
        for (RoomAsk& r : g_rooms)
            if (r.owner == asks[i].owner && r.vehicle == asks[i].vehicle) {
                r.room = {need, granted[side >= 0 && side < 3 ? side : 2]}; r.side = side; r.samCap = samCap; r.at = t;
                if (capFrom) { r.capFrom = capFrom; std::memcpy(r.name, name, sizeof name); }
            }
    }
}
void planLog(const char* line) { x32::glog("%s", line); }
// Ultra.SalvoRoom(ship, missileClass) -> n: how many anti-ship missiles the ship's next salvo may launch (lua_sys_auto.h SmartAutoShip):
// what it may still guide (salvo_plan.h room) and what its targets in reach still need (planTargets: sum of W - C, less the side's
// missiles still in their cells). The salvo only decides how many; each launch tick picks the target (one plan).
int luaSalvoRoom(lua::State* L) {
    double n = 0;
    if (A51::type(L, 1) == kTable) {
        msl::LuaHost<A51> h{};
        h.L = L;
        A51::checkstack(L, 48);
        const double vehicle = A51::tonumber(L, 2);
        msl::Vec3 p{};
        PlanResult r;
        if (h.Pos(1, p)) planTargets<A51>(h, 1, vehicle, p, r);
        const int ship = static_cast<int32_t>(h.KeyNum(1, "ID"));
        const int need = r.room - unbornOf(static_cast<int32_t>(r.side));
        const int may = msl::salvo::room(false, guidedBy(ship, false));
        n = need < may ? need : may;
        if (n < 0) n = 0;
    }
    A51::pushnumber(L, n);
    return 1;
}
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
        ::game::callVia<u32>(k3_00926D90, game::exe::fn::entity::remove, reinterpret_cast<Entity*>(rocket), {kEndsItself});
        A51::pushboolean(L, 1);
        return 1;
    }
    A51::pushboolean(L, 0);
    return 1;
}
}  // namespace weapons::missile
extern "C" const x32::Fn k3a_00874DE0 = &::weapons::missile::runFixedStepCallbacks; extern "C" void k3_00874DE0(x32::Cpu& c) { k3a_00874DE0(c); }   // K3 direct target (batch 6: adapter of this module)
