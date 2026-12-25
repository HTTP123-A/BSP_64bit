// avoid_settings.h - the game's settings for keeping off other ships.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
struct AvoidSettings {                                                       // the settings' block of the ship AI's avoidance (+180h)
    float unknown00[5];
    float obstacleMemorySeconds;                                             // an obstacle that cuts a sector is kept at least this long (+1)
    float friendGap, friendSpeedScale;                                       // a friend is a neighbour within the half widths + max(gap, both top speeds x scale)
    float shortestTime, timeScale;
    float leadSeconds;                                                       // the box of a neighbour lies so far ahead of it
    float roomScale, smallestSize, sizeScale, speedScale, driveScale, turnScale, mostSlowdown;
    float beyondGoal, sideRoom;                                              // metres: a neighbour so far behind the goal, or so far aside, needs no agreement
    float closingBias;
    float turnLookSeconds;                                                   // between two looks at the turn ahead
    float sectorSlack;                                                       // added to a sector's angle while it is blocked
    float unknown5C[6];
    struct Between { float least, most; } goalLook, depthLook, layerChoice;  // seconds between two looks at the water at the goal and ahead, and between two choices of the layer
    float unknown8C[2];
    float bigTurnBack, bigTurn;                                              // ? radians: a larger turn ends the straight run; the first one while it moves against its gear
};
static_assert(offsetof(AvoidSettings, obstacleMemorySeconds) == 0x14 && offsetof(AvoidSettings, leadSeconds) == 0x28 && offsetof(AvoidSettings, mostSlowdown) == 0x44 && offsetof(AvoidSettings, turnLookSeconds) == 0x54 && offsetof(AvoidSettings, sectorSlack) == 0x58 && offsetof(AvoidSettings, goalLook) == 0x74 && offsetof(AvoidSettings, bigTurn) == 0x98);
struct SettingsView {
    u8 unknown000[4];
    u8 avoidFriends;
    u8 unknown005[0x17B];
    AvoidSettings avoid;
};
static_assert(offsetof(SettingsView, avoid) == 0x180);
inline const SettingsView& avoidanceRules() { return *callVia<const SettingsView*>(k3_00424C40, ::game::exe::fn::settings::get, 0); }
inline const AvoidSettings& avoidSettings() { return avoidanceRules().avoid; }
}  // namespace game::ai
