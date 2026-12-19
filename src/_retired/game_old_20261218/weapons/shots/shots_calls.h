// shots_calls.h - addresses of the game that bullets, bombs, torpedoes and the weapons of planes need.
#pragma once
#include "../guns/guns_calls.h"

namespace weapons::shots::calls {
using game::u32;
// places
constexpr u32 kForgetWorld = 0x42ED50;                                    // (entity): its world place and that of its parts is out of date
constexpr u32 kMakeSquare = 0x85DC80;                                     // (matrix): axes at right angles again, forward kept
constexpr u32 kShowNode = 0xB6DA70;                                       // (node, how much, ?)
// effects
constexpr u32 kCreateEffect = 0x8685E0, kPlaceEffect = 0x4842C0, kTurnEffect = 0x53D9C0, kStopEffect = 0x866B70, kStopEffectParts = 0x867B10;
// steps
constexpr u32 kRunSteps = 0x8746A0, kLaunchMatrix = 0x6E0EA0;
// planes
constexpr u32 kCarriesTorpedo = 0x7B93F0, kCarriesDepthCharge = 0x7B94F0, kCarriesRocket = 0x7B9400, kCarriesMen = 0x7B9500, kCarriesPilotBomb = 0x7B93E0;
constexpr u32 kCarriesBombs = 0x7B9320, kCarriesDrivenRockets = 0x7B9480;
constexpr u32 kGroundHeight = 0x7BA340, kFiringPlanes = 0x7C2EC0, kRetarget = 0x42C1B0, kInput = 0x4BEC00, kTuning = 0x42E740, kAccuracyOf = 0x838530;
// observers
constexpr u32 kStopWatching = 0x6952A0, kWatch = 0x694A60;
// globals
constexpr u32 kGame = 0xE188A8, kSeconds = 0xF876A4, kStepSeconds = 0xF876AC, kStep = 0xF876B0, kPictureParity = 0xF876B8, kReleaseSpeed = 0xE08E54, kNowhere = 0xF87574;
constexpr u32 kFiringPlaneList = 0xF87278, kAnyHoming = 0xF874FD, kTorpedoSkills = 0xE1998C, kView = 0xE198C4;
}  // namespace weapons::shots::calls
