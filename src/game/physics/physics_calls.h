// physics_calls.h - addresses of the engine that the C++ still calls or reads.
#pragma once
#include "../shared/game.h"

namespace game::physics::calls {
constexpr u32 kEngine = 0x109E9FC;                                        // pointer to the Engine
constexpr u32 kMoveSpeeds = 0xC41550;                                     // esi = world, step: gravity, forces, damping
constexpr u32 kMovePlaces = 0xC5B1B0;                                     // ebx = world, step: pose from the speeds, falling asleep
constexpr u32 kBallTable = 0xD7A058, kBrickTable = 0xD7A0C8, kCylinderTable = 0xD7A098, kHullTable = 0xD7A0AC, kTerrainTable = 0xD7A194;
constexpr u32 kBroadPhaseTable = 0xD7A160;
constexpr u32 kConvexTestInUse = 0x109E9F4, kConvexTest = 0x109EA48;
constexpr u32 kBallRay = 0xE174EC, kBrickRay = 0xE174E8, kConvexRay = 0xE17448;                                                                                // objects whose function 0 finds where a line enters a shape
constexpr u32 kBattle = 0xE188A8;                                         // pointer to the battle; its physics world at 18h
constexpr u32 kUpdatePlace = 0xB6DB70;                                    // a drawn part: its matrix in the world
constexpr int kBoxOfPart = 0x4C / 4;                                      // function of its table: Box* (Box* room)
}  // namespace game::physics::calls
