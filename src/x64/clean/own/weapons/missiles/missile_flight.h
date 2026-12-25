// missile_flight.h - Missile shots in flight (MISSILE_GROUPS_5_6.md 8.2.2 M2): who fired them at what, and their guidance after every air step.
// A Missile shot is a Rocket object whose class has the shot kind Missile (missile_kind.h); its vehicle (SmartMissile key) is its class's
// KamikazePlaneClass. Its guidance is missile_host.h: the law of the Lua missiles (src/shared/msl_step.h), on the shot.
#pragma once
#include <atomic>
#include <cstdint>
#include "shot_inbox.h"

namespace ultra::lua { struct State; }
namespace weapons::missile {
// gun fire (gun_fire.h createShot), a plane's rack (racks.cpp): a shot of a Missile class has left its launcher. flight = the shot's Flight part
// (the rocket + 310h), owner / target = numbers of the units (Actor+174h, their key in Lua's thisTable); target 0 = none.
// Any thread: it only leaves the launch in the inbox (shot_inbox.h); the fixed step's thread enters it in the list.
// outOfRange: the local player's own shot that missile_reach.h says cannot reach its target: "OUT OF RANGE" on the HUD, the shot still flies (anti-ship only: a SAM is not fired then).
// ordered: the local player's own trigger; its target is kept. Any other ship missile takes the salvo plan's target at its launch tick
// (missile_host.h queuedShipTarget / pickShipTarget), and the list keeps that target (the side's "missiles in flight" per target).
void launched(uint32_t flight, int32_t ownerNumber, int32_t targetNumber, bool outOfRange = false, bool ordered = false, bool sam = false,
              int32_t side = -1, int32_t plane = 0, const RailDrawn& rail = {});
// missiles of `side` on their way to unit `targetNumber` (shared/salvo_plan.h countsOn): the anti-ship ones whose target is chosen, or (sam) the SAMs
// at that plane, launches still in the inbox included and those out of fuel not. Whoever fired them, the player too. Any thread.
int committedOn(int32_t targetNumber, int32_t side, bool sam);
// does a gun of this AI ship reach the target (addresses of the two units)? gun.h sets it; the salvo plan asks it for small boats (missile_host.h planTargets)
inline std::atomic<bool (*)(uint32_t ship, uint32_t target)>& gunReachesHook() { static std::atomic<bool (*)(uint32_t, uint32_t)> hook{nullptr}; return hook; }
// how many Missile shots of unit `ownerNumber` are guided now, SAMs or the others (shared/salvo_plan.h: a ship guides at most 4 anti-ship
// missiles and 2 SAMs at once; gun_fire.h fire refuses the next one of its AI): the list and the launches still in the inbox, by what
// launched() was told (no rocket memory is read: a rocket may end on another thread). Any thread.
int guidedBy(int32_t ownerNumber, bool sam);
// does some target in reach of this ship's `vehicle` still need an anti-ship missile? (shared/salvo_plan.h: W - C summed over the
// targets, less the side's missiles still in their cells; missile_host.h planTargets on the Lua thread). Any thread: it answers from
// what the fixed step worked out at most half a second ago, less what the side was allowed since (salvo_plan.h take): true = this one launch is granted,
// so gun_fire.h asks last; a ship asked for the first time gets false (it holds one step).
// A SAM: true while the ship guides fewer SAMs than SmartFc.ships[its class].midcourse (missile_host.h samCapOf; salvo_plan.h
// kSamPerShip when the class has no row or FC is off): one number for the FC channels and this gate.
bool shipHasRoom(int32_t ownerNumber, int32_t vehicle);
// Ultra.SalvoRoom(ship, missileClass) -> n (registered by msl_step.cpp): the salvo's size, from the same plan
int luaSalvoRoom(ultra::lua::State* L);
// the rocket's air step (rocket_step.cpp, on a FrameJobPool worker), after the game's motor and homing: a Missile shot asks for one tick
// of its guidance; the fixed step's thread runs it after all job waves (FixedStepCallbackList 874DE0). Never Lua here.
void afterAirStep(uint32_t rocket, float seconds);
// a rocket is destructed (80ACF0): its entry is gone, whatever ended it. Any thread. Without this the list outlived the rockets of a mission
void ended(uint32_t rocket);
// the Missile shots in flight as data (M3): the one list of the map symbol, the AA choice and Lua. look / icon: missile_icons.h (0 / -1 = none)
// side = Actor+54h (0 Allied, 1 Axis, 2 Neutral); fx, fz = world forward horizontal components for minimap heading
struct ShotView { double id; int32_t owner, target, side; float x, y, z, fx, fz; int32_t vehicleClass, look, icon; };
int missilesInFlight(ShotView* out, int max);
// Ultra.GetMissilesInFlight([party [, own]]): a list like recon.kamikaze for the scripts (Lua function; registered by luab::Add in msl_step.cpp)
int luaMissilesInFlight(ultra::lua::State* L);
// Ultra.ShotPosition(id) -> x, y, z (nothing when gone); Ultra.ShotKill(id) -> true when it ended it: what GetPosition / Kill do with a shot entry (smartweapons.lua)
int luaShotPosition(ultra::lua::State* L);
int luaShotKill(ultra::lua::State* L);
}  // namespace weapons::missile
