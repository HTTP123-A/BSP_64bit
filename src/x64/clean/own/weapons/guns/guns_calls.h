// guns_calls.h - addresses of the game that the guns of a unit need: functions they call, globals they read.
#pragma once
#include "../../shared/containers.h"
#include "../../exe/addresses.h"

namespace weapons::guns::calls {
using game::u32;
namespace fn = game::exe::fn; namespace var = game::exe::var;              // names from src/game/exe/exe.tsv
// places
constexpr u32 kRefreshWorld = fn::entity::refreshWorld, kInvert = fn::math::invertAffine, kRefreshNode = fn::node::refreshWorld;
constexpr u32 kSetNodeFlags = fn::node::setFlags, kClearNodeFlags = fn::node::clearFlags;   // (node, flags): the node and everything below it
// one gun
constexpr u32 kSetUpGun = fn::gun::setUp, kOrderAngles = fn::turningGun::orderAngles, kTurnModel = fn::turningGun::turnModel, kIsLocalPlayer = fn::unit::isLocalPlayersRole;
constexpr u32 kForgetTarget = fn::gun::forgetTarget, kSetReload = fn::gun::setReload, kRearmBarrel = fn::gun::rearmBarrel;
constexpr u32 kStopEffect = fn::pointEffect::stopAllParts, kStopLoopedEffect = fn::gun::stopLoopedEffect, kDeviceIsActive = fn::device::isActive;
constexpr u32 kCutSector = fn::mount::cutSector;
// guns of a unit
constexpr u32 kRemoveGun = fn::unit::removeGun, kLoadedTubes = fn::unit::loadedTubes, kExpectedDamage = fn::unit::expectedDamage, kFindAmongNeighbours = fn::plane::findTarget;
constexpr u32 kRandomBetween = fn::random::between;
// basics of a mount
constexpr u32 kMountTable = game::exe::vtable::Mount, kEndCounted = fn::counted::end;
// globals
constexpr u32 kSettings = fn::settings::get;                              // a function
constexpr u32 kGameTime = var::clockA8;                                 // not var::gameTime (0xF876A4): what the exe reads here
constexpr u32 kArtillery = var::categories::artillery, kAntiAir = var::categories::antiAir, kTorpedoes = var::categories::torpedoes, kDepthCharges = var::categories::depthCharges;   // lists of categories, kNoCategory at the end
}  // namespace weapons::guns::calls
