// planners.h - the planners of a party and the object that owns them.
#pragma once
#include "commands.h"

namespace game::ai {
Planner* newPlanner(PlannerSlot slot, PartyBrain* brain);
void claimGroup(Planner* planner, Group* group);
bool owns(const Planner* planner, const Group* group);
void thinkWithin(s32 party, float seconds);
void releaseGroup(Planner* planner, Group* group);
}  // namespace game::ai
