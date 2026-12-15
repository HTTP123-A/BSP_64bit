// xships745a80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships745a80e {
#pragma pack(push, 1)
struct LandFort;
struct Object_2;
struct PointEffect;
struct SessionMessage;
struct Object_5;
struct Object_6;
struct Object_7;

struct LandFort {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_5> field_538;
    u8 unknown_53C[0x204];
    Ref<Object_7> field_740;
    Ref<PointEffect> pointEffect_744;
    float field_748;
};
static_assert(sizeof(LandFort) == 0x74C);
struct Object_2 {
    Ref<Object_6> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct PointEffect {
    float field_0;
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 direction;
    u8 unknown_20[0x4];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x124];
    Ref<Object_6> field_144;
    s32 field_148;
    u8 unknown_14C[0x1C];
    float field_168;
    float field_16C;
};
static_assert(sizeof(Object_5) == 0x170);
struct Object_6 {
    Ref<Object_6> items_0[2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
