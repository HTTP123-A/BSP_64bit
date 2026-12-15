// xships7ab360e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships7ab360e {
#pragma pack(push, 1)
struct CommandBuilding;
struct FixedStepCallback;
struct MParatrooper;
struct Matrix;
struct Object_5;
struct Object_6;
struct EntityPose;
struct Object_8;
struct Object_9;
struct Party;
struct SessionMessage;
struct Object_12;
struct Object_13;
struct ReconTableScope;
struct Object_15;
struct Object_16;
struct World;

struct CommandBuilding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandBuilding) == 0x4);
struct FixedStepCallback {
    s32 prev;
};
static_assert(sizeof(FixedStepCallback) == 0x4);
struct MParatrooper {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x2C];
    s32 field_54;
    u8 unknown_58[0x1C];
    u8 field_74;
    u8 unknown_75[0xB];
    Ref<Object_5> field_80;
    float field_84;
    float field_88;
    u8 field_8C;
    u8 unknown_8D[0x1];
    u8 field_8E;
    u8 unknown_8F[0x15];
    float field_A4;
    s32 field_A8;
    float field_AC;
    float field_B0;
    s32 field_B4;
    s32 field_B8;
    u8 unknown_BC[0x4];
    s32 field_C0;
    s32 field_C4;
    u8 field_C8;
    u8 unknown_C9[0x7];
    float field_D0;
    u8 unknown_D4[0x28];
    CommandBuilding field_FC;
    float field_100;
    u8 unknown_104[0x6C];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    Ref<Object_12> field_314;
    u8 unknown_318[0xC4];
    Ref<MParatrooper> mParatrooper_3DC;
    u8 unknown_3E0[0x4];
    FixedStepCallback field_3E4;
    u8 unknown_3E8[0x70];
    u8 field_458;
    u8 unknown_459[0xF];
    float field_468;
    float field_46C;
    u8 field_470;
    u8 field_471;
    u8 field_472;
    u8 unknown_473[0x1];
    float field_474;
    s32 field_478;
    float field_47C;
    float field_480;
    float field_484;
    u8 field_488;
    u8 unknown_489[0x3];
    s32 field_48C;
    u8 field_490;
    u8 unknown_491[0x3];
    float field_494;
    u8 unknown_498[0x20];
    s32 field_4B8;
};
static_assert(sizeof(MParatrooper) == 0x4BC);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
};
static_assert(sizeof(Matrix) == 0x1C);
struct Object_5 {
    u8 unknown_0[0xC];
    Ref<Object_6> field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct EntityPose {
    Ref<Object_16> field_0;
    u8 unknown_4[0x50];
    Ref<Party> party_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x33];
    CommandBuilding field_FC;
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_8 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
};
static_assert(sizeof(Object_8) == 0x1FE8);
struct Object_9 {
    u8 unknown_0[0x54];
    Ref<Party> party_54;
    u8 unknown_58[0x310];
    float field_368;
};
static_assert(sizeof(Object_9) == 0x36C);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x11C];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(SessionMessage) == 0x12C);
struct Object_12 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0xE8];
    float field_F8;
};
static_assert(sizeof(Object_12) == 0xFC);
struct Object_13 {
    u8 unknown_0[0x10];
    float field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct ReconTableScope {
    s32 vtable00;
    Ref<Object_15> field_4;
};
static_assert(sizeof(ReconTableScope) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x19C];
    s32 field_19C;
};
static_assert(sizeof(Object_16) == 0x1A0);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
