// unit_calls.h - every address of the game that this folder uses, besides the tables of what it replaces. A line goes away when its function gets its own C++.
#pragma once
#include "../shared/game.h"

namespace units::calls {
using game::u32;
constexpr u32 kGame = 0xE188A8, kHud = 0xE198C4, kWarnings = 0xF8A0C4, kTime = 0xF876A4, kHalfStep = 0xF876B8;                          // the first three: pointers
constexpr u32 kNew = 0xBF55BE;                                            // cdecl (bytes)
constexpr u32 kFindProperty = 0x8F2260;
// ---- things in the world
constexpr u32 kRefreshPose = 0x414DB0, kLeaveWorld = 0x926D90, kGroundHeight = 0x903860, kOwner = 0x923810;
constexpr u32 kActivate = 0x77F0E0, kInitializeScene = 0x955420, kTickableDestroyed = 0x878990, kSceneHandleGone = 0x951FB0, kScriptKilled = 0x77D270;
constexpr u32 kHealth = 0x923BE0, kUnitDestroyed = 0x959450, kGameMode = 0x4BCA50;
// ---- classes
constexpr u32 kClassByNumber = 0x964790, kDeviceClassByNumber = 0x443490, kLoadoutAt = 0x954DF0;
// ---- effects and sounds
constexpr u32 kEffectAtPlace = 0x8685E0, kEffectOnNode = 0x8687C0, kStopEffect = 0x867B10;
// ---- bombs and shots
constexpr u32 kFallOn = 0x6E1510, kRoundsLeft = 0x6E3500, kHullDamage = 0x470510, kWorstPart = 0x4706D0;
// ---- paratroopers
constexpr u32 kParatrooper = 0x7AB8C0, kLeaveGarrison = 0x6F34B0;
constexpr u32 kZones = 0x4218E0, kZonesOfLayer = 0x4120D0, kNearestBoundary = 0x41B840;
// ---- vehicles, convoys, buildings
constexpr u32 kLandVehicle = 0x74DCC0, kPlaceConvoy = 0x742400, kGunners = 0x864580;
constexpr u32 kHasFailedPart = 0x6F4A00;                                  // of a headquarters: one of its buildings of this kind is broken
// ---- roles
constexpr u32 kReassignRoles = 0x927E50, kSetRole = 0x9281C0, kShownUnit = 0x77EDF0;
// ---- the player and his screen
constexpr u32 kPlayersUnit = 0x4B4B00, kTakeUnit = 0x4C0890, kShowLimbo = 0x565FB0, kIsScreen8C = 0x68A120, kAskForScreen = 0x4CC460;
constexpr u32 kCountLoss = 0x9813A0, kCountKill = 0x91BDA0;
// ---- power-ups
constexpr u32 kPowerUpOn = 0xE0C978;                                      // a byte: the mission uses power-ups
constexpr u32 kEndModifiers = 0x8E6230, kRebuildPowerUpLists = 0x61B0F0, kGrantPowerUp = 0x8ED4B0, kIsForUnit = 0x8E4680, kLoadPlaneClasses = 0x8E34F0;
constexpr u32 kMakePowerUpMessage = 0x8E6E00, kSendToAll = 0x76A9F0;
// ---- support points, supply
constexpr u32 kHighestPoints = 0x942130, kPointsOfRequest = 0x946870, kIsLeader = 0x7B8AD0, kSpawnManager = 0xF89B3C;
// ---- things that only show an effect, and other small things of a mission
constexpr u32 kActivateEntity = 0x9277E0, kEndEntity = 0x9287B0, kConstructEntity = 0x928630, kEffectByName = 0x870CD0, kEffectOnMatrix = 0x868420;
constexpr u32 kMarkTables[] = {0xCE8550, 0xCE8534, 0xCE852C, 0xCE8528}, kEffectTables[] = {0xCE8BD0, 0xCE8BB4, 0xCE8BAC, 0xCE8BA8};
constexpr u32 kNumberForName = 0x6AF3D0;
constexpr u32 kSkillOfCrew = 0x6E6210, kRelationColours = 0xE0B090, kDefaultColour = 0xF874CC;
constexpr u32 kEndScene = 0x4D7970, kAskForState = 0x4D7920, kProfiles = 0x425C20, kForgetCheckpoint = 0x437C70, kLeavePause = 0x5FD440;
// ---- soldiers
constexpr u32 kSoldierTables[] = {0xCE7008, 0xCE6FEC, 0xCE6FE4}, kSoldierClassTable = 0xCE7150, kNamedClassTable = 0xCE660C;
constexpr u32 kSoldierClasses = 0x4B1330, kSoldierClassPlace = 0x4B0CB0, kSoldierClass = 0x4B12A0, kSoldierBase = 0x489F30, kSetClassOfEntity = 0x47B9E0;
constexpr u32 kGlobalsOf = 0xB67980, kValueAtName = 0xB67800, kValueAtString = 0xB68100, kValueAtIndex = 0xB677E0, kValueEnd = 0xB67700;
constexpr u32 kSoldierClassName = 0xCE7164;
// ---- events of the scripts
constexpr u32 kCallScript = 0x887E50, kWatch = 0x694A60, kForget = 0x6952A0, kEndWatcher = 0x695870, kEventTable = 0xD046AC, kWatcherTable = 0xCF8900;
// ---- messages
constexpr u32 kBeginMessage = 0x75B430, kSendMessage = 0x77C2A0;
constexpr u32 kBeginFailure = 0x953DA0, kEndFailure = 0x953EA0, kHasFailure = 0x953E60;
}  // namespace units::calls
