// addresses.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// The names of exe.tsv for src/x64: call(exe::fn::ship::bindSectionPoints, ship). Typed calls like src/game/exe/functions.h come later.
#pragma once
#include <cstdint>

namespace game::exe {
namespace fn {                                                              // functions
namespace ship {
inline constexpr uint32_t bindSectionPoints = 0x81F980;   // lifted; ShipUnit_BindSectionPoints_Provisional; what every ship does in fillInPlaces
inline constexpr uint32_t mayFollow = 0x8162B0;   // port; ent_cmdavail_8162b0 (AI port)
inline constexpr uint32_t knowsCommand = 0x812B00;   // port; ShipUnit_IsCommandAvailable (physics_port)
inline constexpr uint32_t getProperty = 0x815870;   // port; Ship_GetPropertyTorpedoStock
inline constexpr uint32_t startFailureAtOnce = 0x827B90;   // lifted
inline constexpr uint32_t yawRateNow = 0x811890;   // lifted
inline constexpr uint32_t resetAfterMove = 0x818EA0;   // port; ue32_l3c_reset_pose_state_818ea0
inline constexpr uint32_t pointOnWake = 0x810630;   // lifted
inline constexpr uint32_t turnRadius = 0x82E850;   // lifted
inline constexpr uint32_t resetNavigator = 0x822B70;   // lifted
inline constexpr uint32_t construct = 0x81ED40;   // lifted
inline constexpr uint32_t init = 0x822C20;   // lifted
inline constexpr uint32_t leaves = 0x6DFFC0;   // lifted
inline constexpr uint32_t clearShape = 0xC48020;   // lifted
inline constexpr uint32_t releaseBody = 0xC34F70;   // lifted
inline constexpr uint32_t velocity = 0xC31F40;   // lifted
inline constexpr uint32_t breakPeriscopeOf = 0xC47FC0;   // lifted
inline constexpr uint32_t sprayAbove = 0xC31F90;   // lifted
inline constexpr uint32_t handleMessage = 0x95ABE0;   // lifted
inline constexpr uint32_t constructFort = 0x809270;   // lifted
inline constexpr uint32_t destructFort = 0x809650;   // lifted
inline constexpr uint32_t destructProp = 0x925780;   // lifted
inline constexpr uint32_t createProp = 0x84F7F0;   // lifted
inline constexpr uint32_t deleteSlot = 0xBF65AC;   // lifted
inline constexpr uint32_t loadSlot = 0x809880;   // lifted
inline constexpr uint32_t createBuoy = 0x489F30;   // lifted
inline constexpr uint32_t applyDamage = 0x879070;   // lifted
inline constexpr uint32_t pickAim = 0x93A570;   // lifted
inline constexpr uint32_t createBody = 0x82ADA0;   // lifted
inline constexpr uint32_t hitPiece = 0x92D1F0;   // lifted
inline constexpr uint32_t showImpact = 0x4142E0;   // lifted
inline constexpr uint32_t rollFromTorpedo = 0x470510;   // lifted
inline constexpr uint32_t hitHull = 0x4704E0;   // lifted
inline constexpr uint32_t hitParts = 0x4705C0;   // lifted
inline constexpr uint32_t isWrecked = 0x6AC550;   // lifted
inline constexpr uint32_t failureIsMended = 0x813660;   // lifted
inline constexpr uint32_t getFailure = 0x8135C0;   // lifted
inline constexpr uint32_t mendAll = 0x80E410;   // lifted
inline constexpr uint32_t startFromMessage = 0x8198A0;   // lifted
inline constexpr uint32_t endFromMessage = 0x8137B0;   // lifted
inline constexpr uint32_t destructDeck = 0x6FC2E0;   // lifted
inline constexpr uint32_t drive = 0x92D300;   // lifted
inline constexpr uint32_t stepShip = 0x953CC0;   // lifted
inline constexpr uint32_t stepDock = 0x825450;   // lifted; (ship, seconds)
inline constexpr uint32_t launchNow = 0x813830;   // lifted; ? when stepsToLaunch reaches 0
inline constexpr uint32_t stepEnd = 0x77A650;   // lifted; ? when endTime is set
inline constexpr uint32_t stepRepair = 0x93C770;   // lifted
inline constexpr uint32_t setPoints = 0x827960;   // lifted
inline constexpr uint32_t repairDone = 0x812A70;   // lifted; ? (ship, kind)
inline constexpr uint32_t seeUnit = 0x805AF0;   // lifted
inline constexpr uint32_t lookNow = 0x8079B0;   // lifted
inline constexpr uint32_t makeModel = 0x7135C0;   // lifted
inline constexpr uint32_t initHealth = 0x87B460;   // lifted
inline constexpr uint32_t initModel = 0xB6D890;   // lifted
inline constexpr uint32_t watchBorder = 0x811E80;   // lifted
inline constexpr uint32_t leaveMission = 0x927C50;   // lifted
inline constexpr uint32_t carryPlane = 0x6FC0D0;   // lifted
inline constexpr uint32_t stepAirBase = 0x6BA670;   // lifted
inline constexpr uint32_t lastDamageLook = 0x72AB10;   // lifted
inline constexpr uint32_t openRolesAndShow = 0x927D20;   // lifted
inline constexpr uint32_t multiplied = 0x413920;   // lifted
inline constexpr uint32_t movePeriscope = 0xB6DB60;   // lifted
inline constexpr uint32_t updateSubmarine = 0xB0D180;   // lifted
inline constexpr uint32_t waitOnBeach = 0x74A420;   // lifted
inline constexpr uint32_t land = 0x74AD90;   // lifted
inline constexpr uint32_t moveRamps = 0xB64640;   // lifted
inline constexpr uint32_t updateFort = 0x956600;   // lifted
}  // namespace ship
namespace unit {
inline constexpr uint32_t update = 0x8255B0;   // port; UnitInstance_Update (ue_game32.cpp)
inline constexpr uint32_t setPlace = 0x9583C0;   // port; ue32_unit_set_world_position_9583c0
inline constexpr uint32_t setMatrix = 0x9585B0;   // cpp; ships/unit_basics.cpp setMatrixOf(Ship*, ...): it is called for any unit, so its type must become Unit first
inline constexpr uint32_t sendToOthers = 0x77C7B0;   // lifted
inline constexpr uint32_t isLocalPlayersRole = 0x927F30;   // cpp; ships/unit_basics.cpp
inline constexpr uint32_t removeGun = 0x956BA0;   // lifted
inline constexpr uint32_t loadedTubes = 0x810E90;   // lifted
inline constexpr uint32_t expectedDamage = 0x95EB40;   // lifted
inline constexpr uint32_t gunAimAcceptsDevice = 0x954210;   // lifted; Unit_GunAimMessageAcceptsDevice (weapon_groups.cpp filters missiles first)
inline constexpr uint32_t applyGunAim = 0x959C20;   // lifted; Unit_ApplyGunAimMessage (weapon_groups.cpp: groups 6 / 7 = passes as 2, 3, 4)
inline constexpr uint32_t hasWeaponGroup = 0x9542B0;   // port; Unit_HasWeaponGroup (weapon_more5_h.h); now weapons/weapon_groups.h
inline constexpr uint32_t roleOpenToSlot = 0x59BBD0;   // lifted; Unit_IsRoleOpenToSlot
inline constexpr uint32_t setVehicleClass = 0x9553D0;   // lifted
inline constexpr uint32_t show = 0x647300;   // lifted
inline constexpr uint32_t orderGiven = 0x77D600;   // lifted
inline constexpr uint32_t directorAllows = 0x71C060;   // lifted; Unit_DirectorFlagsAllow (2 = may be given an attack order; HudUnitPickScreen_CycleTarget asks it)
inline constexpr uint32_t setLook = 0x876EC0;   // lifted; (unit, look)
inline constexpr uint32_t setNumber = 0x8761E0;   // lifted; (unit, number)
inline constexpr uint32_t bindLuaClass = 0x9292B0;   // lifted; name from the decompile
}  // namespace unit
namespace vehicle {
inline constexpr uint32_t move = 0x825F20;   // lifted; the ship part at +0x310 of a ship
inline constexpr uint32_t showPlace = 0x811AB0;   // port; ue32_run_shifted_controller_update_811ab0
}  // namespace vehicle
namespace airBase {
inline constexpr uint32_t move = 0x6CDC70;   // lifted
inline constexpr uint32_t mayFollow = 0x6BA6A0;   // lifted
inline constexpr uint32_t getProperty = 0x6C6630;   // port; BSP_AirOpsBlock_GetProperty
inline constexpr uint32_t isBusy = 0x7584B0;   // lifted; ? planes wait or fly
inline constexpr uint32_t handleMessage = 0x6CD6C0;   // lifted
}  // namespace airBase
namespace runway {
inline constexpr uint32_t move = 0x758090;   // lifted
inline constexpr uint32_t followOwner = 0x6BEE40;   // cpp; planes/air_traffic.cpp followOwner(Holder*, float): types differ (Runway / Holder), settle them first
}  // namespace runway
namespace body {
inline constexpr uint32_t axisSpeed = 0x92D730;   // port; UnitController_GetBodyAxisSpeed; metres per second ?
}  // namespace body
namespace deck {
inline constexpr uint32_t planeOfNote = 0x758CF0;   // lifted; the plane a PlaneNote names
inline constexpr uint32_t construct = 0x6CFAF0;   // lifted
inline constexpr uint32_t destructBase = 0x6CEB70;   // lifted
inline constexpr uint32_t distanceToLift = 0x6CFE90;   // lifted; metres
}  // namespace deck
namespace math {
inline constexpr uint32_t turnBetween = 0x438B10;   // port; a - b, -pi .. pi (cam_game32.cpp and guns_game32.cpp both have it)
inline constexpr uint32_t approach = 0x810900;   // lifted; a SmoothedValue
inline constexpr uint32_t directionOf = 0x6BC0C0;   // port; mg32_heading_dir_6bc0c0; out[2]
inline constexpr uint32_t invertAffine = 0xB63D50;   // cpp; hot_math invertAffine; registers
inline constexpr uint32_t makeSquare = 0x85DC80;   // lifted; (matrix): axes at right angles again, forward kept
inline constexpr uint32_t normalize = 0x42B260;   // lifted
inline constexpr uint32_t rampThroughTwo = 0x419010;   // lifted
inline constexpr uint32_t direction = 0x4B4D80;   // lifted
inline constexpr uint32_t length = 0x42B2F0;   // lifted
inline constexpr uint32_t stepTowards = 0x42AC60;   // lifted; (float* value, target, most step)
}  // namespace math
namespace helm {
inline constexpr uint32_t fillInOrder = 0x812FA0;   // port; ue32_order_ring_backfill_812fa0
inline constexpr uint32_t clampOrder = 0x815440;   // port; ue32_order_record_construct_clamped_815440
inline constexpr uint32_t yawRate = 0x82ECB0;   // lifted
inline constexpr uint32_t step = 0x813020;   // lifted; (ship, seconds): own row ship_helm stepHelm
}  // namespace helm
namespace formation {
inline constexpr uint32_t stationOf = 0x70D080;   // lifted
inline constexpr uint32_t step = 0x70DB60;   // lifted
}  // namespace formation
namespace message {
inline constexpr uint32_t constructPlace = 0x7EDF00;   // lifted
inline constexpr uint32_t construct = 0x75B430;   // lifted; the base of every message
inline constexpr uint32_t shotMessage = 0x7290D0;   // lifted
inline constexpr uint32_t sendToHost = 0x77C2A0;   // lifted
inline constexpr uint32_t clearOrder = 0x71C730;   // lifted
inline constexpr uint32_t setOrder = 0x71C830;   // lifted
inline constexpr uint32_t kamikaze = 0x80FF30;   // lifted
inline constexpr uint32_t readHeader = 0x75B4C0;   // lifted
inline constexpr uint32_t readBombCreate = 0x6E06F0;   // lifted
inline constexpr uint32_t sendRole = 0x77C470;   // lifted
}  // namespace message
namespace crt {
inline constexpr uint32_t free = 0xBF6989;   // lifted; the game's free (CRT); a guest address
inline constexpr uint32_t newMemory = 0xBF681B;   // lifted
inline constexpr uint32_t invalidParameter = 0xBF6713;   // lifted; _invalid_parameter_noinfo: a checked iterator of the CRT complains
}  // namespace crt
namespace stringArray {
inline constexpr uint32_t resize = 0x427110;   // lifted; Array<String> of the game
inline constexpr uint32_t reserve = 0x426520;   // lifted
inline constexpr uint32_t append = 0x4CDC20;   // lifted
}  // namespace stringArray
namespace sectionArray {
inline constexpr uint32_t resize = 0xB73840;   // lifted; Array<Ref<Section>> of a mesh
inline constexpr uint32_t reserve = 0xB72E10;   // lifted
}  // namespace sectionArray
namespace mesh {
inline constexpr uint32_t forgetSections = 0xB73C10;   // cpp; src/x64 render/geometry.cpp forgetSections
}  // namespace mesh
namespace section {
inline constexpr uint32_t take = 0xB85EE0;   // lifted; memory for a Section (0x60) from its pool; the size in ecx
inline constexpr uint32_t setMaterial = 0xB864C0;   // cpp; src/x64 render/geometry.cpp setMaterial
}  // namespace section
namespace material {
inline constexpr uint32_t take = 0xB18780;   // lifted; memory for a Material (0x110); the size in ecx
inline constexpr uint32_t copyConstruct = 0xB18B60;   // lifted
}  // namespace material
namespace entity {
inline constexpr uint32_t refreshWorld = 0x414DB0;   // lifted; its world matrix, when worldIsFresh is 0 (weapons/guns)
inline constexpr uint32_t inverseOf = 0x414E10;   // lifted
inline constexpr uint32_t remove = 0x926D90;   // lifted
inline constexpr uint32_t runsOut = 0x696350;   // lifted
inline constexpr uint32_t areHostile = 0x803510;   // lifted
inline constexpr uint32_t knowledgeOf = 0x8053C0;   // lifted
inline constexpr uint32_t isComputerPlayer = 0x927F10;   // lifted
inline constexpr uint32_t computerHolds = 0x521E70;   // lifted
inline constexpr uint32_t asSubmarine = 0x72B990;   // lifted
inline constexpr uint32_t asShip = 0x72B9B0;   // lifted
inline constexpr uint32_t castSubmarine = 0x465060;   // lifted
inline constexpr uint32_t isAtTorpedoDepth = 0x852820;   // lifted
inline constexpr uint32_t depthInFuture = 0x852410;   // lifted
inline constexpr uint32_t groundHeight = 0x87FA50;   // lifted
inline constexpr uint32_t watchEnds = 0x6952A0;   // lifted
inline constexpr uint32_t watch = 0x694A60;   // lifted
inline constexpr uint32_t forgetWorld = 0x42ED50;   // lifted; (entity): its world place and that of its parts is out of date
inline constexpr uint32_t queueHit = 0x926E80;   // lifted
inline constexpr uint32_t worldPosition = 0x427EB0;   // lifted
inline constexpr uint32_t isAliveAndVisible = 0x43F080;   // lifted
inline constexpr uint32_t isHostileTo = 0x5457C0;   // lifted
inline constexpr uint32_t kindOrFakedKind = 0x9229F0;   // lifted
inline constexpr uint32_t pathOf = 0x7AC9D0;   // lifted
inline constexpr uint32_t isOccupantOwner = 0x778890;   // lifted
inline constexpr uint32_t ofHandle = 0x521E30;   // lifted
inline constexpr uint32_t enterWorld = 0x928560;   // lifted
inline constexpr uint32_t leaveWorld = 0x928570;   // lifted
inline constexpr uint32_t intoWorld = 0x42D0D0;   // lifted
inline constexpr uint32_t enterScene = 0x923870;   // lifted
inline constexpr uint32_t ancestor = 0x923810;   // lifted
inline constexpr uint32_t readState = 0x77FAD0;   // lifted
inline constexpr uint32_t property = 0x779BB0;   // lifted
inline constexpr uint32_t leaderOf = 0x7788D0;   // lifted
inline constexpr uint32_t isWatching = 0x694AF0;   // lifted
inline constexpr uint32_t health = 0x923BE0;   // lifted
inline constexpr uint32_t isInSight = 0x5220C0;   // lifted
inline constexpr uint32_t isSelectable = 0x645060;   // lifted; (unit, 1); ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t getVisualClassField160 = 0x476B90;   // lifted; name from the decompile
}  // namespace entity
namespace node {
inline constexpr uint32_t refreshWorld = 0xB6DB70;   // cpp; hot_math refreshWorld (scene node, state bit 2)
inline constexpr uint32_t setFlags = 0x475E60;   // lifted; (node, flags): the node and everything below it
inline constexpr uint32_t clearFlags = 0x728340;   // lifted; (node, flags): the node and everything below it
inline constexpr uint32_t addChild = 0xB6E010;   // lifted
inline constexpr uint32_t setVisibility = 0xB6DA70;   // lifted
inline constexpr uint32_t nameOf = 0xB6D800;   // lifted
inline constexpr uint32_t memory = 0xB6ED70;   // lifted
inline constexpr uint32_t construct = 0xB6F5A0;   // lifted
inline constexpr uint32_t putBelow = 0xB6E680;   // lifted
inline constexpr uint32_t find = 0x71AD50;   // lifted
}  // namespace node
namespace gun {
inline constexpr uint32_t setUp = 0x72E6D0;   // lifted
inline constexpr uint32_t forgetTarget = 0x728000;   // lifted
inline constexpr uint32_t setReload = 0x72CF00;   // port; Gun_SetBarrelReloadTimer
inline constexpr uint32_t rearmBarrel = 0x72D520;   // port; Gun_RearmBarrel
inline constexpr uint32_t stopLoopedEffect = 0x731EF0;   // lifted
inline constexpr uint32_t resizeModes = 0x72B6D0;   // lifted; Array of fire modes
inline constexpr uint32_t selectMode = 0x72D5B0;   // cpp; weapons/guns/gun_setup.cpp selectMode
inline constexpr uint32_t isAntiAir = 0x728A90;   // lifted; Gun_IsAntiAirKind
inline constexpr uint32_t isArtillery = 0x5459B0;   // lifted; Gun_IsArtilleryKind
inline constexpr uint32_t baseCanFire = 0x729A80;   // lifted
inline constexpr uint32_t giveOrder = 0x72AC20;   // lifted
inline constexpr uint32_t torpedoDepthFor = 0x72C970;   // lifted
inline constexpr uint32_t spawnShot = 0x72F830;   // lifted
inline constexpr uint32_t createShot = 0x72BF10;   // lifted
inline constexpr uint32_t syncAnimation = 0x43FF40;   // lifted
inline constexpr uint32_t updateRecoil = 0x72B2D0;   // lifted
inline constexpr uint32_t showState = 0x7297B0;   // lifted
inline constexpr uint32_t showWreck = 0x729870;   // lifted
inline constexpr uint32_t fixedStep = 0x72D130;   // lifted
inline constexpr uint32_t fixedStepOfTurret = 0x84C5B0;   // lifted
inline constexpr uint32_t stopFiringEffects = 0x72B4C0;   // lifted
inline constexpr uint32_t startFeel = 0x732210;   // lifted
inline constexpr uint32_t torpedoPauseFor = 0x836EB0;   // lifted
inline constexpr uint32_t damageDevice = 0x442AE0;   // lifted
inline constexpr uint32_t showParts = 0x8781F0;   // lifted
inline constexpr uint32_t cancelRemoval = 0x925A00;   // lifted
inline constexpr uint32_t listWeaponsAgain = 0x956C20;   // lifted
inline constexpr uint32_t loadedClass = 0x443490;   // lifted
inline constexpr uint32_t init = 0x72D7E0;   // lifted; cpp weapons/guns/gun_setup.cpp init
inline constexpr uint32_t fires = 0x727E30;   // lifted
inline constexpr uint32_t handleMessage = 0x72D830;   // lifted
inline constexpr uint32_t load = 0x72F060;   // lifted
inline constexpr uint32_t applyNodeFlags = 0x729700;   // lifted
inline constexpr uint32_t construct = 0x72E510;   // lifted
inline constexpr uint32_t createBots = 0x72C6A0;   // lifted
inline constexpr uint32_t mountFrame = 0x72DD20;   // lifted
inline constexpr uint32_t setTrigger = 0x72D2C0;   // lifted
inline constexpr uint32_t worthAShot = 0x72F6E0;   // lifted
}  // namespace gun
namespace turningGun {
inline constexpr uint32_t orderAngles = 0x85ABA0;   // port; TurningGun_SetTargetAngles
inline constexpr uint32_t turnModel = 0x859550;   // port; TurningGun_ApplyAnglesToNodes
inline constexpr uint32_t setAngles = 0x85B0F0;   // lifted; cpp weapons/guns/turrets.cpp
inline constexpr uint32_t turnVector = 0x85C3F0;   // lifted; cpp weapons/guns/turrets.cpp turnAround
}  // namespace turningGun
namespace mount {
inline constexpr uint32_t cutSector = 0x7F5A10;   // cpp; weapons/guns/mounts.cpp cutSector
}  // namespace mount
namespace plane {
inline constexpr uint32_t findTarget = 0x7E2090;   // cpp; planes/neighbours findTarget (among neighbours)
inline constexpr uint32_t groundHeight = 0x7BA340;   // lifted
inline constexpr uint32_t firingPlanes = 0x7C2EC0;   // lifted
inline constexpr uint32_t classOf = 0x7B8A80;   // lifted
inline constexpr uint32_t isKamikaze = 0x779AA0;   // lifted
inline constexpr uint32_t construct = 0x7CFD20;   // lifted
inline constexpr uint32_t leaves = 0x74E610;   // lifted
inline constexpr uint32_t rocketDrop = 0x7BD120;   // lifted
inline constexpr uint32_t isLeader = 0x7B8AD0;   // lifted
inline constexpr uint32_t instruments = 0x609BD0;   // lifted; the HUD of a plane
inline constexpr uint32_t setElevatorAttachment = 0x951F40;   // lifted; name from the decompile
}  // namespace plane
namespace pointEffect {
inline constexpr uint32_t stopAllParts = 0x867B10;   // port; PointEffect_StopChildren; src/game calls it startEffect
}  // namespace pointEffect
namespace device {
inline constexpr uint32_t isActive = 0x440F50;   // lifted
inline constexpr uint32_t place = 0x4426C0;   // lifted
inline constexpr uint32_t setUp = 0x43F7B0;   // lifted
}  // namespace device
namespace random {
inline constexpr uint32_t between = 0xBD2F10;   // lifted
inline constexpr uint32_t bell = 0xBD2F90;   // lifted
inline constexpr uint32_t bits = 0xBD2FC0;   // lifted
}  // namespace random
namespace counted {
inline constexpr uint32_t end = 0xBD30F0;   // lifted; what a CountedObject destructor ends with
}  // namespace counted
namespace settings {
inline constexpr uint32_t get = 0x424C40;   // lifted; the game's settings object
inline constexpr uint32_t tuning = 0x42E740;   // lifted
inline constexpr uint32_t accuracyOf = 0x838530;   // lifted
inline constexpr uint32_t save = 0x8D6C00;   // lifted
}  // namespace settings
namespace gunClass {
inline constexpr uint32_t loadModel = 0x879590;   // lifted
inline constexpr uint32_t needModel = 0x43EBD0;   // lifted
}  // namespace gunClass
namespace shot {
inline constexpr uint32_t classOf = 0x6EAFE0;   // lifted; registers
inline constexpr uint32_t addShot = 0x9555A0;   // lifted
inline constexpr uint32_t spareOwner = 0x6E6900;   // lifted
inline constexpr uint32_t steer = 0x856BB0;   // lifted
inline constexpr uint32_t setOwner = 0x6E6BB0;   // lifted
inline constexpr uint32_t shellStep = 0x6E6490;   // lifted
inline constexpr uint32_t flakBursts = 0x70C210;   // lifted
inline constexpr uint32_t endEffect = 0x84B6F0;   // lifted
inline constexpr uint32_t burstDamage = 0x84BAD0;   // lifted
inline constexpr uint32_t touchWater = 0x4842C0;   // lifted
inline constexpr uint32_t splash = 0x53D9C0;   // lifted
inline constexpr uint32_t runSteps = 0x8746A0;   // lifted
inline constexpr uint32_t launchMatrix = 0x6E0EA0;   // lifted
inline constexpr uint32_t setVisible = 0x6E0B40;   // lifted
inline constexpr uint32_t flightWait = 0x9BE3E0;   // lifted
inline constexpr uint32_t impactEffect = 0x84B8C0;   // lifted
inline constexpr uint32_t rocketWait = 0x99B720;   // lifted
}  // namespace shot
namespace hit {
inline constexpr uint32_t reset = 0x470470;   // lifted
inline constexpr uint32_t setShot = 0x470350;   // lifted
inline constexpr uint32_t letGo = 0x4704B0;   // lifted
inline constexpr uint32_t meetSea = 0x84B380;   // lifted
inline constexpr uint32_t meetSeaFloor = 0x84B4B0;   // lifted
inline constexpr uint32_t widen = 0x428420;   // lifted
inline constexpr uint32_t meetsObject = 0x98B370;   // lifted; (space, lines, notThese, found)
inline constexpr uint32_t space = 0x42E630;   // lifted; the collision space
inline constexpr uint32_t tellHit = 0x84AFD0;   // lifted
inline constexpr uint32_t shotHits = 0x84BC60;   // lifted
inline constexpr uint32_t planeHitsWater = 0x7BC4E0;   // lifted
inline constexpr uint32_t testLines = 0x84BF00;   // lifted
inline constexpr uint32_t testHit = 0x84C430;   // lifted
inline constexpr uint32_t message = 0x84B000;   // lifted
inline constexpr uint32_t traceInTree = 0x98AC20;   // lifted
inline constexpr uint32_t traceLine = 0x864680;   // lifted
inline constexpr uint32_t lineThroughTree = 0x98ADD0;   // lifted; the first object on a line
inline constexpr uint32_t nearestUnitOnLine = 0x98B130;   // lifted
inline constexpr uint32_t firstInWorld = 0x904400;   // lifted
}  // namespace hit
namespace armedPlane {
inline constexpr uint32_t hasOrdnance = 0x7B91C0;   // lifted; (plane, kind, which)
inline constexpr uint32_t carriesTorpedo = 0x7B93F0;   // lifted; cpp weapons/guns/gun_setup.cpp
inline constexpr uint32_t carriesDepthCharge = 0x7B94F0;   // lifted; cpp weapons/guns/gun_setup.cpp
inline constexpr uint32_t carriesRocket = 0x7B9400;   // lifted; cpp weapons/guns/gun_setup.cpp
inline constexpr uint32_t carriesMen = 0x7B9500;   // lifted; cpp weapons/guns/gun_setup.cpp
inline constexpr uint32_t carriesPilotedBomb = 0x7B93E0;   // lifted; cpp weapons/guns/gun_setup.cpp
inline constexpr uint32_t carriesBombs = 0x7B9320;   // lifted
inline constexpr uint32_t carriesDrivenRockets = 0x7B9480;   // lifted
}  // namespace armedPlane
namespace weaponGroups {
inline constexpr uint32_t anyUnitHasGroup = 0x545B30;   // port; HudWeaponGroupScreen_AnyUnitHasGroup (weapon_more3.h); now weapons/weapon_groups.h
inline constexpr uint32_t setAllGroupRoles = 0x545BD0;   // port; HudWeaponGroupScreen_SetAllGroupRoles (weapon_more3.h)
inline constexpr uint32_t setUnitGroupRoles = 0x545410;   // lifted; HudWeaponGroupScreen_SetUnitGroupRoles; now weapons/weapon_groups.h
inline constexpr uint32_t showAaHint = 0x548360;   // lifted; HudWeaponGroupScreen_TriggerAAHint
inline constexpr uint32_t layoutSights = 0x547A20;   // port; HudWeaponGroup_LayoutSightsForKind (weapon_more4.h)
inline constexpr uint32_t stepGroup = 0x548410;   // lifted; HudWeaponGroupScreen_StepGroup; now weapons/weapon_groups.h
inline constexpr uint32_t selectGroup = 0x5484B0;   // lifted; HudWeaponGroupScreen_SelectGroup; now weapons/weapon_groups.h
inline constexpr uint32_t updateSight = 0x548300;   // port; HudWeaponGroupScreen_UpdateGroupSight (weapon_more3.h); now weapons/weapon_groups.h
inline constexpr uint32_t servesUnit = 0x545370;   // cpp; weapons/parts/weapon_groups.cpp iServe (table)
inline constexpr uint32_t servesAnyUnit = 0x545B80;   // cpp; weapons/parts/weapon_groups.cpp iServeAny
inline constexpr uint32_t holdsGroup = 0x545E50;   // cpp; HudWeaponGroup_HoldsKindRole; weapons/parts/weapon_groups.cpp (table)
inline constexpr uint32_t centre = 0x5454B0;   // lifted; msl_groups area
inline constexpr uint32_t update = 0x5484F0;   // lifted; msl_groups area (their port)
inline constexpr uint32_t bind = 0x549260;   // lifted
inline constexpr uint32_t release = 0x5470C0;   // lifted
inline constexpr uint32_t suspend = 0x545360;   // lifted
inline constexpr uint32_t leaveView = 0x5464E0;   // lifted; msl_groups area; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t hasGroup = 0x9542B0;   // lifted
inline constexpr uint32_t anyHasGroup = 0x545B30;   // lifted
inline constexpr uint32_t giveAll = 0x545BD0;   // lifted
inline constexpr uint32_t hint = 0x548360;   // lifted
inline constexpr uint32_t hideSlots = 0x5452F0;   // lifted
inline constexpr uint32_t turnCamera = 0x42C940;   // lifted
inline constexpr uint32_t aimBinoculars = 0x51E730;   // lifted
inline constexpr uint32_t loadPage = 0xAA5840;   // lifted
inline constexpr uint32_t endScreen = 0x4F71A0;   // lifted
inline constexpr uint32_t beginScreen = 0x4F71D0;   // lifted
inline constexpr uint32_t bomberCamera = 0x5198F0;   // lifted
}  // namespace weaponGroups
namespace input {
inline constexpr uint32_t get = 0x4BEC00;   // lifted; the Input object
inline constexpr uint32_t actionPressed = 0x4C43C0;   // lifted
inline constexpr uint32_t actionRepeats = 0x4D92B0;   // lifted
inline constexpr uint32_t setContext = 0xA933F0;   // lifted
inline constexpr uint32_t update = 0xA92C40;   // lifted
inline constexpr uint32_t setPadShaking = 0xA94C50;   // lifted; cl = on
inline constexpr uint32_t bindAgain = 0xA922A0;   // lifted; (manager): bindings find their devices again
inline constexpr uint32_t eraseShake = 0xA94E90;   // lifted; std::map::erase(iterator) of the shake requests of a pad
inline constexpr uint32_t insertShake = 0xA95680;   // lifted; std::map::insert of the shake requests of a pad
}  // namespace input
namespace sea {
inline constexpr uint32_t waveHeight = 0x78CF20;   // lifted
inline constexpr uint32_t meetWave = 0x78D1B0;   // lifted
inline constexpr uint32_t modifierProduct = 0x8E6430;   // lifted
inline constexpr uint32_t scatterModifier = 0x470440;   // lifted
}  // namespace sea
namespace mountArray {
inline constexpr uint32_t resize = 0x5471B0;   // lifted; PtrArray<Mount> of a unit class
}  // namespace mountArray
namespace crew {
inline constexpr uint32_t orderedTarget = 0x521EA0;   // lifted
inline constexpr uint32_t rest = 0x8FBCE0;   // lifted
inline constexpr uint32_t holdTrigger = 0x8FEF40;   // lifted
inline constexpr uint32_t newError = 0x8FDBE0;   // lifted
inline constexpr uint32_t nextTorpedoSpread = 0x951FC0;   // lifted
inline constexpr uint32_t leadTarget = 0x901C20;   // lifted
}  // namespace crew
namespace zones {
inline constexpr uint32_t ofKind = 0x4120D0;   // lifted; (zones, kind) 5 = zones torpedoes avoid
inline constexpr uint32_t all = 0x4218E0;   // lifted; the zone list of the map
inline constexpr uint32_t lineIsFree = 0x417940;   // lifted; (zones, from, to)
}  // namespace zones
namespace shotOrder {
inline constexpr uint32_t torpedoOrder = 0x7311B0;   // lifted
}  // namespace shotOrder
namespace effect {
inline constexpr uint32_t startOnNode = 0x8687C0;   // lifted; (out, parent, description, place, 1, 0, 0) fastcall
inline constexpr uint32_t startAtMatrix = 0x868420;   // lifted; fastcall
inline constexpr uint32_t startAtPlace = 0x8685E0;   // lifted; fastcall
inline constexpr uint32_t keepEffect = 0x4845D0;   // lifted
inline constexpr uint32_t setLoudness = 0x72AA10;   // lifted; ? also weapons/guns/gun_setup.cpp setMix (our C++)
inline constexpr uint32_t moveEffect = 0x72AA80;   // lifted
inline constexpr uint32_t shakeCamera = 0x42C3D0;   // lifted
inline constexpr uint32_t lockOwner = 0x72B740;   // lifted; the critical section of the effects
inline constexpr uint32_t stop = 0x866B70;   // lifted
inline constexpr uint32_t load = 0x7188A0;   // lifted
inline constexpr uint32_t childOfKind = 0x866E60;   // lifted
inline constexpr uint32_t retireChild = 0x8679D0;   // lifted
inline constexpr uint32_t appendMuzzle = 0x4215D0;   // lifted
}  // namespace effect
namespace camera {
inline constexpr uint32_t retarget = 0x42C1B0;   // lifted; ?
inline constexpr uint32_t setValue1C4 = 0xB6FBB0;   // lifted; writes camera+0x1C4 (a float) and clears state bits; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t setValue1D4 = 0xB6FBF0;   // lifted; writes camera+0x1D4 (a float) and clears state bits; ? guessed from its one use in hud_screens.cpp
}  // namespace camera
namespace soldier {
inline constexpr uint32_t stops = 0x480BF0;   // lifted
inline constexpr uint32_t plays = 0x4B0F80;   // lifted
inline constexpr uint32_t tellGroup = 0x480C20;   // lifted
}  // namespace soldier
namespace group {
inline constexpr uint32_t forwardOrder = 0xA2BD90;   // lifted
}  // namespace group
namespace orderTarget {
inline constexpr uint32_t position = 0x6F7DD0;   // lifted
}  // namespace orderTarget
namespace path {
inline constexpr uint32_t sourceFromEntity = 0x7B22A0;   // lifted
inline constexpr uint32_t sourceFromPoints = 0x7B2250;   // lifted
inline constexpr uint32_t releaseSource = 0x71F3B0;   // lifted
inline constexpr uint32_t start = 0x7B1D30;   // lifted
inline constexpr uint32_t follow = 0x7ADD70;   // lifted
inline constexpr uint32_t lastPoint = 0x7B1350;   // lifted
inline constexpr uint32_t addPoint = 0x71FDE0;   // lifted
inline constexpr uint32_t clearPoints = 0x71F570;   // lifted
inline constexpr uint32_t setCursor = 0x7AE060;   // lifted
}  // namespace path
namespace session {
inline constexpr uint32_t decides = 0x6E38E0;   // lifted
inline constexpr uint32_t gameMode = 0x4BCA50;   // lifted
inline constexpr uint32_t setCinematic = 0x4CD0F0;   // lifted
inline constexpr uint32_t nothingToDo = 0xBD53C0;   // lifted; a function: what to do after saving
inline constexpr uint32_t setUnitView = 0x4DC940;   // lifted; (game, 1.0f, 1): sets game+0x1A04; ? guessed from its one use in hud_screens.cpp
}  // namespace session
namespace missionScript {
inline constexpr uint32_t reportOrder = 0x984300;   // lifted
inline constexpr uint32_t reportTarget = 0x984800;   // lifted
}  // namespace missionScript
namespace director {
inline constexpr uint32_t clearQueued = 0x720850;   // lifted
inline constexpr uint32_t stillValid = 0x71EDD0;   // lifted
inline constexpr uint32_t latchCruise = 0x835AC0;   // lifted
inline constexpr uint32_t constructBase = 0x720180;   // lifted
inline constexpr uint32_t destructBase = 0x71D480;   // lifted
inline constexpr uint32_t copyBase = 0x720450;   // lifted
inline constexpr uint32_t constructAutoTarget = 0x9F6A20;   // lifted
inline constexpr uint32_t destructTargetWatcher = 0x6E0860;   // lifted
inline constexpr uint32_t orderFlags = 0x71DD30;   // lifted
inline constexpr uint32_t currentOrder = 0x71BE40;   // lifted
inline constexpr uint32_t buildBase = 0x721280;   // lifted
inline constexpr uint32_t applyBase = 0x721890;   // lifted
}  // namespace director
namespace rack {
inline constexpr uint32_t reloadMessage = 0x6E3A60;   // lifted
inline constexpr uint32_t fireMessage = 0x6E47E0;   // lifted
inline constexpr uint32_t gunFireMessage = 0x6E3940;   // lifted
inline constexpr uint32_t planeAddedMessage = 0x6EB9C0;   // lifted
inline constexpr uint32_t takeOffMessage = 0x6EBA90;   // lifted
inline constexpr uint32_t loadoutOf = 0x9552E0;   // lifted
inline constexpr uint32_t hasRound = 0x6E3FE0;   // lifted
inline constexpr uint32_t loadedClass = 0x6E4060;   // lifted
inline constexpr uint32_t step = 0x6E56F0;   // lifted
inline constexpr uint32_t makeRounds = 0x6E5D70;   // lifted
inline constexpr uint32_t bombClass = 0x472520;   // lifted
}  // namespace rack
namespace list {
inline constexpr uint32_t append = 0x484540;   // lifted
inline constexpr uint32_t erase = 0x4837D0;   // lifted
}  // namespace list
namespace launch {
inline constexpr uint32_t heading = 0x6ED000;   // lifted
inline constexpr uint32_t makeTorpedo = 0x856050;   // lifted
inline constexpr uint32_t makeFlak = 0x70CAE0;   // lifted
inline constexpr uint32_t makeFlyingBomb = 0x6FE950;   // lifted
inline constexpr uint32_t makeDummySubmarine = 0x6FF800;   // lifted
inline constexpr uint32_t setSquadron = 0x6FE910;   // lifted
}  // namespace launch
namespace squadron {
inline constexpr uint32_t create = 0x4F0AD0;   // lifted
}  // namespace squadron
namespace bag {
inline constexpr uint32_t make = 0x8F41A0;   // lifted; a message bag of values
inline constexpr uint32_t addInt = 0x8F3710;   // lifted
inline constexpr uint32_t addFloat = 0x8F3770;   // lifted
inline constexpr uint32_t end = 0x8F5410;   // lifted
inline constexpr uint32_t keep = 0x922E20;   // lifted
inline constexpr uint32_t addVector = 0x8F37E0;   // lifted
}  // namespace bag
namespace mission {
inline constexpr uint32_t supportPoints = 0x946F00;   // lifted
inline constexpr uint32_t playSoundThrottled = 0x8DD460;   // lifted
inline constexpr uint32_t appendNarrative = 0x734870;   // lifted
inline constexpr uint32_t sendToPeer = 0x770B50;   // lifted
inline constexpr uint32_t markerBindUnit = 0x6DE3D0;   // lifted
inline constexpr uint32_t markerBindPlace = 0x6DE3E0;   // lifted
inline constexpr uint32_t markerDropUnit = 0x6DE3F0;   // lifted
inline constexpr uint32_t markerDropPlace = 0x6DE4C0;   // lifted
inline constexpr uint32_t objectiveConstruct = 0x8DD5C0;   // lifted
inline constexpr uint32_t addUnitOrGroup = 0x8DF9B0;   // lifted
inline constexpr uint32_t removeUnitOrGroup = 0x8DFC00;   // lifted
inline constexpr uint32_t applyAddUnit = 0x8E0060;   // lifted
inline constexpr uint32_t applyRemoveUnit = 0x8E00B0;   // lifted
inline constexpr uint32_t messageAdd = 0x8DD6A0;   // lifted
inline constexpr uint32_t messageAddEnd = 0x8DC7A0;   // lifted
inline constexpr uint32_t messageAddPlace = 0x8DD8C0;   // lifted
inline constexpr uint32_t messageAddPlaceEnd = 0x8DCCC0;   // lifted
inline constexpr uint32_t messageRemovePlace = 0x8DD970;   // lifted
inline constexpr uint32_t messageRemovePlaceEnd = 0x8DCE40;   // lifted
inline constexpr uint32_t messageCompleted = 0x8DDA20;   // lifted
inline constexpr uint32_t messageCompletedEnd = 0x8DCFA0;   // lifted
inline constexpr uint32_t messageFailed = 0x8DDB00;   // lifted
inline constexpr uint32_t messageFailedEnd = 0x8DD120;   // lifted
inline constexpr uint32_t findAward = 0x50FC30;   // lifted
inline constexpr uint32_t grantAward = 0x90EDE0;   // lifted
inline constexpr uint32_t damagePoints = 0x911CE0;   // lifted
inline constexpr uint32_t killPoints = 0x911C00;   // lifted
inline constexpr uint32_t suicidePoints = 0x910570;   // lifted
inline constexpr uint32_t notifyUnit = 0x927F60;   // lifted; counts the time of the unit until now
inline constexpr uint32_t syncProfileCounters = 0x90FA40;   // lifted
inline constexpr uint32_t resetOnlineStatistics = 0x994310;   // lifted
inline constexpr uint32_t lossSlot = 0x9FFD20;   // lifted; place in the records of the player who loses this unit
inline constexpr uint32_t weaponSlot = 0x779A00;   // lifted
inline constexpr uint32_t addState = 0x4D3ED0;   // lifted; (pointer to the state), this = queue
inline constexpr uint32_t promptScreen = 0x425D10;   // lifted
inline constexpr uint32_t refreshInput = 0xA93020;   // lifted
inline constexpr uint32_t findSoundClass = 0xA7ACF0;   // lifted
inline constexpr uint32_t pauseSoundClass = 0xA7F890;   // lifted
inline constexpr uint32_t setLoudness = 0xA7A440;   // lifted
inline constexpr uint32_t pauseDialogs = 0xA77760;   // lifted
inline constexpr uint32_t openPauseMenu = 0x5FF0D0;   // lifted
inline constexpr uint32_t closePauseMenu = 0x5FD440;   // lifted
inline constexpr uint32_t nextTutorialStep = 0x54E440;   // lifted
inline constexpr uint32_t hidePanels = 0x4D6480;   // lifted
inline constexpr uint32_t showMissionHud = 0x4C9CA0;   // lifted
inline constexpr uint32_t releaseDynamics = 0x447060;   // lifted
inline constexpr uint32_t checkPlayers = 0x4D87B0;   // lifted
inline constexpr uint32_t applyActivations = 0x903670;   // lifted
inline constexpr uint32_t listLocalUnits = 0x4C3CB0;   // lifted
inline constexpr uint32_t playFilm = 0x4F8A20;   // lifted
inline constexpr uint32_t whenFilmEnds = 0x4F8970;   // lifted
inline constexpr uint32_t filmEnded = 0x4F89D0;   // lifted
inline constexpr uint32_t changeSounds = 0x4CD610;   // lifted
inline constexpr uint32_t releaseResult = 0x4CC510;   // lifted
inline constexpr uint32_t reloadMission = 0x772610;   // lifted
inline constexpr uint32_t closeMenus = 0x4DB190;   // lifted
inline constexpr uint32_t leaveSession = 0x4CCCC0;   // lifted
inline constexpr uint32_t showTitle = 0x4C9A70;   // lifted
inline constexpr uint32_t clearUnitLinks = 0x4BF8E0;   // lifted
inline constexpr uint32_t setListener = 0xB0D7B0;   // lifted
inline constexpr uint32_t createUnit = 0x46DC10;   // lifted
inline constexpr uint32_t shareUnits = 0x4C3840;   // lifted
inline constexpr uint32_t makeUnitWarning = 0x973BA0;   // lifted
inline constexpr uint32_t makeTextWarning = 0x975AC0;   // lifted
inline constexpr uint32_t makeConfirmWarning = 0x975540;   // lifted
inline constexpr uint32_t reportWarning = 0x9763E0;   // lifted
inline constexpr uint32_t takeFromList = 0x96C280;   // lifted
inline constexpr uint32_t variantsOf = 0x8EC460;   // lifted
inline constexpr uint32_t pickVariant = 0x979B50;   // lifted
inline constexpr uint32_t nameOfUnitVoice = 0x97D650;   // lifted
inline constexpr uint32_t addClip = 0x976B00;   // lifted
inline constexpr uint32_t playVoice = 0x5BBC10;   // lifted
inline constexpr uint32_t playVoiceAt = 0x5BBDC0;   // lifted
inline constexpr uint32_t findVoice = 0x705E00;   // lifted
inline constexpr uint32_t quietUntil = 0x975C40;   // lifted
inline constexpr uint32_t raidSoundOf = 0x975D00;   // lifted
inline constexpr uint32_t startRaidSound = 0x96C070;   // lifted
inline constexpr uint32_t isSmallBoat = 0x827F70;   // lifted; this = class of the unit
inline constexpr uint32_t listenersOf = 0x980150;   // lifted; map[channel] -> Tree*
inline constexpr uint32_t endLink = 0x4B7EF0;   // lifted
inline constexpr uint32_t openFile = 0xBF838E;   // lifted
inline constexpr uint32_t seekFile = 0xBFB72B;   // lifted
inline constexpr uint32_t placeInFile = 0xBFB636;   // lifted
inline constexpr uint32_t readFromFile = 0xBFB483;   // lifted
inline constexpr uint32_t closeFile = 0xBF8081;   // lifted
inline constexpr uint32_t optionsPath = 0x8D5150;   // lifted; (String* out)
inline constexpr uint32_t highestShaderModel = 0xB200B0;   // lifted
inline constexpr uint32_t listAntialias = 0xB295C0;   // lifted
inline constexpr uint32_t listFiles = 0x886280;   // lifted
inline constexpr uint32_t openScanner = 0xBEF2E0;   // lifted
inline constexpr uint32_t endScanner = 0xBEF220;   // lifted
inline constexpr uint32_t peekWord = 0xBEE8E0;   // lifted
inline constexpr uint32_t takeWord = 0xBEE800;   // lifted
inline constexpr uint32_t scanText = 0xBEF020;   // lifted
inline constexpr uint32_t hintsOwner = 0x4C1E90;   // lifted; () -> object
inline constexpr uint32_t clearBits = 0x5F6190;   // lifted
inline constexpr uint32_t appendBit = 0x49F2D0;   // lifted
inline constexpr uint32_t sendGameSetup = 0x773860;   // lifted
inline constexpr uint32_t needUnitClass = 0x95BA60;   // lifted
inline constexpr uint32_t addToStock = 0x46BE90;   // lifted
inline constexpr uint32_t isFixed = 0x9FE0B0;   // lifted
inline constexpr uint32_t slotOfClass = 0x617030;   // lifted
inline constexpr uint32_t expireModifier = 0x8E8C30;   // lifted
inline constexpr uint32_t messagePowerup = 0x8E6E00;   // lifted
inline constexpr uint32_t messageModifier = 0x8E6FB0;   // lifted
inline constexpr uint32_t messageModifierEnd = 0x7658C0;   // lifted
inline constexpr uint32_t sendToAll = 0x76A9F0;   // lifted
inline constexpr uint32_t resetControls = 0x8D4820;   // lifted
inline constexpr uint32_t resetGameSettings = 0x8D41C0;   // lifted
inline constexpr uint32_t writeSettings = 0x8D64A0;   // lifted
inline constexpr uint32_t checkpoints = 0x425C20;   // lifted
inline constexpr uint32_t refreshCheckpoint = 0x4374F0;   // lifted
inline constexpr uint32_t clearCheckpoint = 0x437C70;   // lifted
inline constexpr uint32_t saveNow = 0x4389F0;   // lifted
inline constexpr uint32_t writeOthers = 0x437C60;   // lifted
inline constexpr uint32_t closeScripts = 0xB65E80;   // lifted
inline constexpr uint32_t openScripts = 0xB6A020;   // lifted
inline constexpr uint32_t runText = 0xB65EF0;   // lifted
inline constexpr uint32_t constructScripts = 0xB66BD0;   // lifted
inline constexpr uint32_t endScripts = 0xB669A0;   // lifted
inline constexpr uint32_t runFile = 0xB69D40;   // lifted
inline constexpr uint32_t storageBase = 0xBD47B0;   // lifted
inline constexpr uint32_t storageBaseEnd = 0xBD4270;   // lifted
inline constexpr uint32_t pack = 0xBC9610;   // lifted
inline constexpr uint32_t unpack = 0xBC94D0;   // lifted
inline constexpr uint32_t unitClasses = 0x437F50;   // lifted
inline constexpr uint32_t unitClass = 0x964790;   // lifted
inline constexpr uint32_t translate = 0xA9FAD0;   // lifted
inline constexpr uint32_t appendText = 0xBD49B0;   // lifted
inline constexpr uint32_t writeToFile = 0xBFB08B;   // lifted
inline constexpr uint32_t afterStorage = 0x6ADB50;   // lifted; (function) calls it when the storage is ready
inline constexpr uint32_t storageWriteTwo = 0xBD3DC0;   // lifted
inline constexpr uint32_t storageWriteOne = 0xBD3E10;   // lifted
inline constexpr uint32_t storageRead = 0xBD3D70;   // lifted
inline constexpr uint32_t settingsRead = 0x8D79A0;   // lifted
inline constexpr uint32_t storageCheckAgain = 0xBD3450;   // lifted
inline constexpr uint32_t inputSettings = 0x5547D0;   // lifted
inline constexpr uint32_t readKeyboard = 0x6ABA50;   // lifted
inline constexpr uint32_t writeKeyboard = 0x6A51C0;   // lifted
inline constexpr uint32_t writeOptionsText = 0x8D6170;   // lifted; options.txt, read by the game before there is a profile
inline constexpr uint32_t setXboxCompatible = 0x8D44C0;   // lifted
inline constexpr uint32_t settingsWritten = 0x7FA220;   // lifted
inline constexpr uint32_t profileWritten = 0x7F8920;   // lifted
inline constexpr uint32_t profileRead = 0x7FEFE0;   // lifted
inline constexpr uint32_t valueType = 0xB65F80;   // lifted
inline constexpr uint32_t valueAssign = 0xB67690;   // lifted
inline constexpr uint32_t yesNo = 0xB66250;   // lifted
inline constexpr uint32_t setTableAtName = 0xB67580;   // lifted
inline constexpr uint32_t setTableAtIndex = 0xB66670;   // lifted
inline constexpr uint32_t setNumberAtName = 0xB67400;   // lifted
inline constexpr uint32_t setNumberAtIndex = 0xB66580;   // lifted
inline constexpr uint32_t setYesNoAtIndex = 0xB66530;   // lifted
inline constexpr uint32_t firstPair = 0xB67080;   // lifted
inline constexpr uint32_t nextPair = 0xB67190;   // lifted
inline constexpr uint32_t pairsOver = 0xB66420;   // lifted
inline constexpr uint32_t isWhole = 0xB66A60;   // lifted
inline constexpr uint32_t asUserdata = 0xB662D0;   // lifted
inline constexpr uint32_t asPointer = 0xB662E0;   // lifted
inline constexpr uint32_t setTextAtName = 0xB66790;   // lifted
inline constexpr uint32_t setTextAtIndex = 0xB66740;   // lifted
inline constexpr uint32_t setNilAtName = 0xB67350;   // lifted
inline constexpr uint32_t setValueAtName = 0xB675D0;   // lifted
inline constexpr uint32_t setValueAtIndex = 0xB666C0;   // lifted
inline constexpr uint32_t setUserdataAtName = 0xB67530;   // lifted
inline constexpr uint32_t setUserdataAtIndex = 0xB66620;   // lifted
}  // namespace mission
namespace lua {
inline constexpr uint32_t end = 0xB67700;   // lifted
inline constexpr uint32_t globals = 0xB67980;   // lifted; (state, out)
inline constexpr uint32_t byName = 0xB67800;   // lifted
inline constexpr uint32_t byIndex = 0xB67720;   // lifted
inline constexpr uint32_t text = 0xB662B0;   // lifted
inline constexpr uint32_t setBool = 0xB673A0;   // lifted
inline constexpr uint32_t byText = 0xB67910;   // lifted
inline constexpr uint32_t byString = 0xB678E0;   // lifted
inline constexpr uint32_t push = 0xB663D0;   // lifted
inline constexpr uint32_t pushNil = 0xB66430;   // lifted
}  // namespace lua
namespace saved {
inline constexpr uint32_t data = 0x9238A0;   // lifted
inline constexpr uint32_t appendLua = 0x442220;   // lifted
inline constexpr uint32_t enterKey = 0xBD8E20;   // lifted
inline constexpr uint32_t readField = 0xBD6830;   // lifted
inline constexpr uint32_t leaveKey = 0xBD7A20;   // lifted
inline constexpr uint32_t endReader = 0x441A20;   // lifted
inline constexpr uint32_t writeEntity = 0x924D90;   // lifted
inline constexpr uint32_t writeFlight = 0x6E6E80;   // lifted
inline constexpr uint32_t writeBomb = 0x6E0F40;   // lifted
inline constexpr uint32_t writeTurningGun = 0x85A130;   // lifted
inline constexpr uint32_t loadEntities = 0x9721C0;   // lifted
inline constexpr uint32_t loadNumbers = 0x9722D0;   // lifted
}  // namespace saved
namespace bomb {
inline constexpr uint32_t step = 0x6E1300;   // lifted
inline constexpr uint32_t activate = 0x6E2E10;   // lifted
inline constexpr uint32_t launch = 0x6E16D0;   // lifted
}  // namespace bomb
namespace shotClass {
inline constexpr uint32_t cache = 0x6E9B70;   // lifted; the loaded shot classes by Bullets id
inline constexpr uint32_t resizeCache = 0x6E86F0;   // lifted
inline constexpr uint32_t makeBullet = 0x6E8320;   // lifted; Lua Type Bullet and Artillery (0xD4 bytes)
inline constexpr uint32_t makeKamikaze = 0x6EA200;   // lifted; 0xD4 bytes
inline constexpr uint32_t makeBomb = 0x6EA260;   // lifted; 0xD8 bytes
inline constexpr uint32_t makeTorpedo = 0x6EA4F0;   // lifted; 0xFC bytes
inline constexpr uint32_t makeDepthCharge = 0x6EA3A0;   // lifted; 0xF8 bytes
inline constexpr uint32_t makeDummyTarget = 0x6EA6B0;   // lifted; 0xE4 bytes
inline constexpr uint32_t makeDummyKamikazePlane = 0x6EA7F0;   // lifted; 0xE0 bytes
inline constexpr uint32_t makeDummySubmarine = 0x6EA870;   // lifted; 0xE0 bytes
inline constexpr uint32_t makeParatrooper = 0x6EA720;   // lifted; 0x100 bytes
inline constexpr uint32_t makeFlak = 0x6EA470;   // lifted; 0xDC bytes
inline constexpr uint32_t makeRocket = 0x6EA330;   // lifted; 0xE8 bytes
inline constexpr uint32_t makeWaterMine = 0x6EA5E0;   // lifted; 0xEC bytes
inline constexpr uint32_t rangeOf = 0x6E9890;   // lifted
}  // namespace shotClass
namespace score {
inline constexpr uint32_t hit = 0x915F20;   // lifted
inline constexpr uint32_t ofKind = 0x90E740;   // lifted
inline constexpr uint32_t settings = 0x432650;   // lifted
}  // namespace score
namespace ordnance {
inline constexpr uint32_t construct = 0x77EED0;   // lifted
inline constexpr uint32_t leaves = 0x6E29C0;   // lifted; what the basic kind does when it leaves the world
}  // namespace ordnance
namespace step {
inline constexpr uint32_t construct = 0x875890;   // lifted; the fixed-step part of an object
inline constexpr uint32_t move = 0x876020;   // lifted
}  // namespace step
namespace weaponPart {
inline constexpr uint32_t construct = 0x87B670;   // lifted
}  // namespace weaponPart
namespace bullet {
inline constexpr uint32_t construct = 0x6E7B00;   // lifted
}  // namespace bullet
namespace deviceClass {
inline constexpr uint32_t construct = 0x87C640;   // lifted
}  // namespace deviceClass
namespace planeClass {
inline constexpr uint32_t construct = 0x7D1E50;   // lifted
}  // namespace planeClass
namespace shipClass {
inline constexpr uint32_t construct = 0x963380;   // lifted
inline constexpr uint32_t navigationGroup570 = 0x82ADC0;   // lifted; name from the decompile
}  // namespace shipClass
namespace reader {
inline constexpr uint32_t word = 0x428D30;   // lifted
inline constexpr uint32_t float32 = 0x4293F0;   // lifted
inline constexpr uint32_t bits = 0x428E30;   // lifted
}  // namespace reader
namespace catapult {
inline constexpr uint32_t beginLaunch = 0x6EC070;   // lifted
}  // namespace catapult
namespace movie {
inline constexpr uint32_t newAction = 0x465B60;   // lifted
}  // namespace movie
namespace sight {
inline constexpr uint32_t hasPoints = 0x862C00;   // lifted
}  // namespace sight
namespace submarine {
inline constexpr uint32_t deckGunCanFire = 0x8527A0;   // lifted
inline constexpr uint32_t tubesCanFire = 0x8527E0;   // lifted
inline constexpr uint32_t isLow = 0x852860;   // lifted; ? near the surface
inline constexpr uint32_t setJointState = 0xC47FF0;   // lifted
}  // namespace submarine
namespace commander {
inline constexpr uint32_t allowTorpedoes = 0x861D70;   // lifted
inline constexpr uint32_t allowArtillery = 0x861CD0;   // lifted
inline constexpr uint32_t allowAntiAir = 0x861D20;   // lifted
inline constexpr uint32_t allowDepthCharges = 0x861DC0;   // lifted
}  // namespace commander
namespace widget {
inline constexpr uint32_t setText = 0xABBE50;   // lifted
inline constexpr uint32_t place = 0xAA6750;   // lifted
inline constexpr uint32_t recompose = 0xAA7220;   // lifted
inline constexpr uint32_t refreshBounds = 0xAA70E0;   // lifted
inline constexpr uint32_t findChild = 0xAA7E00;   // lifted
inline constexpr uint32_t clone = 0xAAB4C0;   // lifted
inline constexpr uint32_t setLocalPlace = 0xAA7DC0;   // lifted
inline constexpr uint32_t setPlace = 0xAA8240;   // lifted
inline constexpr uint32_t setTextSource = 0xABAED0;   // lifted
}  // namespace widget
namespace listbox {
inline constexpr uint32_t selectedRow = 0xA9C920;   // lifted
inline constexpr uint32_t selectRow = 0xA9C7C0;   // lifted
inline constexpr uint32_t rowData = 0xA9C990;   // lifted
}  // namespace listbox
namespace gui {
inline constexpr uint32_t managerOf = 0x4C12B0;   // lifted
inline constexpr uint32_t textureOf = 0xAA2660;   // lifted; thiscall on the gui manager (name, float area[4] out, Vec2 size out, float scale) -> the texture of a picture of an atlas
inline constexpr uint32_t removePage = 0xAA31F0;   // lifted
inline constexpr uint32_t addPage = 0x4D6790;   // lifted
inline constexpr uint32_t setMenuInput = 0x4D6410;   // lifted
inline constexpr uint32_t beginWait = 0xAA0F70;   // lifted; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t setWaitInput = 0xAA0E00;   // lifted; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t endWait = 0xAA2B80;   // lifted; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t addWorker = 0xAA4040;   // lifted; (manager, worker, function, worker, 0x19)
}  // namespace gui
namespace screen {
inline constexpr uint32_t commitVisibility = 0x4F83B0;   // lifted
inline constexpr uint32_t open = 0x4CC460;   // lifted
inline constexpr uint32_t recaptureScroller = 0x6833F0;   // lifted
}  // namespace screen
namespace observer {
inline constexpr uint32_t end = 0x695870;   // lifted
}  // namespace observer
namespace game {
inline constexpr uint32_t setHintPause = 0x4D94F0;   // lifted
inline constexpr uint32_t setPause = 0x4D95F0;   // lifted
}  // namespace game
namespace sound {
inline constexpr uint32_t requests = 0x4C1B90;   // lifted
}  // namespace sound
namespace hud {
inline constexpr uint32_t project = 0x638E50;   // lifted
inline constexpr uint32_t projectArrow = 0x638C60;   // lifted
inline constexpr uint32_t bounds = 0x63A6C0;   // lifted
inline constexpr uint32_t addUnitMarker = 0x6430C0;   // lifted
inline constexpr uint32_t freeArrow = 0x640860;   // lifted
inline constexpr uint32_t showArrow = 0x639230;   // lifted
inline constexpr uint32_t emitBox = 0x63C620;   // lifted
inline constexpr uint32_t emitPointer = 0x63D1E0;   // lifted
inline constexpr uint32_t updateLead = 0x640A20;   // lifted
inline constexpr uint32_t playerUnit = 0x4B4B00;   // lifted
inline constexpr uint32_t isTarget = 0x8DDF90;   // lifted
inline constexpr uint32_t targetOrder = 0x8DD240;   // lifted
inline constexpr uint32_t clamp = 0x638B90;   // lifted
inline constexpr uint32_t iconOfUnit = 0x59CB90;   // lifted
inline constexpr uint32_t isNear = 0x639810;   // lifted
inline constexpr uint32_t awards = 0x4E1CA0;   // lifted
inline constexpr uint32_t stopBeforeLeaving = 0x68AB30;   // lifted
inline constexpr uint32_t collapseOverlays = 0x68AB80;   // lifted
inline constexpr uint32_t pushScreen54 = 0x59DA80;   // lifted; hud screen 0x54; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t makeSelectable = 0x6485A0;   // lifted; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t closeScreenD8 = 0x5FD890;   // lifted; (screen 0xD8, 0, 1); ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t waitWorker = 0x60D650;   // lifted; the function the wait screen hands to gui::addWorker
}  // namespace hud
namespace side {
inline constexpr uint32_t nameFor = 0x803DC0;   // lifted
inline constexpr uint32_t relation = 0x803CE0;   // lifted
}  // namespace side
namespace binoculars {
inline constexpr uint32_t update = 0x51F330;   // lifted
inline constexpr uint32_t reset = 0x51E8E0;   // lifted
}  // namespace binoculars
namespace hints {
inline constexpr uint32_t clear = 0x68EA00;   // lifted
}  // namespace hints
namespace voice {
inline constexpr uint32_t state = 0x7027B0;   // lifted
inline constexpr uint32_t stop = 0x7026F0;   // lifted
}  // namespace voice
namespace limbo {
inline constexpr uint32_t askReturnKey = 0x565D80;   // lifted; asks for the key that brings him back
}  // namespace limbo
namespace periscope {
inline constexpr uint32_t releaseUnit = 0x6506E0;   // lifted; lets the unit go
}  // namespace periscope
namespace sky {
inline constexpr uint32_t sunFlares = 0x452B80;   // lifted; the flares of the sun
}  // namespace sky
namespace unitPick {
inline constexpr uint32_t cycleTarget = 0x526720;   // port; HudUnitPickScreen_CycleTarget (right click): the attack order that weapons/parts/target_pick.h gives for X
inline constexpr uint32_t push = 0x5251C0;   // lifted
}  // namespace unitPick
namespace screens {
inline constexpr uint32_t showOnLevel3 = 0x4F8670;   // lifted; a 0-ended list of screens shown on level 3
inline constexpr uint32_t openList = 0x4D8B70;   // lifted; (game, screens ..., 0); ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t clearLevel3 = 0x4F85D0;   // lifted; ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t closeList = 0x4D8AE0;   // lifted; (game, 0); ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t restoreLevel = 0x4F8390;   // lifted; (level in ecx, list in edx): table 0xE18CE8 + 16 x level
}  // namespace screens
namespace powerups {
inline constexpr uint32_t refresh = 0x61B0F0;   // lifted
inline constexpr uint32_t targetOf = 0x8E45D0;   // lifted
inline constexpr uint32_t use = 0x8EADA0;   // lifted
inline constexpr uint32_t hide = 0x611BF0;   // lifted
}  // namespace powerups
namespace support {
inline constexpr uint32_t hide = 0x652B60;   // lifted
}  // namespace support
namespace movieCamera {
inline constexpr uint32_t follow = 0x5CD1A0;   // lifted; (screen, unit)
inline constexpr uint32_t make = 0x5CC170;   // lifted; makes the camera
}  // namespace movieCamera
namespace screenList {
inline constexpr uint32_t assign = 0x4F81D0;   // lifted
}  // namespace screenList
namespace byteList {
inline constexpr uint32_t assign = 0x4D3740;   // lifted
}  // namespace byteList
namespace pause {
inline constexpr uint32_t leave = 0x4C9680;   // lifted
}  // namespace pause
namespace tacticalSheet {
inline constexpr uint32_t turnPage = 0x67AFD0;   // lifted; on the page actions 0x4A / 0x4B
}  // namespace tacticalSheet
namespace inputDevices {
inline constexpr uint32_t takeInUse = 0xA91620;   // lifted; (devices, class, place)
}  // namespace inputDevices
namespace application {
inline constexpr uint32_t window = 0xBEC230;   // lifted; (application) -> HWND
}  // namespace application
namespace xinput {
inline constexpr uint32_t getState = 0xC2F166;   // lifted; stdcall(user, XINPUT_STATE*)
inline constexpr uint32_t setState = 0xC2F16C;   // lifted; stdcall(user, XINPUT_VIBRATION*)
}  // namespace xinput
namespace mouse {
inline constexpr uint32_t updateButtonHistory = 0xA99E90;   // lifted; (mouse): double clicks
}  // namespace mouse
namespace binding {
inline constexpr uint32_t assign = 0xA931A0;   // lifted; (binding, from)
inline constexpr uint32_t end = 0xA93070;   // lifted; (binding): destructor
inline constexpr uint32_t copy = 0xA93100;   // lifted; (place, from): copy constructor
inline constexpr uint32_t reserve = 0xA93220;   // lifted; (array of bindings, capacity)
}  // namespace binding
namespace words {
inline constexpr uint32_t resize = 0x696E70;   // lifted; (array of u32, count)
inline constexpr uint32_t reserve = 0x696D80;   // lifted; (array of u32, capacity)
}  // namespace words
namespace guids {
inline constexpr uint32_t put = 0xA97880;   // lifted; fastcall(place, 1; from, vector, from, tag): std::vector<GUID> construct in place
inline constexpr uint32_t insert = 0xA97F10;   // lifted; (vector; out where, vector, at, from): std::vector<GUID>::_Insert_n
}  // namespace guids
namespace inputSettings {
inline constexpr uint32_t ofDevice = 0x55C110;   // lifted; (map of the settings, device) -> the settings of a device
}  // namespace inputSettings
namespace events {
inline constexpr uint32_t reportFire = 0x983780;   // lifted
inline constexpr uint32_t reportWater = 0x9832F0;   // lifted
inline constexpr uint32_t reportRepairChoice = 0x983C10;   // lifted
inline constexpr uint32_t reportHealth = 0x986B00;   // lifted
inline constexpr uint32_t reportBorder = 0x982120;   // lifted
inline constexpr uint32_t countRepair = 0x914100;   // lifted
inline constexpr uint32_t countLeaving = 0x90EBF0;   // lifted
}  // namespace events
namespace u16Vector {
inline constexpr uint32_t pushBack = 0x7265E0;   // lifted; (vector of u16, const u16*)
}  // namespace u16Vector
namespace shipUnit {
inline constexpr uint32_t endControl = 0x4BCA80;   // lifted
inline constexpr uint32_t releaseModel = 0x878F80;   // lifted
}  // namespace shipUnit
namespace hullBody {
inline constexpr uint32_t leakAt = 0x74F090;   // lifted
inline constexpr uint32_t movePart = 0x92D620;   // lifted
inline constexpr uint32_t bodyVelocity = 0x92D6A0;   // lifted
inline constexpr uint32_t detachPart = 0x934150;   // lifted
inline constexpr uint32_t detachAllParts = 0x935C70;   // lifted
inline constexpr uint32_t breakInTwo = 0x935D30;   // lifted
inline constexpr uint32_t clearHullShape = 0x92BD30;   // lifted
inline constexpr uint32_t breakPeriscope = 0x9373C0;   // lifted
inline constexpr uint32_t mendPeriscope = 0x92BEC0;   // lifted
inline constexpr uint32_t forgetPieces = 0x4A5AA0;   // lifted
inline constexpr uint32_t firstShape = 0xC31DC0;   // lifted
inline constexpr uint32_t addGroups = 0xC47F90;   // lifted
inline constexpr uint32_t removeGroups = 0xC47F60;   // lifted
inline constexpr uint32_t referenceSpeed = 0x80FC30;   // lifted
}  // namespace hullBody
namespace base {
inline constexpr uint32_t nearestLandingPlace = 0x6F2C30;   // lifted
inline constexpr uint32_t takeLandingPlace = 0x6F2A50;   // lifted
inline constexpr uint32_t stepDock = 0x809C10;   // lifted
inline constexpr uint32_t dockAround = 0x809C50;   // lifted
inline constexpr uint32_t sendTorpedoStock = 0x80FE10;   // lifted
}  // namespace base
namespace border {
inline constexpr uint32_t isFarOutside = 0x59C9B0;   // lifted
inline constexpr uint32_t leavesOnItsOwn = 0x811F50;   // lifted
inline constexpr uint32_t exitAt = 0x489C40;   // lifted
}  // namespace border
namespace failure {
inline constexpr uint32_t unitHasFailure = 0x953E60;   // lifted
inline constexpr uint32_t jamEngine = 0x93BD80;   // lifted
inline constexpr uint32_t sectionOf = 0x876E20;   // lifted
inline constexpr uint32_t startExplosionTask = 0x818110;   // lifted; (task, vehicle part, node, x, y, z, a, b, c)
inline constexpr uint32_t explosionNode = 0x8782A0;   // lifted; (ship, part, section) -> the node the explosion task follows
}  // namespace failure
namespace sceneFile {
inline constexpr uint32_t writeShip = 0x818340;   // lifted
inline constexpr uint32_t handleShipMessage = 0x821E80;   // lifted
inline constexpr uint32_t catapultNeedsSurface = 0x8522C0;   // lifted
}  // namespace sceneFile
namespace gunGroups {
inline constexpr uint32_t first = 0x952080;   // lifted; (unit, categories, place): the first gun of these categories
inline constexpr uint32_t atEnd = 0x952140;   // lifted; (unit, categories, place)
inline constexpr uint32_t next = 0x9520E0;   // lifted; (unit, categories, place)
}  // namespace gunGroups
namespace worldList {
inline constexpr uint32_t leaveListsOfBuilding = 0x6D3620;   // lifted
}  // namespace worldList
namespace scriptArgs {
inline constexpr uint32_t toInteger = 0xB66290;   // lifted; (LuaObject)
inline constexpr uint32_t argument = 0xB677E0;   // lifted; (arguments, out LuaObject, i)
inline constexpr uint32_t toNumber = 0xB66270;   // lifted; (LuaObject)
inline constexpr uint32_t setField = 0xB67460;   // lifted; (table, key, value)
inline constexpr uint32_t thisTableOf = 0x927B40;   // lifted; (unit, out LuaObject): the script table of the unit
}  // namespace scriptArgs
namespace unitClass {
inline constexpr uint32_t byNumber = 0x964790;   // lifted; (number in ecx, 1 in edx = made when missing): the VehicleClass; the DummyKamikazePlane class reads its vehicle so (6FF1E5)
}  // namespace unitClass
namespace rocket {
inline constexpr uint32_t airStep = 0x80A000;   // lifted; Rocket_AirStep(seconds), thiscall on the rocket (0x498 bytes, Flight at +310h): motor, homing of plane rockets (Homing at +468h), proximity fuze
inline constexpr uint32_t fire = 0x80ADE0;   // lifted; RocketClass slot 8 (thiscall on the class): makes the rocket object (ctor 80AB40), its party at +54h, class at +314h
}  // namespace rocket
namespace unitLife {
inline constexpr uint32_t destructShip = 0x81F3A0;   // lifted
inline constexpr uint32_t constructBuilding = 0x95CC90;   // lifted
inline constexpr uint32_t constructAirBase = 0x6CAC00;   // lifted
inline constexpr uint32_t destructAirBase = 0x6CA410;   // lifted
inline constexpr uint32_t removeUnit = 0x926C80;   // lifted
inline constexpr uint32_t leaveGroup = 0x77C980;   // lifted
inline constexpr uint32_t reportDeath = 0x986480;   // lifted
inline constexpr uint32_t unitsLock = 0x4C1570;   // lifted
inline constexpr uint32_t shipBody = 0x939CB0;   // lifted
inline constexpr uint32_t submarineBody = 0x939F20;   // lifted
inline constexpr uint32_t landingShipBody = 0x939F40;   // lifted
inline constexpr uint32_t showDamage = 0x958A30;   // lifted
inline constexpr uint32_t hasBreakPointsA = 0x92BEA0;   // lifted; ? first of the two tests of hasBreakPoints
inline constexpr uint32_t hasBreakPointsB = 0x92BE90;   // lifted; ? second of the two tests of hasBreakPoints
inline constexpr uint32_t sendBreakUp = 0x761310;   // lifted
}  // namespace unitLife
namespace place {
inline constexpr uint32_t turnTo = 0x47F200;   // lifted
inline constexpr uint32_t sendHeading = 0x7EDEB0;   // lifted
}  // namespace place
namespace role {
inline constexpr uint32_t toBeShown = 0x77EDF0;   // lifted
}  // namespace role
namespace shipPlanes {
inline constexpr uint32_t launchPlane = 0x8141E0;   // lifted
}  // namespace shipPlanes
namespace shipAi {
inline constexpr uint32_t setDesiredHeading = 0x9E0040;   // lifted; name from the decompile
inline constexpr uint32_t setHeadingAndDropPath = 0x9DFF40;   // lifted; name from the decompile
inline constexpr uint32_t setDesiredSteering = 0x9DFFB0;   // lifted; name from the decompile
inline constexpr uint32_t setDepthLevel = 0x8528B0;   // lifted
inline constexpr uint32_t torpedoWarning = 0x977690;   // lifted
inline constexpr uint32_t collisionWarning = 0x977820;   // lifted
inline constexpr uint32_t refreshZones = 0x415970;   // lifted
}  // namespace shipAi
namespace avoidZoneGroup {
inline constexpr uint32_t zoneContainingPoint = 0x4178F0;   // lifted; name from the decompile
}  // namespace avoidZoneGroup
namespace passSideMessage {
inline constexpr uint32_t construct = 0x9D66B0;   // lifted; name from the decompile
}  // namespace passSideMessage
namespace circle2f {
inline constexpr uint32_t tangentChord = 0x4F3970;   // lifted; name from the decompile
inline constexpr uint32_t intersections = 0x4F47B0;   // lifted; name from the decompile
}  // namespace circle2f
namespace unitInstance {
inline constexpr uint32_t weaponDirectorDirect = 0x80E160;   // lifted; name from the decompile
inline constexpr uint32_t applyHitRecord = 0x8777D0;   // lifted; name from the decompile
inline constexpr uint32_t initHealthAndParts = 0x87BCC0;   // lifted; name from the decompile
}  // namespace unitInstance
namespace avoidZoneSegmentList {
inline constexpr uint32_t setLayerAndClear = 0x419FA0;   // lifted; name from the decompile
inline constexpr uint32_t refillFromManager = 0x4224C0;   // lifted; name from the decompile
}  // namespace avoidZoneSegmentList
namespace physics {
inline constexpr uint32_t wakeThing = 0x923840;   // lifted
inline constexpr uint32_t matrixToPart = 0xB6E0D0;   // lifted
inline constexpr uint32_t setLocalBox = 0x98A920;   // lifted
inline constexpr uint32_t putInTree = 0x98BA10;   // lifted
inline constexpr uint32_t readNumber = 0xBE9A80;   // lifted
inline constexpr uint32_t readFloat = 0xBE9A60;   // lifted
inline constexpr uint32_t startResource = 0xB868B0;   // lifted
inline constexpr uint32_t endResource = 0xB86890;   // lifted
inline constexpr uint32_t endHull = 0xC37450;   // lifted
inline constexpr uint32_t moveSpeeds = 0xC41550;   // lifted
inline constexpr uint32_t movePlaces = 0xC5B1B0;   // lifted
inline constexpr uint32_t setSpeed = 0xC37E50;   // port; physics world.cpp set_speed; wakes the body
inline constexpr uint32_t setSpin = 0xC37E20;   // port; physics world.cpp set_spin; wakes the body
inline constexpr uint32_t addForce = 0xC35360;   // port; physics world.cpp add_force; wakes the body
inline constexpr uint32_t addTorque = 0xC35330;   // port; physics world.cpp add_torque; wakes the body
inline constexpr uint32_t meetAll = 0x723840;   // lifted
}  // namespace physics
namespace shape {
inline constexpr uint32_t setFlag = 0xC48050;   // lifted; ? (shape, 0) when the hull shape is cleared
}  // namespace shape
namespace seenBy {
inline constexpr uint32_t secondsSinceContact = 0x779AD0;   // lifted; ? heardLately: < 3 s
}  // namespace seenBy
namespace object {
inline constexpr uint32_t fieldAt8Accessor = 0xC32000;   // lifted; name from the decompile
}  // namespace object
namespace fort {
inline constexpr uint32_t setMasterHealth = 0x877B90;   // lifted; (master, health)
}  // namespace fort
namespace commandRegistry {
inline constexpr uint32_t findByName = 0x467170;   // lifted; name from the decompile
}  // namespace commandRegistry
namespace unitGameObject {
inline constexpr uint32_t destruct = 0x959940;   // lifted; name from the decompile
}  // namespace unitGameObject
namespace stationaryProp {
inline constexpr uint32_t construct = 0x748A40;   // lifted; name from the decompile
}  // namespace stationaryProp
namespace entityGroup {
inline constexpr uint32_t killMembersVector = 0x742210;   // lifted; name from the decompile
}  // namespace entityGroup
namespace shipyard {
inline constexpr uint32_t firstLiveHangarObject = 0x845750;   // lifted; name from the decompile
inline constexpr uint32_t changeSlotClass = 0x844D60;   // lifted; name from the decompile
inline constexpr uint32_t changeSlotEquipment = 0x8436F0;   // lifted; name from the decompile
inline constexpr uint32_t launchSlot = 0x846D90;   // lifted; name from the decompile
inline constexpr uint32_t applySpawnMessage = 0x8437D0;   // lifted; name from the decompile
}  // namespace shipyard
namespace stl {
inline constexpr uint32_t vectorShipyardSlotsTidy = 0x8468F0;   // lifted; name from the decompile
inline constexpr uint32_t vectorShipyardHangarsTidy = 0x8468A0;   // lifted; name from the decompile
inline constexpr uint32_t vectorShipyardStockTidy = 0x846850;   // lifted; name from the decompile
}  // namespace stl
namespace repairZoneArea {
inline constexpr uint32_t contains = 0x809A80;   // lifted; name from the decompile
}  // namespace repairZoneArea
namespace classEntity {
inline constexpr uint32_t setClass = 0x47B9E0;   // lifted; name from the decompile
}  // namespace classEntity
namespace landingShip {
inline constexpr uint32_t mayLand = 0x8128E0;   // lifted; (boat, 0)
inline constexpr uint32_t wreck = 0x824B60;   // lifted; ?
}  // namespace landingShip
namespace unitMessage {
inline constexpr uint32_t hullImpactEffectConstruct = 0x80FF80;   // lifted; name from the decompile
inline constexpr uint32_t addHullTorqueConstruct = 0x80FFD0;   // lifted; name from the decompile
inline constexpr uint32_t setFireOrWaterDamageConstruct = 0x80FA50;   // lifted; name from the decompile
}  // namespace unitMessage
namespace shipSystems {
inline constexpr uint32_t rollComponentFailure = 0x93BED0;   // lifted; name from the decompile
inline constexpr uint32_t sinkGridEffects = 0x933DA0;   // lifted; name from the decompile
inline constexpr uint32_t sinkSprayEffect = 0x933BB0;   // lifted; name from the decompile
}  // namespace shipSystems
namespace hitMarks {
inline constexpr uint32_t add = 0x64B170;   // lifted; (marks, attacker place)
}  // namespace hitMarks
namespace sessionMessage {
inline constexpr uint32_t landAtPadConstruct = 0x749D90;   // lifted; name from the decompile
inline constexpr uint32_t landingshipopenConstruct = 0x749AA0;   // lifted; name from the decompile
inline constexpr uint32_t landforteffectConstruct = 0x744870;   // lifted; name from the decompile
}  // namespace sessionMessage
namespace buildingPad {
inline constexpr uint32_t setOccupant = 0x6AC490;   // lifted; name from the decompile
}  // namespace buildingPad
namespace landingTroopManager {
inline constexpr uint32_t launchTroops = 0x4A4520;   // lifted; name from the decompile
}  // namespace landingTroopManager
namespace manager21D0 {
inline constexpr uint32_t clearEntryActive = 0x48CB30;   // lifted; name from the decompile
}  // namespace manager21D0
namespace missionEvents {
inline constexpr uint32_t reportShipLanded = 0x986820;   // lifted; name from the decompile
}  // namespace missionEvents
namespace unitAiOrderSlot {
inline constexpr uint32_t copy = 0x811D10;   // lifted; name from the decompile
}  // namespace unitAiOrderSlot
namespace unitController {
inline constexpr uint32_t applySteering = 0x92E8C0;   // lifted; name from the decompile
}  // namespace unitController
namespace unitWake {
inline constexpr uint32_t appendSample = 0x810190;   // lifted; name from the decompile
}  // namespace unitWake
namespace submarineUnit {
inline constexpr uint32_t stepAirSupply = 0x855250;   // lifted; name from the decompile
inline constexpr uint32_t stepCrushDepthDamage = 0x8551C0;   // lifted; name from the decompile
}  // namespace submarineUnit
namespace repair {
inline constexpr uint32_t stepA = 0x93C860;   // lifted; ? first of the four repair steps
inline constexpr uint32_t stepB = 0x93C520;   // lifted; ?
inline constexpr uint32_t stepC = 0x93C120;   // lifted; ?
inline constexpr uint32_t stepD = 0x93C210;   // lifted; ?
}  // namespace repair
namespace repairTask {
inline constexpr uint32_t update = 0x93CA20;   // lifted; name from the decompile
}  // namespace repairTask
namespace reconList {
inline constexpr uint32_t pushBack = 0x804C30;   // lifted; name from the decompile
inline constexpr uint32_t destroyPayloads = 0x804D20;   // lifted; name from the decompile
}  // namespace reconList
namespace scenePropertyBag {
inline constexpr uint32_t find = 0x8F2260;   // lifted; name from the decompile
inline constexpr uint32_t clone = 0x8F41F0;   // lifted; name from the decompile
}  // namespace scenePropertyBag
namespace modelInstance {
inline constexpr uint32_t setNumbering = 0x711BE0;   // lifted; name from the decompile
}  // namespace modelInstance
namespace unitOwnerEntity {
inline constexpr uint32_t activateAndRegister = 0x77F0E0;   // lifted; name from the decompile
}  // namespace unitOwnerEntity
namespace decals {
inline constexpr uint32_t newSet = 0x740FE0;   // lifted; ? (decal manager)
}  // namespace decals
namespace generatedModel {
inline constexpr uint32_t registerShadowFactor = 0x747560;   // lifted; name from the decompile
}  // namespace generatedModel
namespace cString {
inline constexpr uint32_t compareInsensitive = 0x438E10;   // lifted; name from the decompile
}  // namespace cString
namespace followObserverMember {
inline constexpr uint32_t destroy = 0x6CDD70;   // lifted; name from the decompile
}  // namespace followObserverMember
namespace airOpsHolder {
inline constexpr uint32_t takeoffLocalPoint = 0x6BEFF0;   // lifted; name from the decompile
}  // namespace airOpsHolder
namespace joint {
inline constexpr uint32_t frameA = 0xC32430;   // lifted; ? +0x24: anchor when it goes up
inline constexpr uint32_t anchor = 0xC357D0;   // lifted
inline constexpr uint32_t setAnchor = 0xC357B0;   // lifted
}  // namespace joint
namespace submarinePeriscopeDebris {
inline constexpr uint32_t step = 0x852970;   // lifted; name from the decompile
}  // namespace submarinePeriscopeDebris
namespace landingPoint {
inline constexpr uint32_t updatePaths = 0x6AC370;   // lifted; name from the decompile
}  // namespace landingPoint
namespace warningManager {
inline constexpr uint32_t reportCaptureShip = 0x977DA0;   // lifted; name from the decompile
}  // namespace warningManager
namespace landFort {
inline constexpr uint32_t setEffectAnchor = 0x745130;   // lifted; name from the decompile
}  // namespace landFort
}  // namespace fn
namespace var {                                                              // variables
inline constexpr uint32_t gameTime = 0xF876A4;   // seconds of the mission (mission, AI, weapons)
inline constexpr uint32_t clockA8 = 0xF876A8;   // ? the float after gameTime; turret noteAim (859830) stores it as the time of an aim
inline constexpr uint32_t stepNumber = 0xF876B0;   // fixed steps since the start (ai/ai/game_calls.h reads it as volatile uint32_t)
inline constexpr uint32_t helmDelay = 0xE0B51C;   // steps between an order and its effect
inline constexpr uint32_t nowhere = 0xF87574;   // the place of a unit that has none
inline constexpr uint32_t liftRoom = 0xE08FC8;   // metres ? around the lift where no plane may stand
inline constexpr uint32_t theGame = 0xE188A8;   // the Game object (pointer)
inline constexpr uint32_t playerObject = 0xE188D8;   // what the local player steers (pointer)
inline constexpr uint32_t modifiers = 0xF88C30;   // the Modifiers object (pointer)
inline constexpr uint32_t modifiersOn = 0xE0C978;
inline constexpr uint32_t torpedoYawSearch = 0xE0B588;   // how far beside the course a tube may point
inline constexpr uint32_t stepSeconds = 0xF876AC;   // length of a fixed step
inline constexpr uint32_t pictureParity = 0xF876B8;
inline constexpr uint32_t releaseSpeed = 0xE08E54;
inline constexpr uint32_t firingPlaneList = 0xF87278;   // list head
inline constexpr uint32_t anyHoming = 0xF874FD;
inline constexpr uint32_t view = 0xE198C4;   // the view / HUD root (pointer)
inline constexpr uint32_t missionEvents = 0xF8A0C4;   // (pointer)
inline constexpr uint32_t orders = 0xE08EF8;   // the order objects, 8 bytes each, in the order of enum Order
inline constexpr uint32_t reloadSpeed = 0xE08178;
inline constexpr uint32_t nextDummy = 0xE19ABC;   // numbers 0 .. 250, then again from 0
inline constexpr uint32_t showsAll = 0xF87152;
inline constexpr uint32_t targetOrders = 0xE092C8;   // table
inline constexpr uint32_t targetRanks = 0xE19BF8;   // table
inline constexpr uint32_t shotKindNames = 0xE08E58;   // table
inline constexpr uint32_t moviePlayer = 0xE18D48;   // (pointer)
inline constexpr uint32_t helpBar = 0xE1930C;   // (pointer)
inline constexpr uint32_t networkSession = 0xF8A2FC;   // (pointer)
inline constexpr uint32_t users = 0xF8ABE8;   // (pointer)
inline constexpr uint32_t inputDevices = 0xF8BBF4;   // (pointer)
inline constexpr uint32_t settingsObject = 0xF88980;   // (pointer)
inline constexpr uint32_t returnToBaseOrder = 0xE08F98;   // the order object for "return to base" (orders + 20 x 8)
inline constexpr uint32_t attackMoveOrder = 0xE08F78;   // orders + 16 x 8; attackMoveColour reads a colour there
inline constexpr uint32_t timer = 0x1090AB0;   // the high-resolution clock object (slot 8: ticks and ticks per second)
inline constexpr uint32_t application = 0x109CF04;   // (pointer) the application object
namespace categories {
inline constexpr uint32_t artillery = 0xE0A4F8;   // a list of categories, kNoCategory at the end; the C++ uses its address
inline constexpr uint32_t antiAir = 0xE0A510;   // as artillery
inline constexpr uint32_t torpedoes = 0xE0A520;   // as artillery
inline constexpr uint32_t depthCharges = 0xE0A528;   // as artillery
}  // namespace categories
namespace skills {
inline constexpr uint32_t bullet = 0xE19998;   // SkillTable<BulletSkill> (pointer)
inline constexpr uint32_t depthCharge = 0xE19988;   // SkillTable<DepthChargeSkill> (pointer)
inline constexpr uint32_t torpedo = 0xE1998C;   // SkillTable<TorpedoSkill> (pointer)
inline constexpr uint32_t spot = 0xE199A0;   // SkillTable<SpotSkill> (pointer)
inline constexpr uint32_t aimErrors = 0xE19994;   // (pointer)
}  // namespace skills
namespace strings {
inline constexpr uint32_t type = 0xCE4AD0;   // "Type"
inline constexpr uint32_t empty = 0xCE3A0C;   // ""
inline constexpr uint32_t dot = 0xCE3A70;   // "."
inline constexpr uint32_t bar = 0xCF58FC;   // " |"
inline constexpr uint32_t limboMessage = 0xE19476;   // the text shown when the settings have none (? guessed from its one use in hud_screens.cpp)
inline constexpr uint32_t attackMove = 0xCECCA8;   // "attackmove" (the order name slot 91 of a unit is asked with)
}  // namespace strings
namespace imports {
inline constexpr uint32_t interlockedIncrement = 0xCE221C;   // import slot
inline constexpr uint32_t interlockedDecrement = 0xCE2220;   // import slot
inline constexpr uint32_t enterCriticalSection = 0xCE2218;   // import slot
inline constexpr uint32_t leaveCriticalSection = 0xCE2210;   // import slot
inline constexpr uint32_t getSystemMetrics = 0xCE230C;   // import slot
inline constexpr uint32_t getDoubleClickTime = 0xCE2308;   // import slot
}  // namespace imports
namespace menus {
inline constexpr uint32_t main = 0xE198AC;   // (pointer)
inline constexpr uint32_t network = 0xE198B4;   // (pointer)
inline constexpr uint32_t options = 0xE198B8;   // (pointer)
}  // namespace menus
namespace screens {
inline constexpr uint32_t table = 0xE18B60;   // number of a screen -> screen
inline constexpr uint32_t tableEnd = 0xE18CDC;
inline constexpr uint32_t savedList = 0xE19664;   // the screens that were there before the pause
inline constexpr uint32_t savedInput = 0xE19674;
inline constexpr uint32_t level3List = 0xE18D18;   // 0xE18CE8 + 16 x 3
}  // namespace screens
namespace hud {
inline constexpr uint32_t markerColourNames = 0xE08C90;   // 6 texts: Red_Icon, Blue_Icon, Yellow_Icon, White_Icon, Coffe_Icon, Unknown_Icon
}  // namespace hud
namespace sky {
inline constexpr uint32_t sunFlareState = 0xE081A0;   // ? guessed from its one use in hud_screens.cpp
}  // namespace sky
namespace settings {
inline constexpr uint32_t debugCameraValue = 0xF889B4;   // ? guessed from its one use in hud_screens.cpp
inline constexpr uint32_t padShaking = 0xF889C0;
}  // namespace settings
namespace pause {
inline constexpr uint32_t networkRow = 0xE19550;   // the row chosen in the network pause
}  // namespace pause
namespace input {
inline constexpr uint32_t manager = 0xF8BBF8;   // (pointer) the InputManager: actions, contexts (own/input/input.h)
inline constexpr uint32_t afterUpdate = 0xF8BBFC;   // a function called after every input::update, or 0
inline constexpr uint32_t shakesPads = 0xE12F2C;   // 0: pads do not shake (own/input/shaking.cpp)
inline constexpr uint32_t mouseInverted = 0xF8BC04;
inline constexpr uint32_t mouseSpeed = 0xE12FB0;   // percent
inline constexpr uint32_t tapSeconds = 0xE12F20;   // shorter than this: a tap; longer: a hold
inline constexpr uint32_t repeatSeconds = 0xE12F24;   // held this long: repeats begin
inline constexpr uint32_t repeatStepSeconds = 0xE12F28;   // then one repeat every this many seconds
inline constexpr uint32_t keyboardName = 0xD5B6FC;   // "Keyboard"
}  // namespace input
namespace shipUnit {
inline constexpr uint32_t controlledUnit = 0xE188DC;
}  // namespace shipUnit
namespace unitLife {
inline constexpr uint32_t deathsAreSent = 0xE0AF20;
}  // namespace unitLife
namespace physics {
inline constexpr uint32_t kinds = 0xE19A98;
inline constexpr uint32_t kindsEnd = 0xE19AA4;
inline constexpr uint32_t parserInUse = 0xE19A90;
inline constexpr uint32_t engine = 0x109E9FC;
inline constexpr uint32_t convexTestInUse = 0x109E9F4;
inline constexpr uint32_t convexTest = 0x109EA48;
inline constexpr uint32_t ballRay = 0xE174EC;
inline constexpr uint32_t brickRay = 0xE174E8;
inline constexpr uint32_t convexRay = 0xE17448;
}  // namespace physics
namespace weather {
inline constexpr uint32_t waveHeight = 0x109FF00;   // sea state of the mission: wave height (ship_wake, ship hydro WAVEROLL)
inline constexpr uint32_t choppiness = 0x109FF04;   // sea state: choppiness
inline constexpr uint32_t isRaining = 0x109FF08;   // 1 while it rains
}  // namespace weather
namespace ship {
inline constexpr uint32_t zoneAround = 0xF874F0;
inline constexpr uint32_t moveCommand = 0xE08FA0;
inline constexpr uint32_t lookNow = 0xF874B8;
inline constexpr uint32_t categoryNamed = 0xE0B590;
inline constexpr uint32_t initModel = 0xE1AEA0;
inline constexpr uint32_t tables = 0xF874BC;
inline constexpr uint32_t updateSubmarine = 0xF8D39C;
}  // namespace ship
namespace buoys {
inline constexpr uint32_t count = 0xF874F4;   // ? buoys counted in buildings.cpp
}  // namespace buoys
namespace weaponGroups {
inline constexpr uint32_t red = 0xE192F4;   // lifted
}  // namespace weaponGroups
namespace mission {
inline constexpr uint32_t partyNames = 0xE0B080;   // lifted
inline constexpr uint32_t awards = 0xE19900;   // lifted; pointer to the list of medals; its map starts at +10
inline constexpr uint32_t sounds = 0xF8BBD8;   // lifted
inline constexpr uint32_t dialogs = 0xF8BBCC;   // lifted
inline constexpr uint32_t loudness = 0xF889A0;   // lifted
inline constexpr uint32_t windowIsAway = 0xE188AE;   // lifted
inline constexpr uint32_t pausedForWindow = 0xE188BC;   // lifted
inline constexpr uint32_t languages = 0xF88974;   // lifted
inline constexpr uint32_t screenSizes = 0xF8895C;   // lifted
inline constexpr uint32_t antialiasList = 0xF88968;   // lifted
inline constexpr uint32_t fileSystem = 0x109CEEC;   // lifted
inline constexpr uint32_t unitTableCount = 0xF88BC0;   // lifted
inline constexpr uint32_t objectiveLists = 0xE196CC;   // lifted
inline constexpr uint32_t lastMissionName = 0xE19798;   // lifted
inline constexpr uint32_t lastMissionTitle = 0xE197A0;   // lifted
inline constexpr uint32_t unitStock = 0xE18680;   // lifted
inline constexpr uint32_t translator = 0xF8BC4C;   // lifted
inline constexpr uint32_t storage = 0x109CECC;   // lifted; pointer
inline constexpr uint32_t scrambled = 0x109CEE4;   // lifted
inline constexpr uint32_t numberOfReference = 0x109CEDC;   // lifted
inline constexpr uint32_t whenDone = 0xF87458;   // lifted
inline constexpr uint32_t rewritesCheckpoint = 0xF87455;   // lifted
inline constexpr uint32_t whenSettingsRead = 0xF88958;   // lifted
inline constexpr uint32_t renderer = 0xF8D394;   // lifted; pointer
inline constexpr uint32_t entityIds = 0xF89A08;   // lifted
inline constexpr uint32_t otherEntityIds = 0xF89A5C;   // lifted
}  // namespace mission
}  // namespace var
namespace vtable {                                                              // class tables
inline constexpr uint32_t Mesh = 0xD62D60;   // scene/mesh.h Mesh = render Geometry
inline constexpr uint32_t CountedObject = 0xD5C104;   // what an ending counted object has last
inline constexpr uint32_t Mount = 0xD08BB0;   // weapons/guns mount
inline constexpr uint32_t GunModeMessage = 0xCFDE3C;   // the message that tells the others a gun changed its fire mode
inline constexpr uint32_t LineOfFirePredicate = 0xCFDC04;   // weapons/guns installLineOfFire
inline constexpr uint32_t Bomb = 0xCF9438;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_at10 = 0xCF941C;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_at24 = 0xCF9414;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_at170 = 0xCF9410;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_at1E4 = 0xCF9408;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_at310 = 0xCF95E0;   // weapons/parts/births.cpp
inline constexpr uint32_t Bomb_step = 0xCF93F0;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge = 0xCFBA80;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_at10 = 0xCFBA64;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_at24 = 0xCFBA5C;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_at170 = 0xCFBA58;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_at1E4 = 0xCFBA50;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_at310 = 0xCFBA10;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthCharge_step = 0xCFB9F8;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo = 0xD0C3E8;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_at10 = 0xD0C3CC;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_at24 = 0xD0C3C4;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_at170 = 0xD0C3C0;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_at1E4 = 0xD0C3B8;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_at310 = 0xD0C378;   // weapons/parts/births.cpp
inline constexpr uint32_t Torpedo_step = 0xD0C35C;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy = 0xCFC910;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_at10 = 0xCFC8F4;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_at24 = 0xCFC8EC;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_at170 = 0xCFC8E8;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_at1E4 = 0xCFC8E0;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_at310 = 0xCFC8A0;   // weapons/parts/births.cpp
inline constexpr uint32_t Dummy_step = 0xCFC888;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze = 0xCFC698;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_at10 = 0xCFC67C;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_at24 = 0xCFC674;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_at170 = 0xCFC670;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_at1E4 = 0xCFC668;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_at310 = 0xCFC628;   // weapons/parts/births.cpp
inline constexpr uint32_t DummyKamikaze_step = 0xCFC610;   // weapons/parts/births.cpp
inline constexpr uint32_t FlakShell = 0xCFD5D0;   // weapons/parts/births.cpp
inline constexpr uint32_t FlakShell_at10 = 0xCFD5B8;   // weapons/parts/births.cpp
inline constexpr uint32_t FlakShell_at24 = 0xCFD5B0;   // weapons/parts/births.cpp
inline constexpr uint32_t FlakShell_at170 = 0xCFD570;   // weapons/parts/births.cpp
inline constexpr uint32_t FlakShell_at244 = 0xCFD554;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase = 0xCFDC58;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase_at10 = 0xCFDC40;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase_at24 = 0xCFDC38;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase_at170 = 0xCFDC34;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase_at1E4 = 0xCFDC2C;   // weapons/parts/births.cpp
inline constexpr uint32_t GunBase_at310 = 0xCFDC14;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun = 0xCFE0A8;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun_at10 = 0xCFE08C;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun_at24 = 0xCFE084;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun_at170 = 0xCFE080;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun_at1E4 = 0xCFE078;   // weapons/parts/births.cpp
inline constexpr uint32_t Gun_at310 = 0xCFE060;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun = 0xCFE308;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun_at10 = 0xCFE2F0;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun_at24 = 0xCFE2E8;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun_at170 = 0xCFE2E4;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun_at1E4 = 0xCFE2DC;   // weapons/parts/births.cpp
inline constexpr uint32_t FixedGun_at310 = 0xCFE2C4;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun = 0xCFBD20;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun_at10 = 0xCFBD08;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun_at24 = 0xCFBD00;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun_at170 = 0xCFBCFC;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun_at1E4 = 0xCFBCF4;   // weapons/parts/births.cpp
inline constexpr uint32_t TurningGun_at310 = 0xCFBCDC;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun = 0xCFE548;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun_at10 = 0xCFE530;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun_at24 = 0xCFE528;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun_at170 = 0xCFE524;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun_at1E4 = 0xCFE51C;   // weapons/parts/births.cpp
inline constexpr uint32_t RapidTurningGun_at310 = 0xCFE504;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun = 0xCFBF58;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun_at10 = 0xCFBF3C;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun_at24 = 0xCFBF34;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun_at170 = 0xCFBF30;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun_at1E4 = 0xCFBF28;   // weapons/parts/births.cpp
inline constexpr uint32_t SingleTurningGun_at310 = 0xCFBF10;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack = 0xCFC190;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack_at10 = 0xCFC178;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack_at24 = 0xCFC170;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack_at170 = 0xCFC16C;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack_at1E4 = 0xCFC164;   // weapons/parts/births.cpp
inline constexpr uint32_t DepthChargeRack_at310 = 0xCFC14C;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack = 0xCF96A8;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack_at10 = 0xCF9690;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack_at24 = 0xCF9688;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack_at170 = 0xCF9684;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack_at1E4 = 0xCF967C;   // weapons/parts/births.cpp
inline constexpr uint32_t BombRack_at310 = 0xCF9664;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack = 0xCF9918;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack_at10 = 0xCF9900;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack_at24 = 0xCF98F8;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack_at170 = 0xCF98F4;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack_at1E4 = 0xCF98EC;   // weapons/parts/births.cpp
inline constexpr uint32_t MultipleBombRack_at310 = 0xCF98D4;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult = 0xCFAAB8;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult_at10 = 0xCFAA9C;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult_at24 = 0xCFAA94;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult_at170 = 0xCFAA90;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult_at1E4 = 0xCFAA88;   // weapons/parts/births.cpp
inline constexpr uint32_t Catapult_at310 = 0xCFAA70;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber = 0xD06638;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at10 = 0xD06620;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at24 = 0xD06618;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at170 = 0xD06614;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at1E4 = 0xD0660C;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at310 = 0xD065F4;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at38C = 0xD065F0;   // weapons/parts/births.cpp
inline constexpr uint32_t LevelBomber_at72C = 0xD065B0;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber = 0xD19D28;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at10 = 0xD19D10;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at24 = 0xD19D08;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at170 = 0xD19D04;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at1E4 = 0xD19CFC;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at310 = 0xD19CE4;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at38C = 0xD19CE0;   // weapons/parts/births.cpp
inline constexpr uint32_t DiveBomber_at72C = 0xD19CA0;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber = 0xD1A000;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at10 = 0xD19FE8;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at24 = 0xD19FE0;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at170 = 0xD19FDC;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at1E4 = 0xD19FD4;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at310 = 0xD19FBC;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at38C = 0xD19FB8;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBomber_at72C = 0xD19F78;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze = 0xD1A2D8;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at10 = 0xD1A2C0;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at24 = 0xD1A2B8;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at170 = 0xD1A2B4;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at1E4 = 0xD1A2AC;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at310 = 0xD1A294;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at38C = 0xD1A290;   // weapons/parts/births.cpp
inline constexpr uint32_t Kamikaze_at72C = 0xD1A250;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat = 0xD0C648;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at10 = 0xD0C630;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at24 = 0xD0C628;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at170 = 0xD0C624;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at1E4 = 0xD0C61C;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at310 = 0xD0C604;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at38C = 0xD0C600;   // weapons/parts/births.cpp
inline constexpr uint32_t TorpedoBoat_at72C = 0xD0C5FC;   // weapons/parts/births.cpp
inline constexpr uint32_t RunwayBreaksNote = 0xCF8B40;
inline constexpr uint32_t RunwayIsMendedNote = 0xCF8B54;
inline constexpr uint32_t HangarBreaksNote = 0xCF8B68;
inline constexpr uint32_t HangarIsMendedNote = 0xCF8B7C;
inline constexpr uint32_t Lift = 0xCFB9F4;
inline constexpr uint32_t LiftOwner = 0xCFB9C8;
inline constexpr uint32_t NoOwner = 0xCF88F8;
inline constexpr uint32_t Watcher = 0xCF89B4;
inline constexpr uint32_t FlakOrder = 0xCFE4F8;   // a ShotOrder for flak
inline constexpr uint32_t FireOnceMessage = 0xCF9628;   // 
inline constexpr uint32_t TriggerMessage = 0xCFDE50;   // 
inline constexpr uint32_t Message = 0xCE4974;   // the base of every message
inline constexpr uint32_t DirectorSettingMessage = 0xCFD9C4;   // 
inline constexpr uint32_t ClearOrdersMessage = 0xCFD9D8;   // 
inline constexpr uint32_t FireTargetMessage = 0xD02E98;   // 
inline constexpr uint32_t DirectorBase = 0xD09EC0;   // 
inline constexpr uint32_t DirectorBaseWatcher = 0xD09EA8;   // 
inline constexpr uint32_t Director = 0xD09F58;   // 
inline constexpr uint32_t DirectorWatcher = 0xD09F40;   // 
inline constexpr uint32_t TargetWatcher = 0xCF938C;   // 
inline constexpr uint32_t ReloadRoundMessage = 0xCF963C;   // 
inline constexpr uint32_t MakeRoundMessage = 0xCF9650;   // 
inline constexpr uint32_t LuaReader = 0xCE44FC;   // the reader of a saved Lua table
inline constexpr uint32_t ArtilleryClass = 0xCFA440;   // a Bullet class made as Artillery
inline constexpr uint32_t EntityWatcherB = 0xCE75CC;   // a watcher of an entity (torpedo target, messages)
inline constexpr uint32_t EntityWatcherC = 0xCE3CF0;   // a watcher of a target (births)
inline constexpr uint32_t SquadronWatcher = 0xCF6514;   // 
inline constexpr uint32_t ShotPart = 0xCF93B0;   // 
inline constexpr uint32_t ShotDecision = 0xCFDEA0;   // 
inline constexpr uint32_t GunClass = 0xCE4534;   // 
inline constexpr uint32_t FlakClass = 0xCFA53C;   // 
inline constexpr uint32_t OwnerWatcher = 0xCF9348;   // 
inline constexpr uint32_t EntityWatcher = 0xCE74FC;   // 
inline constexpr uint32_t PlaneBombMessage = 0xCF4378;   // 
inline constexpr uint32_t TorpedoStockMessage = 0xD033B0;   // 
inline constexpr uint32_t KamikazeMessage = 0xD0348C;   // 
inline constexpr uint32_t TorpedoOrder = 0xCFE740;   // 
inline constexpr uint32_t CatapultAction = 0xCE53AC;   // a cut-scene action
inline constexpr uint32_t DirectorStateMessage = 0xCFDBA8;   // 
inline constexpr uint32_t AimErrorTable = 0xD0D2FC;   // 
inline constexpr uint32_t Screen = 0xCEAE54;   // 
inline constexpr uint32_t Observer = 0xCE3CD4;   // 
inline constexpr uint32_t ListListener = 0xCEB0FC;   // 
inline constexpr uint32_t WidgetListener = 0xCEB110;   // 
inline constexpr uint32_t NoTable = 0xCE3818;   // an empty class table
inline constexpr uint32_t Marker = 0xCF5758;   // a HUD marker of a unit
inline constexpr uint32_t FogMarker = 0xCF577C;   // a HUD marker in the fog
inline constexpr uint32_t AirBasePart = 0xD015C4;   // 
inline constexpr uint32_t Submarine = 0xD0BF80;   // 
inline constexpr uint32_t Submarine_at010 = 0xD0BF68;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at024 = 0xD0BF60;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at170 = 0xD0BF5C;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at1E4 = 0xD0BF54;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at310 = 0xD0BF3C;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at38C = 0xD0BF38;   // base-class table of a Submarine
inline constexpr uint32_t Submarine_at72C = 0xD0BF34;   // base-class table of a Submarine
inline constexpr uint32_t Battleship = 0xCF90B0;   // 
inline constexpr uint32_t Battleship_at010 = 0xCF9094;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at024 = 0xCF908C;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at170 = 0xCF9088;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at1E4 = 0xCF9080;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at310 = 0xCF9068;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at38C = 0xCF9064;   // base-class table of a Battleship
inline constexpr uint32_t Battleship_at72C = 0xCF9060;   // base-class table of a Battleship
inline constexpr uint32_t Cargo = 0xCFA778;   // 
inline constexpr uint32_t Cargo_at010 = 0xCFA75C;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at024 = 0xCFA754;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at170 = 0xCFA750;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at1E4 = 0xCFA748;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at310 = 0xCFA730;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at38C = 0xCFA72C;   // base-class table of a Cargo
inline constexpr uint32_t Cargo_at72C = 0xCFA728;   // base-class table of a Cargo
inline constexpr uint32_t Cruiser = 0xCFB738;   // 
inline constexpr uint32_t Cruiser_at010 = 0xCFB71C;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at024 = 0xCFB714;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at170 = 0xCFB710;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at1E4 = 0xCFB708;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at310 = 0xCFB6F0;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at38C = 0xCFB6EC;   // base-class table of a Cruiser
inline constexpr uint32_t Cruiser_at72C = 0xCFB6E8;   // base-class table of a Cruiser
inline constexpr uint32_t Destroyer = 0xCFC3D0;   // 
inline constexpr uint32_t Destroyer_at010 = 0xCFC3B8;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at024 = 0xCFC3B0;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at170 = 0xCFC3AC;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at1E4 = 0xCFC3A4;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at310 = 0xCFC38C;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at38C = 0xCFC388;   // base-class table of a Destroyer
inline constexpr uint32_t Destroyer_at72C = 0xCFC384;   // base-class table of a Destroyer
inline constexpr uint32_t LandingShip = 0xCFFA30;   // 
inline constexpr uint32_t LandingShip_at010 = 0xCFFA18;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at024 = 0xCFFA10;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at170 = 0xCFFA0C;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at1E4 = 0xCFFA04;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at310 = 0xCFF9EC;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at38C = 0xCFF9E8;   // base-class table of a LandingShip
inline constexpr uint32_t LandingShip_at72C = 0xCFF9E4;   // base-class table of a LandingShip
inline constexpr uint32_t MotherShip = 0xD01630;   // 
inline constexpr uint32_t MotherShip_at010 = 0xD01614;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at024 = 0xD0160C;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at170 = 0xD01608;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at1E4 = 0xD01600;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at310 = 0xD015E8;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at38C = 0xD015E4;   // base-class table of a MotherShip
inline constexpr uint32_t MotherShip_at72C = 0xD015E0;   // base-class table of a MotherShip
inline constexpr uint32_t Shipyard = 0xD0B770;   // 
inline constexpr uint32_t Shipyard_at010 = 0xD0B754;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at024 = 0xD0B74C;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at170 = 0xD0B748;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at1E4 = 0xD0B740;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at310 = 0xD0B728;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at38C = 0xD0B724;   // base-class table of a Shipyard
inline constexpr uint32_t Shipyard_at72C = 0xD0B718;   // base-class table of a Shipyard
inline constexpr uint32_t Corner = 0xCFB69C;   // 
inline constexpr uint32_t Side = 0xCFB6A0;   // 
inline constexpr uint32_t Solid = 0xCFB6A4;   // 
inline constexpr uint32_t Parser = 0xCFD7D0;   // 
inline constexpr uint32_t Ball = 0xD7A058;   // 
inline constexpr uint32_t Brick = 0xD7A0C8;   // 
inline constexpr uint32_t Cylinder = 0xD7A098;   // 
inline constexpr uint32_t Hull = 0xD7A0AC;   // 
inline constexpr uint32_t Terrain = 0xD7A194;   // 
inline constexpr uint32_t BroadPhase = 0xD7A160;   // 
inline constexpr uint32_t Node = 0xCE89E8;   // 
inline constexpr uint32_t Fort = 0xCFF3F8;   // 
inline constexpr uint32_t Fort_at010 = 0xCFF3E0;   // base-class table of a Fort
inline constexpr uint32_t Fort_at024 = 0xCFF3D8;   // base-class table of a Fort
inline constexpr uint32_t Fort_at170 = 0xCFF3D4;   // base-class table of a Fort
inline constexpr uint32_t Fort_at1E4 = 0xCFF3CC;   // base-class table of a Fort
inline constexpr uint32_t Fort_at310 = 0xCFF3B4;   // base-class table of a Fort
inline constexpr uint32_t Fort_at38C = 0xCFF3B0;   // base-class table of a Fort
inline constexpr uint32_t Fort_at72C = 0xCFF3AC;   // base-class table of a Fort
inline constexpr uint32_t Slot = 0xD09004;   // 
inline constexpr uint32_t Buoy = 0xCE5CF0;   // 
inline constexpr uint32_t Buoy_at010 = 0xCE5CD8;   // base-class table of a Buoy
inline constexpr uint32_t Buoy_at024 = 0xCE5CD0;   // base-class table of a Buoy
inline constexpr uint32_t HealthMessage = 0xD032A0;   // 
inline constexpr uint32_t EngineJamNote = 0xD0343C;   // 
inline constexpr uint32_t ExplosionNote = 0xD03414;   // 
inline constexpr uint32_t SteeringJamNote = 0xD03428;   // failure message
inline constexpr uint32_t SteeringFreeNote = 0xD03450;   // 
inline constexpr uint32_t EngineFreeNote = 0xD03464;   // failure message
inline constexpr uint32_t HelmMessage = 0xD02DA8;   // 
inline constexpr uint32_t RepairOverMessage = 0xD03400;   // 
inline constexpr uint32_t RepairPointsMessage = 0xD03478;   // 
inline constexpr uint32_t Sighting = 0xD08E74;   // 
inline constexpr uint32_t UnitReportA = 0xD08E78;   // ? reports.cpp
inline constexpr uint32_t UnitReportB = 0xD08E94;   // ? reports.cpp
inline constexpr uint32_t UnitReportB_observer = 0xD08E88;   // ? reports.cpp
inline constexpr uint32_t LeaveMapMessage = 0xD02CE0;   // 
inline constexpr uint32_t HealthChangedMessage = 0xD033D8;   // 
inline constexpr uint32_t DeathMessage = 0xD02F38;   // 
inline constexpr uint32_t LeaveShipyardMessage = 0xD03310;   // 
inline constexpr uint32_t UnknownText = 0xCE4180;   // 
inline constexpr uint32_t DepthLevelMessage = 0xD02E70;   // 
inline constexpr uint32_t RoleMessage = 0xD02C90;   // 
inline constexpr uint32_t WeaponGroupWatcher = 0xCEDD88;   // lifted
inline constexpr uint32_t WeaponGroupUnitWatcher = 0xCEDDA0;   // lifted
inline constexpr uint32_t WeaponGroupCameraWatcher = 0xCEDD70;   // lifted
inline constexpr uint32_t WeaponGroupBomber = 0xCEC590;   // lifted
inline constexpr uint32_t WeaponGroupBomberWatcher = 0xCEC578;   // lifted
inline constexpr uint32_t ObjectiveSet = 0xD1610C;   // lifted
inline constexpr uint32_t Warning = 0xD1B104;   // lifted
inline constexpr uint32_t PowerupWarning = 0xD1B4B0;   // lifted
inline constexpr uint32_t NewUnitWarning = 0xD1B460;   // lifted
inline constexpr uint32_t ExitWarning = 0xD1B344;   // lifted
inline constexpr uint32_t ExitLink = 0xD1B32C;   // lifted
inline constexpr uint32_t TextWarning = 0xD1B4F8;   // lifted
inline constexpr uint32_t EventText = 0xD1AFE4;   // lifted
inline constexpr uint32_t Event = 0xD1AF18;   // lifted
inline constexpr uint32_t Clip = 0xCF0DD0;   // lifted
inline constexpr uint32_t Unit = 0xF88A50;   // lifted
inline constexpr uint32_t Powerups = 0xD1629C;   // lifted
inline constexpr uint32_t MessagePowerup = 0xD0366C;   // lifted
inline constexpr uint32_t Profile = 0xD08D1C;   // lifted; table of functions of a profile
inline constexpr uint32_t Storage = 0xD68C10;   // lifted
inline constexpr uint32_t FileWriter = 0xCE4104;   // lifted
inline constexpr uint32_t ReadPart = 0xCE3768;   // lifted
inline constexpr uint32_t WritePart = 0xCE3794;   // lifted
inline constexpr uint32_t New = 0xB67930;   // lifted
}  // namespace vtable
namespace slot {                                                              // byte offsets in a class table
namespace object {
inline constexpr uint32_t destruct = 0x0;   // argument 1 = free the memory too
}  // namespace object
namespace node {
inline constexpr uint32_t setPose = 0x38;   // a scene node, the matrix
inline constexpr uint32_t setPlace = 0x2C;   // byte offset in the class table
inline constexpr uint32_t setPlace2 = 0x30;   // ? next to node::setPlace 0x2C
inline constexpr uint32_t setTurn = 0x34;   // ?
}  // namespace node
namespace deck {
inline constexpr uint32_t planeArrived = 0x50;   // DeckTraffic: (slot, plane, late seconds)
}  // namespace deck
namespace unit {
inline constexpr uint32_t afterPlacing = 0xD8;
inline constexpr uint32_t hasAmmunition = 0x1F4;   // byte offset in the class table
inline constexpr uint32_t useAmmunition = 0x1F8;   // byte offset in the class table
inline constexpr uint32_t tellFireEffect = 0x200;   // byte offset in the class table
inline constexpr uint32_t acceptsCommand = 0x168;   // ?
inline constexpr uint32_t failureStarts = 0x194;   // (name, ?)
inline constexpr uint32_t launchPlace = 0xC4;   // (out place)
inline constexpr uint32_t familyStep = 0x1EC;   // what its family does besides
inline constexpr uint32_t heading = 0x50;   // byte offset in the class table
inline constexpr uint32_t lookFor = 0x190;   // (detail)
inline constexpr uint32_t scriptClass = 0x10;   // byte offset in the class table
inline constexpr uint32_t wakeSize = 0x38;   // ?
inline constexpr uint32_t base = 0x174;   // ?
inline constexpr uint32_t damage = 0x1AC;   // byte offset in the class table
inline constexpr uint32_t failureIsOver = 0x19C;   // byte offset in the class table
inline constexpr uint32_t viewedUnit = 0x18;   // ?
inline constexpr uint32_t healthChanged = 0x1B0;   // byte offset in the class table
inline constexpr uint32_t destroy = 0x70;   // byte offset in the class table
inline constexpr uint32_t stepOneself = 0x1F0;   // byte offset in the class table
inline constexpr uint32_t stepOutsideMap = 0x1D8;   // byte offset in the class table
inline constexpr uint32_t deviceIsReady = 0x210;   // ? (order 45 launch, 0)
inline constexpr uint32_t showDamageLook = 0x1B4;   // byte offset in the class table
inline constexpr uint32_t burn = 0x208;   // (effect, seconds) a fort that is alive
inline constexpr uint32_t burnAsRuin = 0x20C;   // (effect, ?)
inline constexpr uint32_t name = 0x14;   // "globals.unknown"
}  // namespace unit
namespace ship {
inline constexpr uint32_t startFromMessage = 0x220;   // the failure functions
inline constexpr uint32_t endFromMessage = 0x224;
inline constexpr uint32_t mayBeCaptured = 0x240;   // ?
}  // namespace ship
namespace entity {
inline constexpr uint32_t isKind = 0x5C;   // byte offset in the class table
inline constexpr uint32_t velocityOf = 0x34;   // byte offset in the class table
inline constexpr uint32_t bulkOf = 0x54;   // byte offset in the class table
inline constexpr uint32_t notHitBy = 0xB0;   // byte offset in the class table
inline constexpr uint32_t movesBetweenSteps = 0x8C;   // byte offset in the class table
inline constexpr uint32_t movementSince = 0x94;   // byte offset in the class table
inline constexpr uint32_t guardOf = 0x114;   // byte offset in the class table
inline constexpr uint32_t pointOnHull = 0x100;   // byte offset in the class table
inline constexpr uint32_t crewAccuracy = 0x58;   // ?
inline constexpr uint32_t origin = 0x108;   // the gun or unit that fired
}  // namespace entity
namespace director {
inline constexpr uint32_t target = 0x2C;   // byte offset in the class table
inline constexpr uint32_t orderedTarget = 0x2C;   // the unit it was ordered to
}  // namespace director
namespace gun {
inline constexpr uint32_t canFireNow = 0x1D0;   // byte offset in the class table
inline constexpr uint32_t trigger = 0x1E8;   // byte offset in the class table
inline constexpr uint32_t fire = 0x1D8;   // byte offset in the class table
inline constexpr uint32_t launch = 0x1F0;   // byte offset in the class table
inline constexpr uint32_t receivesShot = 0x1E4;   // byte offset in the class table
inline constexpr uint32_t shotDirection = 0x1E0;   // byte offset in the class table
inline constexpr uint32_t tellDestroyed = 0x1B4;   // byte offset in the class table
inline constexpr uint32_t letGo = 0x154;   // ? called with (0, 8) when the player leaves the gun
}  // namespace gun
namespace message {
inline constexpr uint32_t isKind = 0xC;   // byte offset in the class table
}  // namespace message
namespace crew {
inline constexpr uint32_t targetOf = 0x44;   // byte offset in the class table
inline constexpr uint32_t forgetTarget = 0x38;   // byte offset in the class table
inline constexpr uint32_t acceptsTarget = 0x1C;   // byte offset in the class table
inline constexpr uint32_t scatterFactorOf = 0x24;   // byte offset in the class table
}  // namespace crew
namespace reader {
inline constexpr uint32_t readField = 0x10;   // byte offset in the class table
}  // namespace reader
namespace snapshot {
inline constexpr uint32_t read = 0x14;   // byte offset in the class table
}  // namespace snapshot
namespace shot {
inline constexpr uint32_t countAs = 0x20;   // byte offset in the class table
inline constexpr uint32_t setLook = 0x34;   // byte offset in the class table
inline constexpr uint32_t isInWater = 0x2C;   // byte offset in the class table
inline constexpr uint32_t mayEnterWater = 0x30;   // byte offset in the class table
inline constexpr uint32_t entersWater = 0x28;   // byte offset in the class table
inline constexpr uint32_t leavesWater = 0x24;   // byte offset in the class table
}  // namespace shot
namespace shell {
inline constexpr uint32_t fallStep = 0x11C;   // byte offset in the class table
inline constexpr uint32_t waterStep = 0x120;   // byte offset in the class table
}  // namespace shell
namespace bomb {
inline constexpr uint32_t fallStep = 0x19C;   // byte offset in the class table
inline constexpr uint32_t waterStep = 0x1A0;   // byte offset in the class table
}  // namespace bomb
namespace planeWheels {
inline constexpr uint32_t touch = 0x38;   // byte offset in the class table
}  // namespace planeWheels
namespace shotClass {
inline constexpr uint32_t makeShot = 0x20;   // byte offset in the class table
}  // namespace shotClass
namespace unitClass {
inline constexpr uint32_t kindNumber = 0x1C;   // ?
inline constexpr uint32_t is = 0x18;   // (class kind)
}  // namespace unitClass
namespace command {
inline constexpr uint32_t needsTarget = 0x8;   // ?
}  // namespace command
namespace propertyValue {
inline constexpr uint32_t object = 0x18;   // ?
}  // namespace propertyValue
namespace ammunition {
inline constexpr uint32_t valueB = 0x10;   // ?
inline constexpr uint32_t failureChance = 0x18;   // ?
inline constexpr uint32_t valueA = 0x14;   // ?
}  // namespace ammunition
namespace shipClass {
inline constexpr uint32_t underwaterArmour = 0x24;   // byte offset in the class table
inline constexpr uint32_t canLand = 0x2C;
}  // namespace shipClass
namespace body {
inline constexpr uint32_t step = 0x0;   // ?
}  // namespace body
namespace sightListener {
inline constexpr uint32_t levelChanged = 0x0;   // byte offset in the class table
}  // namespace sightListener
namespace sensedPart {
inline constexpr uint32_t category = 0x4;   // byte offset in the class table
}  // namespace sensedPart
namespace eventCondition {
inline constexpr uint32_t holds = 0x0;   // byte offset in the class table
}  // namespace eventCondition
namespace model {
inline constexpr uint32_t partsFor = 0x8;   // ?
}  // namespace model
namespace base {
inline constexpr uint32_t isPlayers = 0x8;   // ?
}  // namespace base
namespace vehiclePart {
inline constexpr uint32_t moved = 0xC;   // byte offset in the class table
}  // namespace vehiclePart
namespace sound {
inline constexpr uint32_t setVolume = 0xC;   // ?
}  // namespace sound
namespace archive {
inline constexpr uint32_t begin = 0x4;   // byte offset in the class table
inline constexpr uint32_t end = 0x8;   // byte offset in the class table
inline constexpr uint32_t read = 0x10;   // byte offset in the class table
inline constexpr uint32_t write = 0xC;   // byte offset in the class table
}  // namespace archive
}  // namespace slot
}  // namespace game::exe
