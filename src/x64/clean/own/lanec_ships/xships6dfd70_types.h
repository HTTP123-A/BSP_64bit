// xships6dfd70_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6dfd70 {
#pragma pack(push, 1)
struct Battleship;
struct UnitList;
struct Object_2;
struct Object_4;
struct BulletBase;
struct MParatrooper;
struct Object_7;
struct Object_8;
struct BombProjectile;
struct SessionMessage;
struct Object_11;
struct WarningManager;
struct Object_13;
struct Observer;
struct ObserverMember;
struct BombClass;
struct Object_17;
struct Matrix;
struct Object_20;
struct Object_18;
struct Object_21;
struct SceneNode;
struct Object_24;
struct MMultipleBombPlatform;
struct GunFireMessage;
struct BitCursor;

struct Battleship {
    u8 unknown_0[0x30];
    Ref<Object_2> field_30;
};
static_assert(sizeof(Battleship) == 0x34);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_2 {
    u8 unknown_0[0xB4];
    UnitList field_B4;
    Ref<Object_4> field_B8;
};
static_assert(sizeof(Object_2) == 0xBC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Battleship> battleship_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct BulletBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BulletBase) == 0x4);
struct MParatrooper {
    u8 unknown_0[0x310];
    BulletBase field_310;
    Ref<Object_8> field_314;
    u8 unknown_318[0x140];
    u8 field_458;
    u8 unknown_459[0x3];
};
static_assert(sizeof(MParatrooper) == 0x45C);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct BombProjectile {
    u8 unknown_0[0x314];
    Ref<Object_11> field_314;
};
static_assert(sizeof(BombProjectile) == 0x318);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_11 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct WarningManager {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(WarningManager) == 0x18);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct BombClass {
    u8 unknown_0[0x50];
    float field_50;
};
static_assert(sizeof(BombClass) == 0x54);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_17) == 0x40);
struct Matrix {
    u8 unknown_0[0x20];
    float forward;
    float field_24;
    float field_28;
};
static_assert(sizeof(Matrix) == 0x2C);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<BombClass> bombClass_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4C];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(Object_20) == 0x78);
struct Object_18 {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x1C];
    Matrix field_74;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x18];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x203];
    Object_20 field_310;
};
static_assert(sizeof(Object_18) == 0x388);
struct Object_21 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_21) == 0x19D0);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct MMultipleBombPlatform {
    u8 unknown_0[0x504];
    Object_24 field_504;
    u8 unknown_50C[0x160];
    s32 field_66C;
};
static_assert(sizeof(MMultipleBombPlatform) == 0x670);
struct GunFireMessage {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(GunFireMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
