// rocket_object.h - the game's rocket object as the Missile code reads it (0x498 bytes): its side, its Flight part (+310h) and whether its
// motor burns. One definition for missile_flight.cpp (the Lua thread) and missile_inbox.cpp (the rocket threads).
#pragma once
#include <cstddef>
#include <cstdint>
#include "../../shared/game.h"
#include "../shots/shots_types.h"

namespace weapons::missile {
struct Rocket { uint8_t unknown000[0x54]; int32_t side; uint8_t unknown058[0x310 - 0x58]; weapons::shots::Flight flight; uint8_t unknown3E4[0x494 - 0x3E4]; uint8_t ignited; uint8_t unknown495[3]; };
static_assert(offsetof(Rocket, side) == 0x54 && offsetof(Rocket, flight) == 0x310 && offsetof(Rocket, ignited) == 0x494 && sizeof(Rocket) == 0x498);
}  // namespace weapons::missile
