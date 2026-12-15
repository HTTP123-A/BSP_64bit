// xshared9b33d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared9b33d0 {
#pragma pack(push, 1)
struct BotTaskLand;
struct Object_2;
struct Object_3;
struct PilotBot;
struct BotApproachTargetRef;
struct BotApproachLevelBomb;
struct ArchiveReaderRef;
struct Object_8;
struct Object_9;
struct Object_10;
struct BotStateLevelBombAttackRun;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Bot;
struct TargetDescriptor;
struct EntityCommand;
struct Matrix;
struct Object_20;
struct EntityPose;
struct Object_23;
struct PlaneClass;
struct Object_25;
struct Object_26;
struct Object_27;
struct BotStateLevelBombMoveTo;
struct Object_29;
struct BotStateRegistry;
struct BotTaskLevelBomb;
struct Unit;
struct Object_33;
struct ArchiveWriterRef;
struct Object_35;
struct Object_36;
struct Object_37;

struct BotTaskLand {
    u8 unknown_0[0x310];
    Ref<Object_2> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
};
static_assert(sizeof(BotTaskLand) == 0x3FC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_3) == 0x10);
struct PilotBot {
    Ref<Object_13> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachLevelBomb {
    s32 speedRatio24;
    PilotBot rounds2c;
    Ref<Object_10> projtime74;
    u8 unknown_C[0xC];
    u8 dropAltB0;
    u8 field_19;
    u8 unknown_1A[0x12];
    s32 timeErrorC4;
    BotApproachTargetRef stepC8;
    u8 unknown_34[0x18];
    float field_4C;
    float field_50;
    float field_54;
    u8 unknown_58[0x4C];
    float field_A4;
    s32 field_A8;
    float field_AC;
    float field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    u8 field_CC;
    u8 field_CD;
    u8 unknown_CE[0x2];
    u32 field_D0;
};
static_assert(sizeof(BotApproachLevelBomb) == 0xD4);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x458];
    s32 field_458;
};
static_assert(sizeof(Object_9) == 0x45C);
struct Object_10 {
    u8 unknown_0[0x188];
    float field_188;
};
static_assert(sizeof(Object_10) == 0x18C);
struct BotStateLevelBombAttackRun {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(BotStateLevelBombAttackRun) == 0x28);
struct Object_12 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    double field_C;
    Vec3 field_14;
    Vec3 field_20;
    double field_2C;
    Vec3 field_34;
    Vec3 field_40;
    u32 field_4C;
};
static_assert(sizeof(Object_12) == 0x50);
struct Object_13 {
    Ref<Bot> bot_0[1];
    Ref<EntityPose> field_4;
    Ref<PlaneClass> planeClass_8;
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<Object_13> field_18;
    u8 unknown_1C[0x90];
    float field_AC;
    float field_B0;
    float field_B4;
    u8 unknown_B8[0x4];
    float field_BC;
    s32 field_C0;
    u8 unknown_C4[0x4];
    s32 field_C8;
    u8 field_CC;
    u8 unknown_CD[0x1];
    u8 field_CE;
    u8 unknown_CF[0x1];
    float field_D0;
    u8 unknown_D4[0x4];
    float field_D8;
    u8 unknown_DC[0x1D4];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    float field_2C0;
    u8 unknown_2C4[0x4];
    float field_2C8;
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(Object_13) == 0x2DC);
struct Object_14 {
    u8 unknown_0[0x19CC];
    Ref<Object_15> field_19CC;
};
static_assert(sizeof(Object_14) == 0x19D0);
struct Object_15 {
    u8 unknown_0[0x13C];
    Ref<Object_16> field_13C;
};
static_assert(sizeof(Object_15) == 0x140);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<Bot> bot_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Bot {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x6C];
    u16 field_174;
    u8 unknown_176[0x238];
    u8 field_3AE;
    u8 unknown_3AF[0x1];
};
static_assert(sizeof(Bot) == 0x3B0);
struct TargetDescriptor {
    u8 kind;
    u8 hasEntity;
    u8 unknown_2[0x2];
};
static_assert(sizeof(TargetDescriptor) == 0x4);
struct EntityCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityCommand) == 0x4);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_20 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 field_10C;
    u8 unknown_10D[0x67];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_20) == 0x178);
struct EntityPose {
    u8 unknown_0[0x3C];
    Ref<EntityPose> parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldValid;
    u8 unknown_C9[0x3];
    float world;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(EntityPose) == 0x110);
struct Object_23 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct PlaneClass {
    u8 unknown_0[0x188];
    float topSpeed;
    u8 unknown_18C[0xDC];
    float field_268;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct BotStateLevelBombMoveTo {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    u8 unknown_8[0x34];
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(BotStateLevelBombMoveTo) == 0x4C);
struct Object_29 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    double field_C;
    double field_14;
    u32 field_1C;
};
static_assert(sizeof(Object_29) == 0x20);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTaskLevelBomb {
    u8 unknown_0[0x310];
    Ref<Object_33> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x24];
    s32 field_424;
    u8 unknown_428[0xAC];
    BotStateRegistry field_4D4;
};
static_assert(sizeof(BotTaskLevelBomb) == 0x4D8);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_36) == 0x10);
struct Object_37 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_37) == 0x1C);
#pragma pack(pop)
}
