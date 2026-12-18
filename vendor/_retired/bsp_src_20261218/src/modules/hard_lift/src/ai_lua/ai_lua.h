// ai_lua.h - hard_lift group ai_lua (namespace hl::ai_lua). CHUA THU trong game.
//
// 00A335D0 BSP_Ai_LoadHighLevelGlobals (thiscall, ret 0, 3409 insn). Opens a LuaStateOwner, runs
// Scripts\global\luaMW_init.lua + Scripts\datatables\HighLvlAIGlobals.lua, then for each of the 7 parameter sets
// (IslandCaptureParams_Rookie .. CompetitiveParams) reads ~140 numbers into a 0x23C-byte block at self + i*0x23C
// (+4 .. +0x23C), Defend_ResourcePercent into the global float table 0xF8A8BC[i] (i < 3), the SupportValues
// pairs (i <= 2, call 0xA33530 on self + 0xFA8 + i*16) and the ForcedTargetWeightValues rows (0xA32500).
// Every Lua child (LuaObject_GetByName / GetByIndex / GetNumber / GetFloatOrDefault / Destruct ...) stays in the exe.
//
// Locals: ONE block of 0x6A0 bytes, offset X == exe [esp + X] at the body esp (after push edi), so the C++ hands the
// children the same layout (LuaObjects at 0x14, 0x2C, 0x54, 0x68, 0x7C, 0x9C, 0xBC, 0xE0, 0x104, 0x118, 0x148,
// 0x15C, 0x170, 0x1AC; LuaStateOwner at 0x1C0; NativeStrings {len, data} at 0x4C, 0x94, 0xD0, 0xD8, 0x12C, 0x134;
// the ForcedTargetWeight record at 0x2C..0x4A; SupportValue record at 0x13C).
// The straight runs "GetByName(tmp, name) [-> GetByIndex(tmp, idx)] -> GetNumber | GetFloatOrDefault(def) -> fstp
// dword [blk + dest] -> Destruct(tmp) [-> Destruct(tmp2)]" are table rows (Row, generated from the asm and checked
// call by call by the harness); everything with control flow is written out.
#pragma once
#include "hl_core.h"
namespace hl {
namespace ai_lua {

enum : u8 { K_OPEN = 0, K_NUM = 1, K_FDEF = 2 };
// K_OPEN: GetByName(obj -> out=tmp, name), result unused (sub-table kept open until the end of the iteration).
// K_NUM / K_FDEF: r = GetByName(obj -> (idx ? tmp2 : tmp), name); if idx: r = GetByIndex(r -> tmp, idx);
//                 st = GetNumber(r) | GetFloatOrDefault(r, kbits); blk[dest] = (float)st; Destruct(tmp) [, tmp2].
struct Row {
    u8 kind;
    u8 idx;
    u16 obj, tmp, tmp2, dest;
    u32 name;
    u32 kbits;
};

static const Row kRowsA[] = {
    {K_OPEN, 0, 0x0e0, 0x09c, 0, 0, 0xd23a94u, 0},  // UnitWeights
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x004, 0xceb7fcu, 0x00000000u},  // MotherShip
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x008, 0xceb7f0u, 0x00000000u},  // BattleShip
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x00c, 0xce5870u, 0x00000000u},  // CommandBuilding
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x010, 0xd23a88u, 0x00000000u},  // Landfort
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x014, 0xceb7e8u, 0x00000000u},  // Cruiser
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x018, 0xceb7d4u, 0x00000000u},  // Destroyer
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x01c, 0xceb7b0u, 0x00000000u},  // Submarine
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x020, 0xceb7bcu, 0x00000000u},  // LandingShip
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x024, 0xceb7e0u, 0x00000000u},  // Cargo
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x028, 0xd0a780u, 0x00000000u},  // TBoat
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x02c, 0xd0d068u, 0x00000000u},  // LevelBomber
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x030, 0xd23a78u, 0x00000000u},  // KamikazePlane
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x034, 0xcff610u, 0x00000000u},  // TorpedoBomber
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x038, 0xcff620u, 0x00000000u},  // DiveBomber
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x03c, 0xcebbe8u, 0x00000000u},  // Fighter
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x040, 0xd23a68u, 0x00000000u},  // ReconPlaneSmall
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x044, 0xd23a58u, 0x00000000u},  // ReconPlaneLarge
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x048, 0xd23a4cu, 0x00000000u},  // OtherShip
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x04c, 0xd23a40u, 0x00000000u},  // OtherPlane
    {K_NUM, 0, 0x09c, 0x014, 0x000, 0x050, 0xcfa164u, 0x00000000u},  // Other
    {K_OPEN, 0, 0x0e0, 0x068, 0, 0, 0xd23a2cu, 0},  // AttackerVSTarget
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x054, 0xd23a1cu, 0x00000000u},  // ValueRandomMul
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x058, 0xd23a1cu, 0x00000000u},  // ValueRandomMul
    {K_NUM, 0, 0x068, 0x014, 0x000, 0x05c, 0xd23a00u, 0x00000000u},  // DogfightEquipmentPenalty
    {K_NUM, 0, 0x068, 0x014, 0x000, 0x060, 0xd239ecu, 0x00000000u},  // MaxTargetKillRatio
    {K_NUM, 0, 0x068, 0x014, 0x000, 0x064, 0xd239dcu, 0x00000000u},  // DamageCalcTime
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x068, 0xd239c4u, 0x447a0000u},  // AttackerReferenceSpeed def 1000
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x06c, 0xd239a0u, 0x3f400000u},  // Capture_SmallLandingShipSurviveMul def 0.75
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x070, 0xd23984u, 0x3f000000u},  // Capture_InRangeCaptureMul def 0.5
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x074, 0xd23968u, 0x3f4ccccdu},  // Capture_LandedCaptureMul def 0.8
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x078, 0xd23950u, 0x3f4ccccdu},  // Capture_LandedDamageMul def 0.8
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x0dc, 0xd23934u, 0x459c4000u},  // ShipDistWeight_AriveDist def 5000
    {K_FDEF, 1, 0x068, 0x014, 0x02c, 0x0e0, 0xd23918u, 0x42700000u},  // ShipDistWeight_TravelTime def 60
    {K_FDEF, 2, 0x068, 0x014, 0x02c, 0x0e4, 0xd23918u, 0x43960000u},  // ShipDistWeight_TravelTime def 300
    {K_FDEF, 1, 0x068, 0x014, 0x02c, 0x0ec, 0xd238fcu, 0x3f800000u},  // ShipDistWeight_WeightMul def 1
    {K_FDEF, 2, 0x068, 0x014, 0x02c, 0x0e8, 0xd238fcu, 0x3e4ccccdu},  // ShipDistWeight_WeightMul def 0.2
    {K_FDEF, 0, 0x068, 0x014, 0x000, 0x0f0, 0xd238e0u, 0x457a0000u},  // PlaneDistWeight_AriveDist def 4000
    {K_FDEF, 1, 0x068, 0x014, 0x02c, 0x0f4, 0xd238c4u, 0x00000000u},  // PlaneDistWeight_TravelTime def 0
    {K_FDEF, 2, 0x068, 0x014, 0x02c, 0x0f8, 0xd238c4u, 0x42b40000u},  // PlaneDistWeight_TravelTime def 90
    {K_FDEF, 1, 0x068, 0x014, 0x02c, 0x100, 0xd238a8u, 0x3f800000u},  // PlaneDistWeight_WeightMul def 1
    {K_FDEF, 2, 0x068, 0x014, 0x02c, 0x0fc, 0xd238a8u, 0x3e4ccccdu},  // PlaneDistWeight_WeightMul def 0.2
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x0c4, 0xd2389cu, 0x00000000u},  // DCParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x0c8, 0xd2389cu, 0x00000000u},  // DCParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x0ac, 0xd2388cu, 0x00000000u},  // LevelbombParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x0b0, 0xd2388cu, 0x00000000u},  // LevelbombParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x0a0, 0xd2387cu, 0x00000000u},  // DivebombParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x0a4, 0xd2387cu, 0x00000000u},  // DivebombParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x0b8, 0xd2386cu, 0x00000000u},  // TorpedoParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x0bc, 0xd2386cu, 0x00000000u},  // TorpedoParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x0d0, 0xd2385cu, 0x00000000u},  // BigRocketParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x0d4, 0xd2385cu, 0x00000000u},  // BigRocketParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x07c, 0xd2384cu, 0x00000000u},  // DogfightParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x080, 0xd2384cu, 0x00000000u},  // DogfightParams
    {K_NUM, 3, 0x068, 0x014, 0x02c, 0x084, 0xd2384cu, 0x00000000u},  // DogfightParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x088, 0xd2383cu, 0x00000000u},  // StrafeParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x08c, 0xd2383cu, 0x00000000u},  // StrafeParams
    {K_NUM, 3, 0x068, 0x014, 0x02c, 0x090, 0xd2383cu, 0x00000000u},  // StrafeParams
    {K_NUM, 1, 0x068, 0x014, 0x02c, 0x094, 0xd2382cu, 0x00000000u},  // TailGunParams
    {K_NUM, 2, 0x068, 0x014, 0x02c, 0x098, 0xd2382cu, 0x00000000u},  // TailGunParams
    {K_OPEN, 0, 0x0e0, 0x148, 0, 0, 0xd23818u, 0},  // SpawnAgainstTargets
    {K_NUM, 1, 0x148, 0x014, 0x02c, 0x104, 0xd23808u, 0x00000000u},  // TravelTimeValue
    {K_NUM, 2, 0x148, 0x014, 0x02c, 0x108, 0xd23808u, 0x00000000u},  // TravelTimeValue
    {K_NUM, 2, 0x148, 0x014, 0x02c, 0x10c, 0xd237f8u, 0x00000000u},  // TravelTimeMul
    {K_NUM, 1, 0x148, 0x014, 0x02c, 0x110, 0xd237f8u, 0x00000000u},  // TravelTimeMul
    {K_OPEN, 0, 0x0e0, 0x07c, 0, 0, 0xd237e4u, 0},  // BulletTypeAccuracy
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x114, 0xd237d8u, 0x00000000u},  // MachineGun
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x118, 0xd237d8u, 0x00000000u},  // MachineGun
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x11c, 0xd237d8u, 0x00000000u},  // MachineGun
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x120, 0xd237d8u, 0x00000000u},  // MachineGun
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x124, 0xce5454u, 0x00000000u},  // Artillery
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x128, 0xce5454u, 0x00000000u},  // Artillery
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x12c, 0xce5454u, 0x00000000u},  // Artillery
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x130, 0xce5454u, 0x00000000u},  // Artillery
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x134, 0xcfa70cu, 0x00000000u},  // Bomb
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x138, 0xcfa70cu, 0x00000000u},  // Bomb
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x13c, 0xcfa70cu, 0x00000000u},  // Bomb
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x140, 0xcfa70cu, 0x00000000u},  // Bomb
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x144, 0xce544cu, 0x00000000u},  // Torpedo
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x148, 0xce544cu, 0x00000000u},  // Torpedo
    {K_NUM, 0, 0x07c, 0x014, 0x000, 0x14c, 0xcfa700u, 0x00000000u},  // DepthCharge
    {K_NUM, 0, 0x07c, 0x014, 0x000, 0x150, 0xd237c8u, 0x00000000u},  // Paratroopers
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x154, 0xcfa714u, 0x00000000u},  // Kamikaze
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x158, 0xcfa714u, 0x00000000u},  // Kamikaze
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x15c, 0xcfa714u, 0x00000000u},  // Kamikaze
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x160, 0xcfa714u, 0x00000000u},  // Kamikaze
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x174, 0xd237bcu, 0x00000000u},  // BigRocket
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x178, 0xd237bcu, 0x00000000u},  // BigRocket
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x17c, 0xd237bcu, 0x00000000u},  // BigRocket
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x180, 0xd237bcu, 0x00000000u},  // BigRocket
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x164, 0xd237b0u, 0x00000000u},  // SmallRocket
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x168, 0xd237b0u, 0x00000000u},  // SmallRocket
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x16c, 0xd237b0u, 0x00000000u},  // SmallRocket
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x170, 0xd237b0u, 0x00000000u},  // SmallRocket
    {K_NUM, 1, 0x07c, 0x014, 0x02c, 0x184, 0xcfa6bcu, 0x00000000u},  // Flak
    {K_NUM, 2, 0x07c, 0x014, 0x02c, 0x188, 0xcfa6bcu, 0x00000000u},  // Flak
    {K_NUM, 3, 0x07c, 0x014, 0x02c, 0x18c, 0xcfa6bcu, 0x00000000u},  // Flak
    {K_NUM, 4, 0x07c, 0x014, 0x02c, 0x190, 0xcfa6bcu, 0x00000000u},  // Flak
    {K_OPEN, 0, 0x0e0, 0x054, 0, 0, 0xd237a4u, 0},  // Constants
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x20c, 0xd23790u, 0x44228000u},  // AutoMerge_MergeDist def 650
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x210, 0xd2377cu, 0x44960000u},  // AutoMerge_LeaveDist def 1200
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x194, 0xd23760u, 0x457a0000u},  // PartyPresence_DistanceMin def 4000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x198, 0xd23744u, 0x461c4000u},  // PartyPresence_DistanceMax def 10000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x19c, 0xd23728u, 0x41f00000u},  // Capture_ArriveToRangeTime def 30
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1a0, 0xd23704u, 0x420c0000u},  // Capture_CapturePointResourceValue def 35
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1a4, 0xd236ecu, 0x43160000u},  // Capture_MinimalResource def 150
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1a8, 0xd236ccu, 0x459c4000u},  // Capture_CollectDefendersDist def 5000
};
static const Row kRowsTbl[] = {
    {K_FDEF, 1, 0x054, 0x014, 0x02c, 0x1b0, 0xd236a8u, 0x42c80000u},  // Capture_ActAttackTargetWeightMul def 100
    {K_FDEF, 2, 0x054, 0x014, 0x02c, 0x1ac, 0xd236a8u, 0x3fc00000u},  // Capture_ActAttackTargetWeightMul def 1.5
    {K_FDEF, 1, 0x054, 0x014, 0x02c, 0x1b4, 0xd23680u, 0x453b8000u},  // Capture_ActAttackTargetWeightMulDist def 3000
    {K_FDEF, 2, 0x054, 0x014, 0x02c, 0x1b8, 0xd23680u, 0x458ca000u},  // Capture_ActAttackTargetWeightMulDist def 4500
};
static const Row kRowsLt3[] = {
    {K_FDEF, 1, 0x054, 0x014, 0x02c, 0x1c4, 0xd2366cu, 0x41f00000u},  // Capture_SpawnDelay def 30
    {K_FDEF, 2, 0x054, 0x014, 0x02c, 0x1c8, 0xd2366cu, 0x40a00000u},  // Capture_SpawnDelay def 5
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1cc, 0xd23654u, 0x42f00000u},  // Capture_SpawnDelayTime def 120
};
static const Row kRowsB[] = {
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1bc, 0xd23634u, 0x3f000000u},  // Capture_MinimalCBTargetWeight def 0.5
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1c0, 0xd23608u, 0x3f4ccccdu},  // Capture_CommandBuildingStrategicWeightMul def 0.8
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1d0, 0xd235e8u, 0x40000000u},  // FreeAttack_ObjectiveTargetMul def 2
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1d4, 0xd235d4u, 0x459c4000u},  // FreeAttack_NearDist def 5000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1d8, 0xd235c0u, 0x463b8000u},  // FreeAttack_FarDist def 12000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1dc, 0xd235a0u, 0x3fc00000u},  // FreeAttack_ExistingTargetMul def 1.5
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1e0, 0xd23588u, 0x44fa0000u},  // Defend_MergeTargetDist def 2000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1e4, 0xd23570u, 0x43fa0000u},  // Defend_MergeGroupsDist def 500
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1e8, 0xd23554u, 0x45bb8000u},  // Defend_CollectEnemiesDist def 6000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1ec, 0xd23530u, 0x3f800000u},  // Defend_AgainstEnemyResourceMul def 1
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1f0, 0xd23518u, 0x43480000u},  // Defend_MinimalResource def 200
};
static const Row kRowsC[] = {
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1f4, 0xd234ecu, 0x45fa0000u},  // CautionMove_Dist def 8000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1f8, 0xd234d4u, 0x459c4000u},  // CloseAttack_CollectDist def 5000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x1fc, 0xd234bcu, 0x453b8000u},  // CloseAttack_NearDist def 3000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x200, 0xd234a8u, 0x45fa0000u},  // CloseAttack_FarDist def 8000
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x204, 0xd23488u, 0x3fc00000u},  // CloseAttack_ExistingTargetMul def 1.5
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x208, 0xd23464u, 0x40000000u},  // CloseAttack_TargetGroupMemberMul def 2
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x214, 0xd23450u, 0x43960000u},  // Formation_UnitDist def 300
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x218, 0xd23430u, 0x41200000u},  // ComposeGroup_ReferenceWeight def 10
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x21c, 0xd23414u, 0x3e800000u},  // ComposeGroup_AttackSumMul def 0.25
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x220, 0xd233ecu, 0x40000000u},  // ComposeGroup_AttackerDontAttackPenalty def 2
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x224, 0xd233c4u, 0x40000000u},  // ComposeGroup_TargetDontAttackedPenalty def 2
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x228, 0xd233a8u, 0x3f800000u},  // ComposeGroup_RepeatPenalty def 1
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x22c, 0xd23384u, 0x3f000000u},  // ComposeGroup_SpeedBonusWeightRatio def 0.5
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x230, 0xd2336cu, 0x3f800000u},  // ComposeGroup_SpeedBonus def 1
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x234, 0xd2334cu, 0x3ecccccdu},  // ComposeGroup_GroupCostModifier def 0.4
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x238, 0xd23324u, 0x3f4ccccdu},  // ComposeGroup_AttackerAgainstTargetMul def 0.8
    {K_FDEF, 0, 0x054, 0x014, 0x000, 0x23c, 0xd232fcu, 0x3ecccccdu},  // ComposeGroup_TargetAgainstAttackerMul def 0.4
};

constexpr u32 kTable = 0xE0CD80u;   // const char* [97] unit class names (entry 96 is NULL in the exe: a name that
                                    // matches none of 0..95 makes the exe read address 0 -> same in the port)

template <class E>
inline void run_rows(E& e, u32 L, u32 blk, const Row* r, int n) {
    for (int i = 0; i < n; ++i, ++r) {
        if (r->kind == K_OPEN) {
            call_i(e, 0xB67800, L + r->obj, {L + r->tmp, r->name});   // LuaObject_GetByName
            continue;
        }
        u32 o = call_i(e, 0xB67800, L + r->obj, {L + (r->idx ? r->tmp2 : r->tmp), r->name});
        if (r->idx) o = call_i(e, 0xB67720, o, {L + r->tmp, (u32)r->idx});          // LuaObject_GetByIndex
        double st = r->kind == K_NUM ? call_d(e, 0xB66270, o, {})                    // LuaObject_GetNumber
                                     : call_d(e, 0xB66330, o, {r->kbits});           // LuaReference_GetFloatOrDefault
        e.wf(blk + r->dest, (float)st);                                              // fstp dword
        call_v(e, 0xB67700, L + r->tmp, {});                                         // LuaObject_Destruct
        if (r->idx) call_v(e, 0xB67700, L + r->tmp2, {});
    }
}

// inline strcmp of the exe (byte loop, 2 bytes per turn; only ==0 is used)
template <class E>
inline bool str_eq(E& e, u32 a, u32 b) {
    for (;;) {
        u8 x = e.r8(a);
        if (x != e.r8(b)) return false;
        if (!x) return true;
        ++a;
        ++b;
    }
}

// NativeString {u32 len; char* data} free: SizedStoragePool_GetSingleton()->ReturnBlock(data, len + 1, 1)
template <class E>
inline void str_free(E& e, u32 s) {
    u32 d = e.r32(s + 4);
    if (d) {
        u32 len = e.r32(s);
        u32 pool = call_i(e, 0x419CC0, 0, {});
        call_v(e, 0xBD1510, pool, {d, len + 1u, 1u});
    }
}

// NativeString built from a literal (Resize(len, 1) + memcpy(data, lit, len + 1))
template <class E>
inline void str_lit(E& e, u32 s, u32 lit, u32 len) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, 0x41DD40, s, {len, 1u});   // NativeString_Resize
    u32 d = e.r32(s + 4);
    if (d) call_i(e, 0xBF7680, 0, {d, lit, e.r32(s) + 1u});   // _memcpy (cdecl)
}

// a = GetByIndex(tbl, idx) -> ConstructStringOrDefault(tmp_s, "invalid") -> assign to NativeString dst (0xA366A3)
template <class E>
inline void sv_string(E& e, u32 L, u32 idx, u32 tmp_s, u32 dst) {
    u32 o = call_i(e, 0xB67720, L + 0x104, {L + 0x14, idx});
    u32 s = call_i(e, 0xB685C0, o, {L + tmp_s, 0xCF8594u});   // BSP_LuaObject_ConstructStringOrDefault
    if (L + dst != s) {
        call_v(e, 0x41DD40, L + dst, {e.r32(s), 1u});
        if (e.r32(s) != 0) call_i(e, 0xBF7680, 0, {e.r32(L + dst + 4), e.r32(s + 4), e.r32(L + dst)});
    }
    str_free(e, L + tmp_s);
    call_v(e, 0xB67700, L + 0x14, {});
}

// ForcedTargetWeight name-or-index field (0xA36AF6 / 0xA36C99): Lua string -> index in kTable, else integer
template <class E>
inline void ftw_key(E& e, u32 L, u32 idx, u32 str, u32 out, u32 flag) {
    u32 o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, idx});
    u8 is_s = (u8)call_i(e, 0xB660A0, o, {});   // LuaObject_IsString
    e.w8(L + 0x2B, is_s);
    call_v(e, 0xB67700, L + 0x14, {});
    if (e.r8(L + 0x2B)) {
        e.w32(L + str, 0);
        e.w32(L + str + 4, 0);
        o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, idx});
        u32 p = call_i(e, 0xB662B0, o, {});     // LuaObject_GetString
        if (p) {
            u32 n = 0;
            while (e.r8(p + n)) ++n;
            if (n) {
                u32 pool = call_i(e, 0x419CC0, 0, {});
                u32 a = call_i(e, 0xBD1120, pool, {n + 1u, 1u});   // SizedStoragePool_AllocateBlock
                e.w32(L + str + 4, a);
                e.w32(L + str, n);
                e.w8(n + a, 0);
                if (a) call_i(e, 0xBF7680, 0, {a, p, n});
            }
        }
        call_v(e, 0xB67700, L + 0x14, {});
        u32 found = 0xFFFFFFFFu;
        u32 d = call_i(e, 0x419CA0, L + str, {});   // NativeString_DataOrEmpty
        for (u32 k = 0; k < 0x61; ++k) {
            if (str_eq(e, d, e.r32(kTable + 4 * k))) {
                found = k;
                break;
            }
        }
        e.w32(L + out, found);
        e.w8(L + flag, 0);
        str_free(e, L + str);
    } else {
        o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, idx});
        e.w32(L + out, call_i(e, 0xB66290, o, {}));   // LuaObject_GetInteger
        call_v(e, 0xB67700, L + 0x14, {});
        e.w8(L + flag, 1);
    }
}

// SupportValues (0xA365B2, sets 0..2): rows SV01, SV02, ... = {nameA, nameB, value}
template <class E>
inline void support_values(E& e, u32 L, u32 self, u32 set) {
    call_i(e, 0xB67800, L + 0xE0, {L + 0x2C, 0xD232ECu});   // "SupportValues"
    if ((u8)call_i(e, 0xB661B0, L + 0x2C, {})) {             // LuaObject_IsTable
        call_v(e, 0xB65F50, L + 0x104, {});                  // LuaObject_Construct
        call_i(e, 0xBF7A6A, 0, {L + 0x184, 0xD232E4u, 1u});  // _sprintf(buf, "SV%02d", 1)
        e.w32(L + 0x90, 2);
        u32 o = call_i(e, 0xB67800, L + 0x2C, {L + 0x14, L + 0x184});
        call_v(e, 0xB67690, L + 0x104, {o});                 // LuaObject_Assign
        call_v(e, 0xB67700, L + 0x14, {});
        while ((u8)call_i(e, 0xB661B0, L + 0x104, {})) {
            e.w32(L + 0x4C, 0);
            e.w32(L + 0x50, 0);
            e.w32(L + 0x94, 0);
            e.w32(L + 0x98, 0);
            sv_string(e, L, 1, 0x12C, 0x4C);
            sv_string(e, L, 2, 0x134, 0x94);
            o = call_i(e, 0xB67720, L + 0x104, {L + 0x14, 3u});
            e.wf(L + 0x100, (float)call_d(e, 0xB66330, o, {0u}));   // GetFloatOrDefault(0.0f)
            call_v(e, 0xB67700, L + 0x14, {});
            e.w32(L + 0xB4, 0xFFFFFFFFu);
            e.w32(L + 0xB8, 0xFFFFFFFFu);
            e.w32(L + 0xFC, call_i(e, 0x419CA0, L + 0x4C, {}));
            e.w32(L + 0xF8, call_i(e, 0x419CA0, L + 0x94, {}));
            i32 ia, ib;
            for (u32 k = 0;;) {
                u32 t = e.r32(kTable + 4 * k);
                if (str_eq(e, e.r32(L + 0xFC), t)) e.w32(L + 0xB4, k);
                if (str_eq(e, e.r32(L + 0xF8), t)) e.w32(L + 0xB8, k);
                ia = (i32)e.r32(L + 0xB4);
                ib = (i32)e.r32(L + 0xB8);
                if (ia >= 0 && ib >= 0) break;
                if (++k >= 0x61) break;
            }
            if (ia >= 0 && ib >= 0) {
                e.w32(L + 0x13C, e.r32(L + 0xB4));
                e.w32(L + 0x140, e.r32(L + 0xB8));
                e.w32(L + 0x144, e.r32(L + 0x100));   // movss
                call_v(e, 0xA33530, set * 16u + self + 0xFA8u, {L + 0x13C});
            }
            str_free(e, L + 0x94);
            str_free(e, L + 0x4C);
            u32 nsv = e.r32(L + 0x90);
            call_i(e, 0xBF7A6A, 0, {L + 0x184, 0xD232E4u, nsv});
            e.w32(L + 0x90, nsv + 1u);
            o = call_i(e, 0xB67800, L + 0x2C, {L + 0x14, L + 0x184});
            call_v(e, 0xB67690, L + 0x104, {o});
            call_v(e, 0xB67700, L + 0x14, {});
        }
        call_v(e, 0xB67700, L + 0x104, {});
    }
    call_v(e, 0xB67700, L + 0x2C, {});
}

// ForcedTargetWeightValues (0xA36A55): rows {attacker, target, bool, [count, count2, bool], weight} -> 0xA32500
template <class E>
inline void forced_target_weights(E& e, u32 L) {
    call_i(e, 0xB67800, L + 0xE0, {L + 0x15C, 0xD232C8u});   // "ForcedTargetWeightValues"
    if (!(u8)call_i(e, 0xB661B0, L + 0x15C, {})) return;
    call_v(e, 0xB65F50, L + 0xBC, {});
    u32 o = call_i(e, 0xB67720, L + 0x15C, {L + 0x14, 1u});
    call_v(e, 0xB67690, L + 0xBC, {o});
    call_v(e, 0xB67700, L + 0x14, {});
    e.w32(L + 0x90, 2);
    while ((u8)call_i(e, 0xB661B0, L + 0xBC, {})) {
        ftw_key(e, L, 1, 0xD8, 0x2C, 0x49);
        ftw_key(e, L, 2, 0xD0, 0x30, 0x4A);
        o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 3u});
        e.w8(L + 0x34, (u8)call_i(e, 0xB66250, o, {}));   // LuaObject_GetBoolean
        call_v(e, 0xB67700, L + 0x14, {});
        o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 5u});
        u8 nil = (u8)call_i(e, 0xB65FB0, o, {});         // LuaObject_IsNil
        e.w8(L + 0x2B, nil == 0);
        call_v(e, 0xB67700, L + 0x14, {});
        u32 tmp;
        double st;
        if (e.r8(L + 0x2B)) {
            e.w8(L + 0x3C, 1);
            o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 4u});
            e.w32(L + 0x40, call_i(e, 0xB66290, o, {}));
            call_v(e, 0xB67700, L + 0x14, {});
            o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 5u});
            e.w32(L + 0x44, call_i(e, 0xB66290, o, {}));
            call_v(e, 0xB67700, L + 0x14, {});
            o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 6u});
            e.w8(L + 0x48, (u8)call_i(e, 0xB66250, o, {}));
            call_v(e, 0xB67700, L + 0x14, {});
            o = call_i(e, 0xB67720, L + 0xBC, {L + 0x14, 7u});
            st = call_d(e, 0xB66270, o, {});
            tmp = 0x14;
        } else {
            e.w8(L + 0x3C, 0);
            o = call_i(e, 0xB67720, L + 0xBC, {L + 0x1AC, 4u});
            st = call_d(e, 0xB66270, o, {});
            tmp = 0x1AC;
        }
        e.wf(L + 0x38, (float)st);
        call_v(e, 0xB67700, L + tmp, {});
        u32 set = e.r32(L + 0xB0);
        call_edx(e, 0xA32500, L + 0x2C, set & 0xFFFFFF00u, {set}, RET_VOID);   // BSP_Ai_ForcedTargetWeightInsert (dl=0)
        u32 row = e.r32(L + 0x90);
        o = call_i(e, 0xB67720, L + 0x15C, {L + 0x14, row});
        call_v(e, 0xB67690, L + 0xBC, {o});
        call_v(e, 0xB67700, L + 0x14, {});
        e.w32(L + 0x90, row + 1u);
    }
    call_v(e, 0xB67700, L + 0xBC, {});
}

static const u32 kParamSet[7] = {0xD23B14u, 0xD23AF8u, 0xD23ADCu, 0xD23AD0u, 0xD23AC0u, 0xD23AB4u, 0xD23AA0u};

template <class E>
void load_high_level_globals_a335d0(E& e, u32 self) {
    const u32 m = e.local_mark();
    const u32 L = e.local(0x6A0);
    e.w32(L + 0xF4, self);
    call_v(e, 0xB66BD0, L + 0x1C0, {});            // LuaStateOwner_Construct
    call_v(e, 0xB6A020, L + 0x1C0, {0x41u});       // LuaStateOwner_Open
    str_lit(e, L + 0x4C, 0xCE7CBCu, 0x1D);         // "Scripts\global\luaMW_init.lua"
    call_i(e, 0xB69D40, L + 0x1C0, {L + 0x4C, 0u});   // LuaStateOwner_RunScriptWithOverrides
    str_free(e, L + 0x4C);
    str_lit(e, L + 0x4C, 0xD23B44u, 0x27);         // "Scripts\datatables\HighLvlAIGlobals.lua"
    call_i(e, 0xB69D40, L + 0x1C0, {L + 0x4C, 0u});
    str_free(e, L + 0x4C);
    u32 g = call_i(e, 0xB67980, L + 0x1C0, {L + 0x170});   // LuaStateOwner_GetGlobals
    call_i(e, 0xB67800, g, {L + 0x118, 0xD23B30u});        // "HighLvlAIGlobals"
    call_v(e, 0xB67700, L + 0x170, {});
    for (u32 set = 0; set < 7; ++set) {
        e.w32(L + 0xB0, set);
        const u32 blk = set * 0x23Cu + self;
        call_v(e, 0xB65F50, L + 0xE0, {});
        u32 o = call_i(e, 0xB67800, L + 0x118, {L + 0x14, kParamSet[set]});
        call_v(e, 0xB67690, L + 0xE0, {o});
        call_v(e, 0xB67700, L + 0x14, {});
        run_rows(e, L, blk, kRowsA, (int)(sizeof(kRowsA) / sizeof(Row)));
        // Capture_ActAttackTargetWeightMul: table {mul, mul2} + {dist, dist2}, or a single number
        o = call_i(e, 0xB67800, L + 0x54, {L + 0x14, 0xD236A8u});
        e.w8(L + 0x2B, (u8)call_i(e, 0xB661B0, o, {}));
        call_v(e, 0xB67700, L + 0x14, {});
        if (e.r8(L + 0x2B)) {
            run_rows(e, L, blk, kRowsTbl, (int)(sizeof(kRowsTbl) / sizeof(Row)));
        } else {
            o = call_i(e, 0xB67800, L + 0x54, {L + 0x14, 0xD236A8u});
            e.wf(blk + 0x1AC, (float)call_d(e, 0xB66330, o, {0x40000000u}));   // def 2
            call_v(e, 0xB67700, L + 0x14, {});
            e.w32(blk + 0x1B0, xcopy(e.r32(blk + 0x1AC)));   // fld / fstp
            e.w32(blk + 0x1B4, 0x447A0000u);                 // 1000
            e.w32(blk + 0x1B8, 0x44FA0000u);                 // 2000
        }
        if (set < 3) {
            run_rows(e, L, blk, kRowsLt3, (int)(sizeof(kRowsLt3) / sizeof(Row)));
        } else {
            e.w32(blk + 0x1C4, 0x42480000u);   // 50
            e.w32(blk + 0x1C8, 0x41200000u);   // 10
            e.w32(blk + 0x1CC, 0x42F00000u);   // 120
        }
        run_rows(e, L, blk, kRowsB, (int)(sizeof(kRowsB) / sizeof(Row)));
        if (set < 3) {
            o = call_i(e, 0xB67800, L + 0x54, {L + 0x14, 0xD23500u});   // "Defend_ResourcePercent"
            e.wf(set * 4u + 0xF8A8BCu, (float)call_d(e, 0xB66330, o, {0x3EB33333u}));   // def 0.35
            call_v(e, 0xB67700, L + 0x14, {});
        }
        run_rows(e, L, blk, kRowsC, (int)(sizeof(kRowsC) / sizeof(Row)));
        if (set <= 2) support_values(e, L, self, set);
        forced_target_weights(e, L);
        call_v(e, 0xB67700, L + 0x15C, {});
        call_v(e, 0xB67700, L + 0x54, {});
        call_v(e, 0xB67700, L + 0x7C, {});
        call_v(e, 0xB67700, L + 0x148, {});
        call_v(e, 0xB67700, L + 0x68, {});
        call_v(e, 0xB67700, L + 0x9C, {});
        call_v(e, 0xB67700, L + 0xE0, {});
    }
    call_v(e, 0xB67700, L + 0x118, {});
    call_v(e, 0xB669A0, L + 0x1C0, {});   // LuaStateOwner_Close
    e.local_release(m);
}

}  // namespace ai_lua
}  // namespace hl
