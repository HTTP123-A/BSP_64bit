// missile_inbox.h - the one inbox between the rocket threads and the Lua thread (shot_inbox.h). missile_inbox.cpp owns it and the two
// entry points the rocket threads call (launched, afterAirStep, declared in missile_flight.h); missile_flight.cpp drains it on the fixed step.
#pragma once
#include "../../shared/limits.h"
#include "shot_inbox.h"

namespace weapons::missile {
using MissileInbox = ShotInbox<::game::limits::kMissilesInFlight>;
MissileInbox& missileInbox();
extern std::atomic<void (*)(uint32_t rocket)> endedInList;                  // the list's part of ended() (missile_flight.cpp sets it: this file links without it)
}  // namespace weapons::missile
