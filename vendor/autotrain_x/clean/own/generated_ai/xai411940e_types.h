// xai411940e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai411940e {
#pragma pack(push, 1)
struct Length_error_std;
struct BotStateVector;
struct BotStatePairs;
struct BotStateRegistry;
struct Object_5;
struct Object_7;
struct AvoidZoneManager;
struct Object_8;
struct Geometry;
struct Object_10;
struct AvoidZoneSegment;
struct Object_12;
struct Object_13;
struct AvoidZoneSegmentList;
struct Object_15;
struct Object_16;

struct Length_error_std {
    s32 field_0;
};
static_assert(sizeof(Length_error_std) == 0x4);
struct BotStateVector {
    u8 unknown_0[0x4];
    Ref<BotStatePairs> botStatePairs_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(BotStateVector) == 0x10);
struct BotStatePairs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStatePairs) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
    BotStateVector field_4;
};
static_assert(sizeof(BotStateRegistry) == 0x14);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
    Ref<Object_16> criticalSection[1];
    Object_7 groupSlots;
    u8 unknown_10[0x48];
    s32 groupCount;
};
static_assert(sizeof(AvoidZoneManager) == 0x5C);
struct Object_8 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Geometry) == 0x10);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct AvoidZoneSegment {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(AvoidZoneSegment) == 0x20);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct AvoidZoneSegmentList {
    Ref<Object_15> field_0;
};
static_assert(sizeof(AvoidZoneSegmentList) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    Ref<Object_15> field_10;
    u8 unknown_14[0x4];
    Ref<Object_15> field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_16 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
#pragma pack(pop)
}
