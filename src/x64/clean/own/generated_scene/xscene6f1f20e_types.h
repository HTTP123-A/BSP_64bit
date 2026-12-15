// xscene6f1f20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene6f1f20e {
#pragma pack(push, 1)
struct CommandBuildingPowerupBinding;
struct PointerArray;
struct CommandBuilding;
struct Object_4;
struct Object_5;
struct Object_6;
struct SessionMessage;
struct Game;
struct Object_9;
struct EntityPose;
struct BuildingPad;
struct GarrisonEntry;
struct Object_13;
struct Object_14;
struct ScenePropertyBag;
struct Object_16;
struct WarningManager;

struct CommandBuildingPowerupBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandBuildingPowerupBinding) == 0x4);
struct PointerArray {
    Ref<Object_14> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct CommandBuilding {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x68];
    Ref<Object_6> field_C0;
    u8 unknown_C4[0x694];
    CommandBuildingPowerupBinding field_758;
    u8 unknown_75C[0x8];
    Ref<Object_4> field_764;
    u8 unknown_768[0x4];
    s32 field_76C;
    s32 field_770;
    u8 unknown_774[0x1C];
    u8 field_790;
    u8 unknown_791[0x3];
    Ref<Object_9> field_794;
    s32 field_798;
    u8 unknown_79C[0x4];
    s32 captureRange;
    s32 field_7A4;
    float field_7A8;
    s32 field_7AC;
    s32 field_7B0;
    s32 field_7B4;
    u8 unknown_7B8[0xC];
    s32 landingRange;
    s32 inferiorRange;
    s32 landingPointRange;
    s32 field_7D0;
    u8 unknown_7D4[0x4];
    float field_7D8;
    PointerArray field_7DC;
};
static_assert(sizeof(CommandBuilding) == 0x7E4);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 direction;
    u8 entries;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_16> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct Object_9 {
    Ref<BuildingPad> buildingPad_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct BuildingPad {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(BuildingPad) == 0x108);
struct GarrisonEntry {
    u8 unknown_0[0x58];
    Ref<Object_13> field_58;
};
static_assert(sizeof(GarrisonEntry) == 0x5C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_16 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_16) == 0x2C);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
