// xnetwork763a80_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork763a80 {
#pragma pack(push, 1)
struct SessionMessage63;
struct BitCursor;
struct SessionMessage;
struct SessionMessageRoot;
struct LuaBinding;
struct WeaponDirector;
struct SessionMessage36;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;

struct SessionMessage63 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u16 field_2C;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(SessionMessage63) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 kind;
    u8 unknown_11[0x7];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u32 entries;
    u8 unknown_24[0x28];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x68];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct SessionMessageRoot {
    s32 slots;
};
static_assert(sizeof(SessionMessageRoot) == 0x4);
struct LuaBinding {
    s32 slots;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 maximum00d7a248;
    u8 unknown_19[0x3];
};
static_assert(sizeof(LuaBinding) == 0x1C);
struct WeaponDirector {
    s32 table;
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct SessionMessage36 {
    s32 slots;
};
static_assert(sizeof(SessionMessage36) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
