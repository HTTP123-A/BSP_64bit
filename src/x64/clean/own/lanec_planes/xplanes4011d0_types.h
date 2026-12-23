// xplanes4011d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes4011d0 {
#pragma pack(push, 1)
struct PlaneSet;
struct Object_2;
struct Vector3f;
struct Matrix;
struct ActuatorChannel;
struct ActuatorBlock;
struct Object_7;
struct Object_8;
struct Object_9;
struct ShadowTextureHolder;
struct Math;
struct ShipAi;
struct CommandTarget;
struct Observer;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_20;
struct Object_19;
struct Object_18;
struct Node;
struct RenderChild;
struct Object_24;
struct Object_23;
struct Object_25;
struct Object_26;
struct GunBot;
struct EntityPose;
struct Vector3;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_34;
struct Recon;
struct Entity;
struct Object_36;
struct Object_37;
struct GameplayModifiers;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct RetainedReference;
struct Object_45;
struct ShadowCommand;
struct RenderTextureSurfaceOwner;
struct Object_48;
struct Object_49;

struct PlaneSet {
    u8 unknown_0[0x140];
    s32 count;
};
static_assert(sizeof(PlaneSet) == 0x144);
struct Object_2 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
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
    Vec3 place;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct ActuatorChannel {
    u8 enabled;
    u8 unknown_1[0x3];
    float position;
};
static_assert(sizeof(ActuatorChannel) == 0x8);
struct ActuatorBlock {
    u8 unknown_0[0x1C];
    Ref<Object_7> field_1C;
    Ref<Object_49> field_20;
    s32 field_24;
    ActuatorChannel field_28;
    u8 unknown_30[0x14];
    ActuatorChannel field_44;
    u8 unknown_4C[0x14];
    ActuatorChannel field_60;
    u8 unknown_68[0x14];
    float field_7C;
};
static_assert(sizeof(ActuatorBlock) == 0x80);
struct Object_7 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_7) == 0x60);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct ShadowTextureHolder {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(ShadowTextureHolder) == 0xC);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct ShipAi {
    s32 turnBudget08;
    u8 unknown_4[0x10];
    Ref<Observer> deadline158;
    float deadline15c;
    float field_1C;
    float value164;
    u8 unknown_24[0x1A0];
    s32 field_1C4;
    u8 unknown_1C8[0x4];
    s32 field_1CC;
    u8 unknown_1D0[0x8];
    Math field_1D8;
    u8 unknown_1DC[0x184];
    float field_360;
    u8 unknown_364[0x4];
    float field_368;
};
static_assert(sizeof(ShipAi) == 0x36C);
struct CommandTarget {
    u8 unknown_0[0x1];
    u8 isPlace;
    u8 unknown_2[0x2];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_17 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_17) == 0x2);
struct Object_16 {
    u8 field_0;
    Object_17 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_15 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_20 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_20) == 0x2);
struct Object_19 {
    u8 field_0;
    Object_20 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_18 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Node {
    u8 unknown_0[0xF0];
    u32 world;
    u8 unknown_F4[0x2C];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Node) == 0x12C);
struct RenderChild {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(RenderChild) == 0x18);
struct Object_24 {
    u8 items_0[1];
};
static_assert(sizeof(Object_24) == 0x1);
struct Object_23 {
    u8 unknown_0[0x4];
    Object_24 field_4;
    u8 unknown_5[0xF];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct GunBot {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(GunBot) == 0xC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_10C[0x42C];
    Ref<Object_32> field_538;
    u8 unknown_53C[0x444];
    float field_980;
    float field_984;
    u8 unknown_988[0x54];
    float field_9DC;
};
static_assert(sizeof(EntityPose) == 0x9E0);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_30 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    float field_0;
    float field_4;
    float field_8;
    Matrix field_C;
    Ref<GunBot> gunBot_4C;
    Matrix field_50;
    u32 field_90;
    u8 unknown_94[0x3C];
    u32 field_D0;
    u8 unknown_D4[0x3C];
    u32 field_110;
};
static_assert(sizeof(Object_31) == 0x114);
struct Object_32 {
    u8 unknown_0[0x520];
    float field_520;
};
static_assert(sizeof(Object_32) == 0x524);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Recon {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0xDC];
    Object_34 field_1E4;
    u8 unknown_1E8[0x350];
    Ref<Object_36> field_538;
};
static_assert(sizeof(Recon) == 0x53C);
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0xDC];
    Ref<Object_41> field_1E4;
    u8 unknown_1E8[0x350];
    Ref<Object_37> unitClass;
};
static_assert(sizeof(Entity) == 0x53C);
struct Object_36 {
    u8 unknown_0[0x70];
    s32 classId;
    u8 unknown_74[0x40];
    s32 field_B4;
};
static_assert(sizeof(Object_36) == 0xB8);
struct Object_37 {
    u8 unknown_0[0x70];
    s32 classId;
    u8 unknown_74[0x44];
    float field_B8;
};
static_assert(sizeof(Object_37) == 0xBC);
struct GameplayModifiers {
    u8 unknown_0[0x118];
    s32 field_118;
};
static_assert(sizeof(GameplayModifiers) == 0x11C);
struct Object_39 {
    u8 unknown_0[0x21C4];
    Ref<Object_40> field_21C4;
};
static_assert(sizeof(Object_39) == 0x21C8);
struct Object_40 {
    u8 unknown_0[4];
    float hour, morningStart, morningEnd, eveningStart, eveningEnd, night, fireMax;
    u8 unknown_20[0x14];
    float weather;
    u8 unknown_38[0x3C];
    float field_74;
    float field_78;
};
static_assert(sizeof(Object_40) == 0x7C);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_43> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    u32 field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    u32 field_1C;
};
static_assert(sizeof(Object_43) == 0x20);
struct RetainedReference {
    Ref<Object_45> field_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct ShadowCommand {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x20];
    s32 field_28;
};
static_assert(sizeof(ShadowCommand) == 0x2C);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x10);
struct Object_48 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
#pragma pack(pop)
}
