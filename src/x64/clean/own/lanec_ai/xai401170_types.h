// xai401170_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai401170 {
#pragma pack(push, 1)
struct Object_2;
struct PilotAvoidBands;
struct Object_3;
struct Object_4;
struct Object_5;
struct Vector3;
struct PlaneWanderer;
struct Vector3f;
struct Object_9;
struct UnitClass;
struct Object_11;
struct PlaneFlight;
struct Plane;
struct SessionMessage;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct PilotBot;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct PooledStringList;
struct StringMapCI;
struct Object_31;
struct AwardTracker;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct LegacySboString;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Unit;
struct Camera;
struct Object_48;
struct Object_49;

struct Object_2 {
    float field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct PilotAvoidBands {
    u8 items_0[8];
    Object_2 field_8;
    u8 unknown_14[0xB0];
    s32 field_C4;
};
static_assert(sizeof(PilotAvoidBands) == 0xC8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    u8 unknown_8[0x8];
    Ref<Object_5> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3) == 0x18);
struct PlaneWanderer {
    float offset;
    float field_4;
    float field_8;
    Vector3 speed;
    u8 unknown_24[0xC];
    float mul;
    u8 enabled;
    u8 unknown_35[0x3];
    Ref<UnitClass> unitClass_38;
};
static_assert(sizeof(PlaneWanderer) == 0x3C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_9 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x6F4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_9) == 0x1FE8);
struct UnitClass {
    u8 unknown_0[0x520];
    u8 field_520;
    u8 unknown_521[0x20B];
    Ref<Object_11> field_72C;
    u8 unknown_730[0x284];
    s32 field_9B4;
    u8 unknown_9B8[0x20];
    s32 field_9D8;
};
static_assert(sizeof(UnitClass) == 0x9DC);
struct Object_11 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_11) == 0x3C);
struct PlaneFlight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlight) == 0x4);
struct Plane {
    u8 unknown_0[0x48];
    Ref<Object_41> parts;
    u8 unknown_4C[0x11];
    u8 dead;
    u8 unknown_5E[0x3];
    u8 isInMovie;
    u8 unknown_62[0x4D6];
    Ref<Object_21> field_538;
    u8 unknown_53C[0x358];
    float field_894;
    u8 unknown_898[0x14];
    float field_8AC;
    u8 unknown_8B0[0x14];
    float field_8C4;
    u8 unknown_8C8[0x14];
    float field_8DC;
    u8 unknown_8E0[0x20];
    s32 field_900;
    u8 field_904;
    u8 unknown_905[0x67];
    s32 field_96C;
    u8 unknown_970[0x64];
    Ref<Object_17> squadron;
    u8 unknown_9D8[0xC];
    float field_9E4;
    float field_9E8;
    float field_9EC;
    float field_9F0;
    float field_9F4;
    u8 field_9F8;
    u8 field_9F9;
    u8 field_9FA;
    u8 unknown_9FB[0xB5];
    PlaneFlight field_AB0;
    u8 unknown_AB4[0x18];
    float lateralMotion;
    u8 unknown_AD0[0x4C];
    float field_B1C;
    u8 unknown_B20[0xD4];
    Ref<Object_19> base;
    u8 hasAuxiliary;
    u8 unknown_BF9[0x3];
    float field_BFC;
    u8 unknown_C00[0x1];
    u8 field_C01;
    u8 unknown_C02[0xA];
    u8 field_C0C;
    u8 unknown_C0D[0x17];
    u8 hasMachineGun;
    u8 unknown_C25[0x1F];
    float field_C44;
    u8 unknown_C48[0x1A4];
    Ref<Object_16> field_DEC;
    u8 unknown_DF0[0x94];
    float field_E84;
    u8 field_E88;
    u8 unknown_E89[0x3];
};
static_assert(sizeof(Plane) == 0xE8C);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(SessionMessage) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x11];
    u8 field_11;
    u8 unknown_12[0x33];
    u8 field_45;
    u8 unknown_46[0x6];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(Object_16) == 0x50);
struct Object_17 {
    u8 unknown_0[0x360];
    u8 field_360;
    u8 unknown_361[0x3];
};
static_assert(sizeof(Object_17) == 0x364);
struct Object_18 {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(Object_18) == 0x190);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x3C];
    Ref<Object_48> field_3C;
    u8 unknown_40[0x3C];
    Ref<Object_49> field_7C;
};
static_assert(sizeof(Object_20) == 0x80);
struct Object_21 {
    u8 unknown_0[0x1FC];
    float field_1FC;
};
static_assert(sizeof(Object_21) == 0x200);
struct PilotBot {
    u8 unknown_0[0x58];
    Ref<Object_23> field_58;
    u32 field_5C;
    u32 field_60;
    u8 unknown_64[0x278];
    u8 field_2DC;
    u8 unknown_2DD[0x7];
    u8 field_2E4;
    u8 field_2E5;
    u8 unknown_2E6[0x2];
};
static_assert(sizeof(PilotBot) == 0x2E8);
struct Object_23 {
    s32 items_0[1];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    s32 field_0;
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 unknown_17[0x1];
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 unknown_17[0x1];
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PooledStringList) == 0xC);
struct StringMapCI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringMapCI) == 0x4);
struct Object_31 {
    Ref<Object_28> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct AwardTracker {
    u8 unknown_0[0x4];
    s32 blocks;
};
static_assert(sizeof(AwardTracker) == 0x8);
struct Object_33 {
    Ref<AwardTracker> awardTracker_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<AwardTracker> awardTracker_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_36) == 0x14);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_38 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    u8 unknown_0[0x44];
    Ref<Object_41> field_44;
    u8 unknown_48[0x3AC];
    Ref<Object_42> field_3F4;
    Ref<Object_43> field_3F8;
};
static_assert(sizeof(Object_41) == 0x3FC);
struct Object_42 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_42) == 0x84);
struct Object_43 {
    u8 unknown_0[0x34];
    Ref<Object_44> field_34;
};
static_assert(sizeof(Object_43) == 0x38);
struct Object_44 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_45 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct Unit {
    u8 unknown_0[0x104C];
    s32 field_104C;
};
static_assert(sizeof(Unit) == 0x1050);
struct Camera {
    u8 unknown_0[0x1D4];
    float field_1D4;
    u8 unknown_1D8[0x118];
    u32 state;
};
static_assert(sizeof(Camera) == 0x2F4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
#pragma pack(pop)
}
