// guns_calls.h - addresses of the game that the guns of a unit need: functions they call, globals they read.
#pragma once
#include "../../shared/containers.h"

namespace weapons::guns::calls {
using game::u32;
// places
constexpr u32 kRefreshWorld = 0x414DB0, kInvert = 0xB63D50, kRefreshNode = 0xB6DB70;
constexpr u32 kSetNodeFlags = 0x475E60, kClearNodeFlags = 0x728340;       // (node, flags): the node and everything below it
// one gun
constexpr u32 kSetUpGun = 0x72E6D0, kOrderAngles = 0x85ABA0, kTurnModel = 0x859550, kIsLocalPlayer = 0x927F30;
constexpr u32 kForgetTarget = 0x728000, kSetReload = 0x72CF00, kRearmBarrel = 0x72D520;
constexpr u32 kStopEffect = 0x867B10, kStopLoopedEffect = 0x731EF0, kDeviceIsActive = 0x440F50;
// guns of a unit
constexpr u32 kRemoveGun = 0x956BA0, kLoadedTubes = 0x810E90, kExpectedDamage = 0x95EB40, kFindAmongNeighbours = 0x7E2090;
constexpr u32 kRandomBetween = 0xBD2F10;
// basics of a mount
constexpr u32 kMountTable = 0xD08BB0, kEndCounted = 0xBD30F0;
// globals
constexpr u32 kSettings = 0x424C40;                                       // a function
constexpr u32 kGameTime = 0xF876A8;
constexpr u32 kArtillery = 0xE0A4F8, kAntiAir = 0xE0A510, kTorpedoes = 0xE0A520, kDepthCharges = 0xE0A528;                  // lists of categories, kNoCategory at the end
}  // namespace weapons::guns::calls
