// xships4a5aa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4a5aa0e {
#pragma pack(push, 1)
struct BreakupRegistry;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct ShipIdleActors;
struct Object_7;
struct LandingLane;
struct PathObject;
struct MissionEntity;
struct ShipPart;
struct ShipPartClass;

struct BreakupRegistry {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(BreakupRegistry) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_3>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct ShipIdleActors {
    s32 field_0;
    u8 unknown_4[0x1C];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x8];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    Object_6 field_60;
    u8 unknown_70[0x4];
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    u8 unknown_84[0x4];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(ShipIdleActors) == 0x94);
struct Object_7 {
    u8 unknown_0[0x21D0];
    s32 field_21D0;
};
static_assert(sizeof(Object_7) == 0x21D4);
struct LandingLane {
    s32 field_0;
    u8 unknown_4[0x1C];
    Ref<PathObject> pathObject_20;
    u8 unknown_24[0xC];
    s32 field_30;
    u8 unknown_34[0x4];
    float field_38;
    float field_3C;
    u8 unknown_40[0x44];
    float field_84;
    u8 unknown_88[0x50];
    s32 field_D8;
    u8 unknown_DC[0xA4];
    u8 field_180;
    u8 unknown_181[0x3];
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
};
static_assert(sizeof(LandingLane) == 0x19C);
struct PathObject {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(PathObject) == 0x10);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct ShipPart {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x14];
    s32 field_188;
    float field_18C;
};
static_assert(sizeof(ShipPart) == 0x190);
struct ShipPartClass {
    s32 field_0;
    u8 unknown_4[0x24];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(ShipPartClass) == 0x5C);
#pragma pack(pop)
}
