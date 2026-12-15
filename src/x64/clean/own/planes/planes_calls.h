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
constexpr u32 kSea = 0x19F0, kScoring = 0x21A0;                              // the game holds them: objects of kWaterHeight and kAchievement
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
namespace game::planes::calls {                                              // steps of a plane between deck, air and water
constexpr u32 kLookForSite = 0x7C5AC0, kNearestSite = 0x6C0840, kSetSite = 0x7B8E80, kOverRunwayAt = 0x6BC530, kAcceptsPlane = 0x6C56B0, kAncestor = 0x923810, kForgetPose = 0x42ED50;
constexpr u32 kChangeParent = 0x7D9CE0, kResetMotion = 0x7DB2C0, kSetWire = 0x7DB630, kSetTumble = 0x7BA600, kStopMoving = 0x954580, kForesee = 0x6BCA80, kSetback = 0x6BA620;
constexpr u32 kAttachToSite = 0x7C71E0, kBeginFlying = 0x7C7110, kEnterShown = 0x7CC7A0, kEnterStowed = 0x7CC820, kEnterUnderPlayer = 0x7CB9E0, kFollowToGround = 0x7C7430, kLeaveParent = 0x7C6F50;
constexpr u32 kSetStateFreely = 0x7C78A0, kStartOnGround = 0x7CA3F0, kTouchDown = 0x7CB5F0, kOrderLanding = 0x7C3EA0, kReturnToStock = 0x7CC8B0, kTouchWater = 0x7CB7F0, kMayDive = 0x7C7600, kUpdateAngles = 0x7C18B0;
constexpr u32 kBeginFire = 0x7C74A0, kEndFire = 0x7C75A0, kFirstBomb = 0x7B9510, kHoldsBombBehindDoor = 0x7CD9A0, kWaitOfWingman = 0x7BCC20, kReleaseOrdnance = 0x7BBBA0, kImpact = 0x7BBA10, kSetLaunchDelay = 0x7B83F0;
constexpr u32 kIsOnGround = 0x42A7E0, kIsAttackOrder = 0x6BC030, kKindOfGame = 0x4BCA50, kReceiveAsUnit = 0x95ABE0, kUnitOfMessage = 0x7BA890, kGiveRoleBack = 0x77C470, kRebuildSightings = 0x8073C0;
constexpr u32 kStartTask = 0x99A4A0, kEndTasks = 0x99A600, kTargetOfUnit = 0x465080, kOrderSquadron = 0x77D600, kReturnPlane = 0x7F1CA0, kLeavesOnPurpose = 0x7EE2E0, kTellLeaving = 0x7EE410, kPlaneLeftMap = 0x7F31A0;
constexpr u32 kIsBeyondBorder = 0x59C9B0, kBorderZone = 0x489C40, kWarnOfBorder = 0x982120, kGroundBetween = 0x903BC0, kCreateEffect = 0x8685E0, kReleaseEffect = 0x440A30;
constexpr u32 kLuaTableOf = 0x927B40, kSetLuaNumber = 0xB67460, kEndLuaTable = 0xB67700, kAttachMessage = 0x762A60;
constexpr u32 kLandedMessage = 0xCECCB4, kOrderLand = 0xE08FA0, kNextStep = 0xE0B6CC;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // engines and moving parts
constexpr u32 kStopParticles = 0x867B10, kFindPart = 0x71AD50, kPlaceOfPart = 0xB6E0A0, kPoseOfPart = 0xB6DB60, kEffectOnPart = 0x8689C0, kEffectOnPartAt = 0x8687C0, kAppendEffect = 0x74D780;
constexpr u32 kSetEngineOnFire = 0x7E23E0, kStartLoops = 0x7EB160, kStartSound = 0x7EAE30, kStepActuator = 0x7DE1E0, kLeavePlaneLists = 0x74E610;
constexpr u32 kStepUnit = 0x956600, kStepDamageEffects = 0x7E27B0, kMovePartsOfModel = 0x7DE9A0, kShallOpenDoors = 0x1251940, kStepEngineEffects = 0x7C4DD0, kStepBowWave = 0x7C3700, kSphereInView = 0x7C1180, kViewOfCamera = 0xB70490;
constexpr u32 kReleaseUnitEffects = 0x95D400, kSteepestClimb = 0x7D98F0, kCircleOfLeader = 0x7DB4D0, kDeriveOfVehicle = 0x951F20, kComplain = 0x4254B0;
constexpr u32 kTextNoKamikazeBullet = 0xD05B08, kTextNoBombControl = 0xD05AE8, kTextNoDropAngle = 0xD05AD0;
constexpr u32 kReadUnitProperties = 0x95E5B0, kMakeUnitDevices = 0x951F80, kPaintNoseArt = 0x7C95A0, kEnlargeList = 0x5471B0;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // neighbours
constexpr u32 kScoreTarget = 0x7DEEC0, kRefreshNeighbours = 0x7E11D0, kWatchNeighbour = 0x7E0F20, kStopAllWatches = 0x695830;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // squadrons in the world
constexpr u32 kChooseFirstState = 0x7C6340, kMakePhysicsPose = 0xC336C0, kSetPhysicsPose = 0xC56CF0, kPlaceInFormation = 0x7F23A0, kPlacePlanes = 0x7F2920, kMoveMessage = 0x7EDF00, kTurnMessage = 0xD02F24;
constexpr u32 kSetPlace = 0x489760, kSetHeadingOfNode = 0x47F200, kSetInvincible = 0x42ED80, kSetNameOfUnit = 0x77D3F0, kMakeSquadron = 0x7F2C60;
constexpr u32 kScriptLock = 0x4C1570, kLuaField = 0xB67800, kLuaIsNil = 0xB65FB0, kLuaInteger = 0xB66290, kLuaNewTable = 0xB67580, kLuaAssign = 0xB67690, kNamesOfReasons = 0xE0CF04;
constexpr u32 kCountLoss = 0x7F2FD0, kOnKilledUnit = 0x779AF0, kWarnOfLoss = 0x9813A0, kShowLostScreen = 0x565FB0, kPushScreen = 0x4CC460, kSetControlledUnit = 0x4C0890, kOnKilledInScript = 0x77D270;
constexpr u32 kExitMessage = 0x7EDF50, kSetFireStance = 0x71BE80, kMiddleOfMap = 0x4B4850, kTargetOfPlace = 0x468560, kTakesNobodyBack = 0x6BED30, kIsGone = 0x6BC120, kNearestExit = 0x4C7730;
constexpr u32 kMakeOrder = 0x7EF8B0, kMakeOrderForUnit = 0x7F1000, kOrderOfMessage = 0x77A050, kClearOrders = 0x71D880, kClearOrder = 0x71D900, kRaiseStage = 0x71D9E0, kCopyTarget = 0x71DB50, kPathOfSlot = 0x71BFC0;
constexpr u32 kCountPoints = 0x59CAC0, kCountOrders = 0x71BE60, kFindWayHome = 0x7F16D0, kCountReady = 0x7EE790, kIsFlightLeader = 0x7B8AD0, kEndAtItsTime = 0x77A650;
constexpr u32 kOrderCancel = 0xE08F00, kOrderClear = 0xE08F08, kOrderSmart = 0xE08EF8, kOrderGoHome = 0xE08F98;                                  // ? names
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // the deck: who waits for whom, elevators
constexpr u32 kIsInTheWay = 0x6CDF70, kIsClear = 0x6CE610, kFromTakeOff = 0x6BEFF0, kPointOfPath = 0x7AF800, kPathIn = 0x6D2640, kPathOut = 0x6D2780, kGroundHeight = 0x903860;
constexpr u32 kDropStrangers = 0x6CEDD0, kReadyMessage = 0x6BDAC0, kPlaceOnDeck = 0x7C5F60, kRequestRolling = 0x7C3C90, kRequestShown = 0x7C2090, kFoldWings = 0x7B8DE0, kWingsAreIn = 0x7B8D40, kEnterHangar = 0x7B96C0;
constexpr u32 kCarryPlane = 0x6FC0D0, kReleaseFromLift = 0x6FC250, kStepElevator = 0x6FC480, kNoseToLift = 0x6CFE90, kLiftIsFree = 0x6D0150, kOrderLift = 0x6CFFF0, kLiftIsBlocked = 0x6D02F0, kSettings = 0x424C40;
constexpr u32 kRoomAtLift = 0xE08FC8, kSecondsNow = 0xF876A4;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // airfields
constexpr u32 kReceiveAsBase = 0x6CD6C0, kAcceptsAsBase = 0x6BA6A0, kAcceptsAsUnit = 0x779D50, kPropertyOfBase = 0x6C6630, kSetPartyOfUnit = 0x951F30, kRestoreUnit = 0x878340;
constexpr u32 kFindTargets = 0x6D2980, kTargetLock = 0x6D32F0, kStepAsUnit = 0x953CC0, kStepBase = 0x6CDC70, kHealthOf = 0x923BE0, kAppendUnit = 0x4323D0, kEnterUnitLists = 0x928560, kLeaveUnitLists = 0x6D3620;
constexpr u32 kAppendToUnits = 0x484540, kRemoveFromUnits = 0x4837D0, kSetBounds = 0x98AAB0, kRunwayTable = 0xCF8B94;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // squadrons that come home or are sent out
constexpr u32 kHasPlayer = 0x927C90, kTouchdownInWorld = 0x6BCA40, kChooseMode = 0x6C7960, kFollowOthers = 0x6C3F80, kFliesFarAway = 0x6C45C0, kCopySlot = 0x65CAF0, kLeftOf = 0x6BF330, kSetClassOfSlot = 0x6BC6F0;
constexpr u32 kSlotIsSetMessage = 0x6BD800, kRemoveFromQueue = 0x6C48F0, kSlotTable = 0xCF6564, kSlotSquadronTable = 0xCF6514, kSlotTargetTable = 0xCF652C, kMakeProperties = 0x8F41A0, kEndProperties = 0x8F5410, kAddInteger = 0x8F3710;
constexpr u32 kAddFloat = 0x8F3770, kAddReference = 0x8F3AC0, kPathOfUnit = 0x926420, kCreateSquadron = 0x4F0AD0, kKeepProperties = 0x922E20, kEmptyText = 0xE19940, kNameWingCount = 0xCF8840, kNameSkill = 0xCF8838;
constexpr u32 kNameRace = 0xCE8EE0, kNameOwnerPlayer = 0xCF882C, kNameHomeBase = 0xCF8820, kNameState = 0xCF8818, kNameVelocity = 0xCF880C, kNameInvincible = 0xCF8800, kNameEquipment = 0xCF69AC, kNameAutoAttack = 0xCF87EC;
}  // namespace game::planes::calls
namespace game::planes::calls {                                              // the step of a plane
constexpr u32 kStepWanderer = 0x7BE060, kZoneAt = 0x809C50, kReloadRacks = 0x7C1D80, kHeightOfLand = 0x87FC60, kGroundForPilots = 0x41BC20, kLeaveHangarTable = 0xD0352C;
constexpr u32 kEndLandingMode = 0x7B8450, kUseCommand = 0x7BB920, kKeepInput = 0x7B9770, kReleaseNext = 0x7C0D90, kHasModifiers = 0xE0C978, kModifiers = 0xF88C30, kModifierFor = 0x8E6430;
constexpr u32 kFlyStep = 0x7CC2F0, kRollStep = 0x7CBFA0, kSwimStep = 0x7CBA50, kSquareToFront = 0x85DC80, kIsDown = 0x7BC5B0, kSweep = 0x7C0910, kIsAliveAndSeen = 0x43F080, kSetLuaTruth = 0xB673A0;
constexpr u32 kHitMessage = 0x7BA990, kScoreHit = 0x90EC40, kPublishStep = 0x7CDC70;
}  // namespace game::planes::calls
