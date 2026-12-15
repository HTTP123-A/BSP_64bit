// xscene5ca970e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5ca970e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct WideString;
struct ChatOverlayLine;
struct Object_7;
struct Object_6;
struct ChatHistoryLine;
struct Unit;
struct PooledStringList;
struct StringMapCI;
struct Entity;
struct Length_error_std;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct IntMapRecord;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct WideString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WideString) == 0x4);
struct ChatOverlayLine {
    float field_0;
    WideString field_4;
    u8 unknown_8[0x4];
    String field_C;
    s32 field_14;
};
static_assert(sizeof(ChatOverlayLine) == 0x18);
struct Object_7 {
    u8 unknown_0[0x8];
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_6 {
    float field_0;
    Object_7 field_4;
};
static_assert(sizeof(Object_6) == 0x18);
struct ChatHistoryLine {
    u8 unknown_0[0x8];
    String field_8;
    s32 field_10;
};
static_assert(sizeof(ChatHistoryLine) == 0x14);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct PooledStringList {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PooledStringList) == 0xC);
struct StringMapCI {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
};
static_assert(sizeof(StringMapCI) == 0x14);
struct Entity {
    u8 unknown_0[0xC24];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Entity) == 0xC28);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_14 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_16> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_16> field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u16 field_C;
    u8 unknown_E[0x7];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct IntMapRecord {
    s32 field_0;
    Object_19 field_4;
};
static_assert(sizeof(IntMapRecord) == 0xC);
#pragma pack(pop)
}
