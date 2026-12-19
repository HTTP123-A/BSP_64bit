// judgement.h - small questions the commander asks about units and places: what is it worth, how dangerous is it there, may it be sent.
#pragma once
#include "ai_calls.h"

namespace game::ai {
bool isMobile(const Unit* unit);                                             // ship, plane or squadron: can be led
bool isBuilding(const Unit* unit);                                           // a target that cannot move
bool isAircraft(const Unit* unit);
bool isShip(const Unit* unit);
s32 partyOf(const Unit* unit);                                               // 0 .. 7, 4 = the computer's units on the player's enemy side, -1 = nobody
s32 unitCount(const Unit* unit);                                             // planes of a squadron
float classWeight(s32 classId);
float weightOf(const Unit* unit);
float leaderWeight(const Unit* unit);                                        // who leads a group
float horizontalLength(const Vec3* way);
float dangerAt(const Vec3& place, s32 side);                                 // from the units of that side
float netDangerAt(const Vec3& place, s32 side);                              // minus the danger from the other side
bool sendHomeWhenEmpty(Squadron* squadron);                                  // true = it goes
void sendTo(Unit* unit, const Vec3* place);
float pairBonus(const VehicleClass* a, const VehicleClass* b);               // from the script: these two go well together
float powerupGain(const Unit* unit, const PowerupClass* powerup);
float powerupGainOfParty(s32 party, const PowerupClass* powerup);
float powerupGainOfSide(s32 side, const PowerupClass* powerup);
}  // namespace game::ai
