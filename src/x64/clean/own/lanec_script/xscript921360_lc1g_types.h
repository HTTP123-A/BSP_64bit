// xscript921360_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript921360_lc1g {
#pragma pack(push, 1)
struct Object_2;
struct LuaWatchList;
struct LuaObject;
struct Object_5;
struct LuaValue;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct Object_10;

struct Object_2 {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LuaWatchList {
    u8 unknown_0[0x4];
    Object_2 field_4;
};
static_assert(sizeof(LuaWatchList) == 0xC);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    Ref<char> accuracy20percentRange;
    s32 tracked;
    s32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_5 {
    u8 unknown_0[0x3];
    u8 field_3;
    String field_4;
};
static_assert(sizeof(Object_5) == 0xC);
struct LuaValue {
    u8 unknown_0[0xC];
    Ref<Object_7> field_C;
};
static_assert(sizeof(LuaValue) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_10) == 0x178);
#pragma pack(pop)
}
