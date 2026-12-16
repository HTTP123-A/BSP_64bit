// physics_calls.h - addresses of the engine that the C++ still calls or reads.
#pragma once
#include "../exe/addresses.h"
#include "../shared/game.h"

namespace game::physics::calls {
constexpr u32 kEngine = ::game::exe::var::physics::engine;                                        // pointer to the Engine
constexpr u32 kMoveSpeeds = ::game::exe::fn::physics::moveSpeeds;                                     // esi = world, step: gravity, forces, damping
constexpr u32 kMovePlaces = ::game::exe::fn::physics::movePlaces;                                     // ebx = world, step: pose from the speeds, falling asleep
constexpr u32 kBallTable = ::game::exe::vtable::Ball, kBrickTable = ::game::exe::vtable::Brick, kCylinderTable = ::game::exe::vtable::Cylinder, kHullTable = ::game::exe::vtable::Hull, kTerrainTable = ::game::exe::vtable::Terrain;
constexpr u32 kBroadPhaseTable = ::game::exe::vtable::BroadPhase;
constexpr u32 kConvexTestInUse = ::game::exe::var::physics::convexTestInUse, kConvexTest = ::game::exe::var::physics::convexTest;
constexpr u32 kBallRay = ::game::exe::var::physics::ballRay, kBrickRay = ::game::exe::var::physics::brickRay, kConvexRay = ::game::exe::var::physics::convexRay;                                                                                // objects whose function 0 finds where a line enters a shape
constexpr u32 kBattle = ::game::exe::var::theGame;                                         // pointer to the battle; its physics world at 18h
constexpr u32 kUpdatePlace = ::game::exe::fn::node::refreshWorld;                                    // a drawn part: its matrix in the world
constexpr int kBoxOfPart = 0x4C / 4;                                      // function of its table: Box* (Box* room)
}  // namespace game::physics::calls
