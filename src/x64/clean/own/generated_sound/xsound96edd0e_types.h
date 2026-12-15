// xsound96edd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound96edd0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct TrafficPairMap;
struct Object_4;
struct Object_6;
struct MessageRecordMap;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct Object_2 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct TrafficPairMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficPairMap) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    TrafficPairMap field_8;
    Ref<Object_2> field_C;
    s32 field_10;
    String field_14;
    Ref<Object_3> field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_6 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct MessageRecordMap {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(MessageRecordMap) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x21DC];
    Ref<Object_9> field_21DC;
};
static_assert(sizeof(Object_10) == 0x21E0);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
#pragma pack(pop)
}
