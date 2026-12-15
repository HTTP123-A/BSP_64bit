// ship_functions.h - our own C++ for functions of the game that other ship files call directly, without going through the address of the game.
// Each one still has its row in its file's table, so the translated code of the game reaches it there.
#pragma once
#include "ship_types.h"

namespace ships {
namespace failures {                                                         // failures.cpp: "EngineJam", "SteeringJam", "Explosion", "Periscope" of every ship
bool start(Ship* ship, const String* name, const void* arguments);           // 0x8132C0
bool get(const Ship* ship, const String* name, u32 value, u8* answer);       // 0x8135C0
bool isOver(Ship* ship, const String* name, u32 value);                      // 0x813660
void startFromMessage(Ship* ship, const Message* note);                      // 0x8198A0
void endFromMessage(Ship* ship, const Message* note);                        // 0x8137B0
}  // namespace failures
void resetCondition(Ship* ship);                                             // damage.cpp, 0x80E410: whole health, engine and rudder
float yawRateOf(const BuildingClass* kind, float rudder, float speed, float factor);                   // turning.cpp, 0x82ECB0: radians per second
}  // namespace ships
