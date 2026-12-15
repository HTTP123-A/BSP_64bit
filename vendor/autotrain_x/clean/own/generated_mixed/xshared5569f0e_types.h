// xshared5569f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared5569f0e {
#pragma pack(push, 1)
struct PooledStringList;
struct Object_3;
struct CG;
struct Object_5;
struct Object_6;
struct OptionalVector3;
struct Object_8;
struct HudMapScreen;
struct Object_10;
struct VoiceLine;
struct Object_12;
struct Record14;
struct Object_14;
struct Bad_alloc_std;

struct PooledStringList {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u8 unknown_C[0x291];
    u8 field_29D;
    u8 unknown_29E[0x2];
};
static_assert(sizeof(Object_6) == 0x2A0);
struct OptionalVector3 {
    u8 unknown_0[0x1];
    u8 field_1;
    u8 unknown_2[0x6];
    Vec3 field_8;
};
static_assert(sizeof(OptionalVector3) == 0x14);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct HudMapScreen {
    s32 table;
    Ref<Object_10> links;
};
static_assert(sizeof(HudMapScreen) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct VoiceLine {
    s32 record;
    Ref<VoiceLine> speaker;
    Ref<VoiceLine> voiceLine_8;
    s32 duration;
};
static_assert(sizeof(VoiceLine) == 0x10);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Record14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Record14) == 0x14);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
