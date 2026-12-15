// xships7465e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships7465e0e {
#pragma pack(push, 1)
struct RetainedReference;
struct LandFort;
struct Object_3;
struct PointEffect;
struct SessionMessage;
struct Object_6;
struct Object_7;

struct RetainedReference {
    s32 field_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct LandFort {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_6> field_538;
    u8 unknown_53C[0x204];
    Ref<PointEffect> pointEffect_740;
    RetainedReference field_744;
    float field_748;
};
static_assert(sizeof(LandFort) == 0x74C);
struct Object_3 {
    Ref<Object_7> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct PointEffect {
    float field_0;
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_6 {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 unknown_1C[0x144];
    Ref<Object_7> field_160;
    u8 unknown_164[0x4];
    float field_168;
    float field_16C;
};
static_assert(sizeof(Object_6) == 0x170);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
