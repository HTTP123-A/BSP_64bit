// xscene4f2410e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4f2410e {
#pragma pack(push, 1)
struct TickRegistration;
struct TrafficRecord;
struct LandConvoy;
struct Geometry;
struct Object_6;
struct Object_7;
struct PolygonPartition;
struct Object_8;
struct Object_9;
struct Object_10;
struct CharacterString;
struct Logic_error_std;
struct SceneClassMap;

struct TickRegistration {
    s32 field_0;
};
static_assert(sizeof(TickRegistration) == 0x4);
struct TrafficRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficRecord) == 0x4);
struct LandConvoy {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    TickRegistration field_310;
    u8 unknown_314[0x30];
    TrafficRecord field_344;
    u8 unknown_348[0x50];
    s32 field_398;
    s32 field_39C;
    s32 field_3A0;
    u8 unknown_3A4[0x24];
    u8 field_3C8;
    u8 unknown_3C9[0x3];
};
static_assert(sizeof(LandConvoy) == 0x3CC);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Geometry) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct PolygonPartition {
    s32 field_0;
    s32 field_4;
    Ref<Object_9> field_8;
    Object_6 field_C;
    u8 unknown_18[0x4];
    Object_7 field_1C;
    u8 unknown_24[0x8];
    u32 field_2C;
    u8 unknown_30[0xC];
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x20];
    float field_64;
};
static_assert(sizeof(PolygonPartition) == 0x68);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct SceneClassMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneClassMap) == 0x4);
#pragma pack(pop)
}
