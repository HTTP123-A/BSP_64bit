// xmission97efa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission97efa0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct WarningManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct LuaObject;
struct LuaObjectVector;
struct LuaReader;
struct Object_11;
struct Object_14;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    Ref<Object_4> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    Ref<Object_1> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct WarningManager {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1C];
    Ref<Object_14> field_24;
};
static_assert(sizeof(WarningManager) == 0x28);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    Ref<WarningManager> warningManager_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    s32 vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_11 {
    s32 field_0;
    LuaObjectVector field_4;
    u8 unknown_8[0xC];
    LuaReader field_14;
    LuaObjectVector field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
#pragma pack(pop)
}
