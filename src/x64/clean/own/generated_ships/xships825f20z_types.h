// xships825f20z_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships825f20z {
#pragma pack(push, 1)
struct UnitOrderRing;
struct UnitWake;
struct Battleship;
struct Matrix;
struct ShipUnit;
struct Object_6;
struct Object_7;
struct UnitController;
struct Object_9;
struct EntityPose;
struct Object_11;
struct Object_12;
struct SceneNode;
struct Object_14;
struct GameplayModifiers;
struct UnitGroup;
struct GameWorld;

struct UnitOrderRing {
    u8 unknown_0[0x140];
    s32 readCursor;
    s32 writeCursor;
    float currentParamA;
    float currentParamB;
};
static_assert(sizeof(UnitOrderRing) == 0x150);
struct UnitWake {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitWake) == 0x4);
struct Battleship {
    u8 unknown_0[0x528];
    UnitOrderRing field_528;
    u8 field_678;
    u8 unknown_679[0x4B];
    float field_6C4;
    u8 unknown_6C8[0xC];
    u8 field_6D4;
    u8 unknown_6D5[0x15B];
    s32 field_830;
    u8 unknown_834[0x88];
    float field_8BC;
    UnitWake field_8C0;
    u8 unknown_8C4[0x3F0];
    float field_CB4;
    u8 unknown_CB8[0x14];
    float field_CCC;
    u8 unknown_CD0[0x38];
    Ref<UnitController> unitController_D08;
    u8 unknown_D0C[0x10];
    float field_D1C;
    float field_D20;
    float field_D24;
    float field_D28;
    u8 unknown_D2C[0x14];
    float field_D40;
    u8 unknown_D44[0xD0];
    float field_E14;
    float field_E18;
    u8 unknown_E1C[0x4];
    s32 field_E20;
    u8 unknown_E24[0x24];
    float field_E48;
};
static_assert(sizeof(Battleship) == 0xE4C);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float forward;
    float field_24;
    float field_28;
};
static_assert(sizeof(Matrix) == 0x2C);
struct ShipUnit {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x8];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x11];
    u8 field_5D;
    u8 unknown_5E[0x3];
    u8 field_61;
    u8 unknown_62[0x12];
    Matrix field_74;
    u8 unknown_A0[0x24];
    s32 field_C4;
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 field_10C;
    u8 unknown_10D[0x177];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x80];
    u8 movedSellTime[4];   // +308: units::RoleState::sellTime
    u8 unknown_30C[0x34];
    float field_340;
    u8 unknown_344[0x1F4];
    Ref<Object_12> field_538;
    u8 unknown_53C[0x22C];
    u8 field_768;
    u8 unknown_769[0x3];
    float field_76C;
    u8 unknown_770[0x10];
    u8 field_780;
    u8 unknown_781[0x3];
    float field_784;
    u8 unknown_788[0x10];
    u8 field_798;
    u8 unknown_799[0x3];
    float field_79C;
    u8 unknown_7A0[0x10];
    u8 field_7B0;
    u8 unknown_7B1[0x3];
    float field_7B4;
    u8 unknown_7B8[0x10];
    u8 field_7C8;
    u8 unknown_7C9[0x3];
    float field_7CC;
    u8 unknown_7D0[0x10];
    u8 field_7E0;
    u8 unknown_7E1[0x3];
    float field_7E4;
    u8 unknown_7E8[0x10];
    u8 field_7F8;
    u8 unknown_7F9[0x3];
    float field_7FC;
    u8 unknown_800[0x10];
    u8 field_810;
    u8 unknown_811[0x3];
    float field_814;
    u8 unknown_818[0xC];
    u8 field_824;
    u8 unknown_825[0x3];
    float field_828;
    float field_82C;
    u8 unknown_830[0x154];
    s32 field_984;
    u8 unknown_988[0x38];
    float field_9C0;
    u8 unknown_9C4[0x14];
    float field_9D8;
    u8 unknown_9DC[0x9];
    u8 field_9E5;
    u8 unknown_9E6[0xB2];
    u8 items_A98[1];
    u8 unknown_A99[0xA7];
    s32 field_B40;
    u8 unknown_B44[0x4D4];
    Ref<Object_9> field_1018;
    u8 unknown_101C[0x16C];
    float field_1188;
    u8 field_118C;
    u8 unknown_118D[0x83];
    s32 field_1210;
};
static_assert(sizeof(ShipUnit) == 0x1214);
struct Object_6 {
    u8 unknown_0[0xB38];
    u8 field_B38;
    u8 unknown_B39[0x3];
};
static_assert(sizeof(Object_6) == 0xB3C);
struct Object_7 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x1D7];
    Ref<Object_7> field_208;
};
static_assert(sizeof(Object_7) == 0x20C);
struct UnitController {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(UnitController) == 0x30);
struct Object_9 {
    u8 unknown_0[0x394];
    s32 field_394;
};
static_assert(sizeof(Object_9) == 0x398);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_11 {
    u8 unknown_0[0x3F4];
    float field_3F4;
    u8 unknown_3F8[0x38];
    float field_430;
    u8 unknown_434[0x80];
    float field_4B4;
};
static_assert(sizeof(Object_11) == 0x4B8);
struct Object_12 {
    u8 unknown_0[0xA0];
    float field_A0;
    u8 unknown_A4[0x4];
    float field_A8;
    u8 unknown_AC[0x4];
    float field_B0;
    u8 unknown_B4[0x754];
    float field_808;
    float field_80C;
    float field_810;
};
static_assert(sizeof(Object_12) == 0x814);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_14 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
};
static_assert(sizeof(Object_14) == 0x19F4);
struct GameplayModifiers {
    u8 unknown_0[0xB8];
    s32 field_B8;
};
static_assert(sizeof(GameplayModifiers) == 0xBC);
struct UnitGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGroup) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
#pragma pack(pop)
}
