// missile_flight.h - Missile shots in flight (MISSILE_GROUPS_5_6.md 8.2.2 M2): who fired them at what, and their guidance after every air step.
// A Missile shot is a Rocket object whose class has the shot kind Missile (missile_kind.h); its vehicle (SmartMissile key) is its class's
// KamikazePlaneClass. Its guidance is missile_host.h: the law of the Lua missiles (src/shared/msl_step.h), on the shot.
#pragma once
#include <cstdint>

namespace ultra::lua { struct State; }
namespace weapons::missile {
// gun fire (gun_fire.h createShot), a plane's rack (racks.cpp): a shot of a Missile class has left its launcher. flight = the shot's Flight part
// (the rocket + 310h), owner / target = numbers of the units (Actor+174h, their key in Lua's thisTable); target 0 = none.
// Any thread: it only leaves the launch in the inbox (shot_inbox.h); the fixed step's thread enters it in the list.
// outOfRange: the local player's own shot that missile_reach.h says cannot reach its target: "OUT OF RANGE" on the HUD, the shot still flies.
void launched(uint32_t flight, int32_t ownerNumber, int32_t targetNumber, bool outOfRange = false);
// the rocket's air step (rocket_step.cpp, on a FrameJobPool worker), after the game's motor and homing: a Missile shot asks for one tick
// of its guidance; the fixed step's thread runs it after all job waves (FixedStepCallbackList 874DE0). Never Lua here.
void afterAirStep(uint32_t rocket, float seconds);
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
