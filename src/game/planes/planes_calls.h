// planes_calls.h - addresses of the game that the code of the planes needs. With the rows tables of this folder the only place with addresses.
#pragma once
#include "../shared/game.h"

namespace game::planes::calls {
// objects of the world
constexpr u32 kRefreshWorld = 0x414DB0, kInvertPose = 0xB63D50, kWatch = 0x694A60, kStopWatching = 0x6952A0, kKill = 0x926D90, kGetHealth = 0x923BE0;
constexpr u32 kSetRole = 0x927D20, kShareRoles = 0x927E50, kIsLocalPlayerRole = 0x927F30, kIsComputerPlayer = 0x927F10, kIsOutsideMap = 0x71C4F0;
constexpr u32 kRestoreHealth = 0x878340, kApplyHit = 0x8777D0, kHitBy = 0x4704E0, kUnitLost = 0x959450, kSetSkill = 0x9565A0;
constexpr u32 kShowNode = 0xB6DA70, kEnableNode = 0x922F30, kDisableNode = 0x922F80, kUpdateHud = 0x779C60, kShowHitDirection = 0x64B170, kAddDevices = 0x95A880, kLoadoutOf = 0x9552E0;
constexpr u32 kPointEffect = 0x84B6F0, kAttachCockpit = 0xB3C650, kWaterHeight = 0x78CF20, kLandHeight = 0x87FA50, kPropertyOfUnit = 0x779BB0;
// messages
constexpr u32 kBeginMessage = 0x75B430, kRouteMessage = 0x77C2A0, kBroadcast = 0x77C7B0, kSendBySecondWay = 0x770AF0;
constexpr u32 kStateMessage = 0xD03504, kLeaveMessage = 0xD02CE0, kLeaderMessage = 0xD02E5C, kTimeMessage = 0xD02E48, kSharesMessage = 0xD02E20;
// planes
constexpr u32 kGearAtOnce = 0x7B8860, kRoundControls = 0x7BB6E0, kCanDrop = 0x7B9140, kHitPilot = 0x999AA0, kElevator = 0x951F40, kRoundsIn = 0x6E3500, kBombLoad = 0x7C0F40;
constexpr u32 kStepEffects = 0x7EB380, kEffectsOfState = 0x7EB270, kAchievement = 0x90F6C0, kTuning = 0x42E740, kCoreLaw = 0x7DB680, kIsParkBomber = 0x47B850;
constexpr u32 kAddSampleToHistory = 0x7BE9B0, kPlaceInParent = 0x924610, kForgetTarget = 0x7E2070, kRunCollisions = 0x84BF00;
// squadrons
constexpr u32 kNumberPlanes = 0x7ED260, kOrderNow = 0x71BE40, kOrderedTarget = 0x71EB60, kTargetUnit = 0x521EA0, kPathOfOrder = 0x71BFF0, kPathEnd = 0x7B1350, kAmmunition = 0x7EDAD0;
constexpr u32 kAirBaseOf = 0x6BCD20, kReadyPlane = 0x6CF190, kPushNumber = 0xB664B0, kPushYesNo = 0xB66450;
constexpr u32 kMayFollow = 0x779D50;
// tools
constexpr u32 kRandom = 0xBD2F10, kRandomDirection = 0x439950;
// tables of functions
constexpr u32 kDynamicsTable = 0xD06844, kControllerTable = 0xD06848;
// orders (objects without data; their address tells them apart)
constexpr u32 kOrderLeave = 0xE08F90, kOrderMoveTo = 0xE08F78, kOrderMoveOnPath = 0xE08F80, kOrderAttackMove = 0xE08F68;                              // ? names
// globals
constexpr u32 kGame = 0xE188A8, kStepParity = 0xF876B8, kWatchedSquadron = 0xE188D8, kCockpitHolder = 0xF8D39C, kShortestWreck = 0xE18714, kLongestWreck = 0xE18718;
// numbers of the flight model that the game reads from its Lua tables (PlaneGlobals)
constexpr u32 kGainSquare = 0xF872FC, kGainLinear = 0xF87300, kGainConstant = 0xF87304, kResponsePower = 0xF87308, kStallFrom = 0xF8730C, kStallTo = 0xF87310, kSteepFrom = 0xF87314, kSteepTo = 0xF87318;
constexpr u32 kAuthorityFrom = 0xF8731C, kAuthorityTo = 0xF87320, kResponseFrom = 0xF87324, kResponseTo = 0xF87328, kTumbleLeast = 0xF87330, kTumbleMost = 0xF87334;
constexpr u32 kWreckSpin = 0xF87338, kWreckRollEnd = 0xF8733C, kWreckRollLeft = 0xF87340;
constexpr u32 kWreckStallA = 0xF8734C, kWreckStallSecondsA = 0xF87350, kWreckSteepFromA = 0xF87354, kWreckSteepToA = 0xF87358;
constexpr u32 kWreckStallB = 0xF8735C, kWreckStallSecondsB = 0xF87360, kWreckSteepFromB = 0xF87364, kWreckSteepToB = 0xF87368;
constexpr u32 kGroundPush = 0xF87384, kTaxiFrom = 0xF87388, kTaxiTo = 0xF8738C, kTaxiTurn = 0xF87390, kWaterYaw = 0xF873A4, kWaterFast = 0xF873A8, kWaterSlow = 0xF873AC, kWaterYawShare = 0xF873B0;
constexpr u32 kWaterUpFrom = 0xF873CC, kWaterUpTo = 0xF873D0, kDragTo = 0xF873F0, kDragFrom = 0xF873F4, kDragSpeed = 0xF873F8, kDiveThrust = 0xF87404, kDiveFrom = 0xF87408, kDiveTo = 0xF8740C;
constexpr u32 kTurboThrust = 0xF87410, kLiftSpeed = 0xF8732C, kWeight = 0xF873FC;
}  // namespace game::planes::calls
namespace game::planes::calls {
constexpr u32 kChainAppend = 0x484540, kChainErase = 0x4837D0, kEnterWorld = 0x928560, kLeaveWorld = 0x928570;
constexpr u32 kChooseAttack = 0x7EEC50, kIssueOrder = 0x71ECF0, kFreeSlotOf = 0x6C65B0, kReturnSlots = 0x6C5950, kAddStock = 0x6CA770;
constexpr u32 kPushReadyPlane = 0x6CC760, kPushReadyAlone = 0x6CC7B0, kTellObserversOfHome = 0x696350;
constexpr u32 kCompareNames = 0x438E10, kRelationOf = 0x803510, kIsSurfaceTarget = 0x922DD0, kIsFlyingTarget = 0x922B10, kTurnsWell = 0x47B880, kAirBaseFor = 0x6BF050;
constexpr u32 kHasBombs = 0x7ED7E0, kHasTorpedoes = 0x7ED8D0;
// callees that this folder replaces, too; called through the table, so that each switch works alone
constexpr u32 kStowPlane = 0x7C2130, kFliesOrStands = 0x7B8BD0, kReEquip = 0x7BCB30, kSetRoundsToDrop = 0x7BCBE0, kDroppableRounds = 0x7C1F60, kArmedShare = 0x7EE7F0, kAskForLeader = 0x7EEE50;
constexpr u32 kTargetIsHome = 0x7EEE20, kStowAll = 0x7ED6E0, kSendNext = 0x7EF010, kRemoveStowed = 0x7EE620, kSetState = 0x7C1430, kStateChanged = 0x7C11E0, kSyncElevator = 0x7BC550;
constexpr u32 kSetCommandTime = 0x7BB170, kHideModel = 0x7BAC80, kAddShare = 0x7B8140, kLandHeightAt = 0x7BA340, kRecordOf = 0x7C2810, kRemovePlane = 0x7F3970, kTearDown = 0x7D8180;
constexpr u32 kToWorldVelocity = 0x7D9C80, kForwardSpeed = 0x7D99C0, kAuthority = 0x7D9A70, kModeFactors = 0x7DA380, kUpdateSpeed = 0x7D8020, kUpdateForward = 0x7D80C0, kRefreshLocal = 0x7D9C10;
constexpr u32 kResponse = 0x7D92B0, kDrag = 0x7D9140, kPushAt = 0x7DAFD0, kFreeFlight = 0x7DC830, kHoldDirection = 0x7D83D0, kTrialFlight = 0x7D9360, kIntegrate = 0x7D8470, kBeginStep = 0x7D7C00;
constexpr u32 kStopEngine = 0x7DE5E0, kResetEngines = 0x7DE630, kStopLoops = 0x7DDEA0;
}  // namespace game::planes::calls
namespace game::planes::calls {
constexpr u32 kLevelSpeed = 0x7C47F0;
constexpr u32 kHudHolder = 0xE198C4, kRefreshNode = 0x955970, kIsViewed = 0x4BFED0, kPeersOfGame = 0x1EF0, kBodyOf = 0xC32490, kAddToHistory = 0x7BE9B0;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // carriers and airfields
constexpr u32 kEnterLock = 0xCE2218, kLeaveLock = 0xCE2210;                  // pointers to the functions of Windows
constexpr u32 kSlotMessage = 0x6BD520, kStockMessage = 0x6BD9E0, kWarnOfStock = 0x984EB0, kWarnings = 0xF8A0C4;
constexpr u32 kQueueMessageTable = 0xCF85F0, kOrderMessageTable = 0xCF64C4, kOrdersMessageTable = 0xCF8660, kHolderTable = 0xCF86A4;
constexpr u32 kFillSlot = 0x6C0F00, kFreeSlot = 0x6C7210, kStartSlot = 0x6C7490, kRemoveStock = 0x6C7B10, kSlotCommand = 0x6CCDA0, kClassOfNumber = 0x7B8A80, kPlanesUnderWay = 0x7EE5C0;
constexpr u32 kStockOf = 0x6BF230, kStockOfKind = 0x6BF100, kPublishSlot = 0x6BF150, kConsumeStock = 0x6C7D10, kAssignToSlot = 0x6C56D0, kStepSlot = 0x6C0510, kCommitted = 0x6BD3F0;
constexpr u32 kTellQueued = 0x6BC8E0, kQueueSlot = 0x6CA640, kDropWatched = 0x6C4A70, kAllFlyOrStand = 0x7ED740, kForgetLanding = 0x6BF7F0, kEraseLandings = 0x6C7540, kRetire = 0x6C7680;
constexpr u32 kJoinLanding = 0x6C0B50, kRequestState = 0x7C1570, kFindLanding = 0x6BD080, kCircleRadius = 0x6C3E50, kPlaneCircle = 0x7C6760, kCirclePoint = 0x6C5380, kOverRunway = 0x6C3B10, kIsOnCircle = 0x6C5C40, kNearApproach = 0x6C5E20;
constexpr u32 kPlaceInQueue = 0x6BEF70, kIsQueued = 0x6BF060, kFromTouchdown = 0x6BCC90, kIsFar = 0x6C46B0, kIsReady = 0x6BED60, kRecordState = 0x6C6020, kLandingStep = 0x6CC9F0;
constexpr u32 kTouchdown = 0x6BC960, kFollowOwner = 0x6BEE40, kMakeHolder = 0x6C0750, kUnlinkHolder = 0x6BF880;
constexpr u32 kAccepts = 0x6C5640, kNotRefused = 0x6C4790, kTargetPlace = 0x6F7DD0, kFindProperty = 0x8F2260, kNeedClass = 0x95BA60, kAddHiddenStock = 0x46BE90;
constexpr u32 kHolders = 0xE19948, kZeroVector = 0xF87574, kHiddenStock = 0xE18680, kNameParty = 0xCE5804, kNameType = 0xCE4780, kNameTraffic = 0xCE5890;
constexpr u32 kLowNumbers = 0xF89A0C, kHighNumbers = 0xF89A60;               // the tables that find an object by its number
}  // namespace game::planes::calls
