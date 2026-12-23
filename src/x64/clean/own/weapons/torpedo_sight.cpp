// torpedo_sight.cpp - who detects a running torpedo, on the game thread ([realism] torpedo_detect=1; the rules: torpedo_sight.h).
// Module "torpedo_sight". Goes ROUND 0x4C40A0 Game_UpdateInMissionSubsystems (as fx/ship_wake.cpp; both wraps chain), every quarter second of
// game time: the ships of the world (chain 6) look at the torpedoes that weapons/parts/devices.cpp updateWakeOf reported, with the day
// clock [game+21C4h] (realism::daylight, WeatherReconModifiers) and the scene's wave height. Reads only; writes no field of the game.
// The answers are used by ai/ship_avoidance.cpp (evasion) and weapons/missiles/missile_map.cpp (map and minimap symbols).
#include "../shared/owners.h"
#include "../shared/game.h"
#include "../exe/addresses.h"
#include "torpedo_sight.h"
#include "clock.h"                                                         // weapons::gameTime
#include "../ai/units.h"                                                   // game::ai::Game / World / UnitChain / Ship (the ships of the world)
#include "../ships/ship_types.h"                                           // ships::HullBody (a ship's controller: +1Ch its ship, +2Ch its body)
#include "../physics/physics_types.h"                                      // game::physics::Body (pose: the place at +2Ch)
#include <cstring>

namespace game::ai { bool dayClockNow(realism::DayClock& out); }          // ai/gun_ring.cpp: the day clock at [game+21C4h], one reader

namespace torpedo_sight {
namespace {
constexpr int kMostObservers = 512, kLogLines = 60;

// a living ship of the world as an observer (as fx/ship_wake.cpp shipOf): not dead, its controller (Ship +1018h) still its own, the place of
// the controller's physics body (pose place, body +2Ch), its side (+54h) and class number (+C4h)
bool observerOf(const ::game::ai::Unit* unit, Observer& out) {
    if (!unit || unit->dead) return false;
    const auto* controller = static_cast<const ::ships::HullBody*>(static_cast<const ::game::ai::Ship*>(unit)->controller.get());
    if (!controller || static_cast<const void*>(controller->ship.get()) != static_cast<const void*>(unit)) return false;
    const auto* body = static_cast<const ::game::physics::Body*>(controller->physics.get());
    if (!body) return false;
    const ::game::Vec3& place = body->pose.place;
    if (!(place.x == place.x) || !(place.y == place.y) || !(place.z == place.z)) return false;
    out = Observer{place.x, place.y, place.z, unit->side, unit->classId};
    return true;
}
Light lightNow() {
    Light l;
    realism::DayClock clock;
    if (::game::ai::dayClockNow(clock)) {
        l.daylight = realism::daylight(clock);
        l.weather = clock.weather;
    }
    l.waveHeight = ::game::global<float>(::game::exe::var::weather::waveHeight);
    return l;
}
const char* const kDriveNames[3] = {"steam", "faint (oxygen)", "electric"};
int g_logged = 0;
void told(const Observer& who, const Track& what, float distance, bool bySonar) {
    if (g_logged >= kLogLines) return;
    ++g_logged;
    x32::glog("torpedo_sight: side %d (class kind %d) detects a %s torpedo of side %d at %.0f m by %s", who.side, who.classId,
              kDriveNames[static_cast<int>(what.drive)], what.side, distance, bySonar ? "sonar" : "lookouts");
}
void look() {
    const float now = ::weapons::gameTime();
    if (!judgeDue(now)) return;
    const ::game::ai::Game* const game = owners::game<::game::Ref<::game::ai::Game>>().get();
    const ::game::ai::World* const world = game ? game->world.get() : nullptr;
    if (!world) return;
    static Observer observers[kMostObservers];
    int n = 0, guard = 0;
    for (const ::game::ai::Unit* unit : world->chains[::game::ai::kShips]) {   // the ships of the world (chain 6), the newest first
        if (++guard > 4096 || n >= kMostObservers) break;
        if (observerOf(unit, observers[n])) ++n;
    }
    judge(observers, n, lightNow(), now, &told);
}
x32::Fn g_next = nullptr;
void wrapped(x32::Cpu& c) {
    g_next(c);
    look();
}
}  // namespace
}  // namespace torpedo_sight

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp). Twice is harmless: the second call finds its own wrap.
void torpedo_sight_install() {
    using namespace torpedo_sight;
    if (!settings().detect) { glog("torpedo_sight: off ([realism] torpedo_detect=0); torpedo_wake %d", settings().wake ? 1 : 0); return; }
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("torpedo_sight: no function at %08X: every torpedo stays known to all (the game's rule)", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) return;
    g_next = old;
    glog("torpedo_sight: on (torpedo_wake %d): sonar DD %.0f m / sub %.0f m; lookouts by day vs steam %.0f, faint %.0f, electric %.0f m from 15 m",
         settings().wake ? 1 : 0, kDestroyerSonar, kSubmarineSonar, kWakeSightReal[0] * kMachine, kWakeSightReal[1] * kMachine, kWakeSightReal[2] * kMachine);
}
}  // namespace x32
extern "C" int x64_keep_torpedo_sight() { return 1; }
