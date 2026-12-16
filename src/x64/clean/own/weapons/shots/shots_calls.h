// shots_calls.h - addresses of the game that bullets, bombs, torpedoes and the weapons of planes need.
#pragma once
#include "../guns/guns_calls.h"

namespace weapons::shots::calls {
using game::u32;
// places
constexpr u32 kForgetWorld = game::exe::fn::entity::forgetWorld;                                    // (entity): its world place and that of its parts is out of date
constexpr u32 kMakeSquare = game::exe::fn::math::makeSquare;                                     // (matrix): axes at right angles again, forward kept
constexpr u32 kShowNode = game::exe::fn::node::setVisibility;                                       // (node, how much, ?)
// effects
constexpr u32 kCreateEffect = game::exe::fn::effect::startAtPlace, kPlaceEffect = game::exe::fn::shot::touchWater, kTurnEffect = game::exe::fn::shot::splash, kStopEffect = game::exe::fn::effect::stop, kStopEffectParts = game::exe::fn::pointEffect::stopAllParts;
// steps
constexpr u32 kRunSteps = game::exe::fn::shot::runSteps, kLaunchMatrix = game::exe::fn::shot::launchMatrix;
// planes
constexpr u32 kCarriesTorpedo = game::exe::fn::armedPlane::carriesTorpedo, kCarriesDepthCharge = game::exe::fn::armedPlane::carriesDepthCharge, kCarriesRocket = game::exe::fn::armedPlane::carriesRocket, kCarriesMen = game::exe::fn::armedPlane::carriesMen, kCarriesPilotBomb = game::exe::fn::armedPlane::carriesPilotedBomb;
constexpr u32 kCarriesBombs = game::exe::fn::armedPlane::carriesBombs, kCarriesDrivenRockets = game::exe::fn::armedPlane::carriesDrivenRockets;
constexpr u32 kGroundHeight = game::exe::fn::plane::groundHeight, kFiringPlanes = game::exe::fn::plane::firingPlanes, kRetarget = game::exe::fn::camera::retarget, kInput = game::exe::fn::input::get, kTuning = game::exe::fn::settings::tuning, kAccuracyOf = game::exe::fn::settings::accuracyOf;
// observers
constexpr u32 kStopWatching = game::exe::fn::entity::watchEnds, kWatch = game::exe::fn::entity::watch;
// globals
constexpr u32 kGame = game::exe::var::theGame, kSeconds = game::exe::var::gameTime, kStepSeconds = game::exe::var::stepSeconds, kStep = game::exe::var::stepNumber, kPictureParity = game::exe::var::pictureParity, kReleaseSpeed = game::exe::var::releaseSpeed, kNowhere = game::exe::var::nowhere;
constexpr u32 kFiringPlaneList = game::exe::var::firingPlaneList, kAnyHoming = game::exe::var::anyHoming, kTorpedoSkills = game::exe::var::skills::torpedo, kView = game::exe::var::view;
}  // namespace weapons::shots::calls
