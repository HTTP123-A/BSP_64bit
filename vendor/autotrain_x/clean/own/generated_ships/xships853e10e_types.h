// xships853e10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships853e10e {
#pragma pack(push, 1)
struct SubmarineUnit;
struct Object_2;
struct LuaReader;
struct Object_5;
struct Object_3;
struct Object_6;
struct Object_7;
struct EntityHandleTable;
struct Object_9;
struct Object_10;
struct ScenePropertyBag;

struct SubmarineUnit {
    u8 unknown_0[0x48];
    Ref<Object_10> field_48;
    u8 unknown_4C[0x74];
    Ref<Object_6> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x5B0];
    s32 field_6B8;
    u8 unknown_6BC[0xB48];
    float field_1204;
    u8 unknown_1208[0x24];
    s32 field_122C;
    u32 field_1230;
    u32 field_1234;
    u8 unknown_1238[0x30];
    u32 field_1268;
    u8 unknown_126C[0x4];
    u32 field_1270;
    u8 unknown_1274[0x5];
    u8 field_1279;
    u8 unknown_127A[0x2];
    u32 field_127C;
    u32 field_1280;
};
static_assert(sizeof(SubmarineUnit) == 0x1284);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct LuaReader {
    float vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_5 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_3 {
    float field_0;
    LuaReader field_4;
    u8 unknown_8[0x4];
    float field_C;
    u8 unknown_10[0xC];
    Object_5 field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(Object_3) == 0x34);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<EntityHandleTable> entityHandleTable_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct Object_9 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_9) == 0x1FE8);
struct Object_10 {
    u8 unknown_0[0x44];
    Ref<Object_10> field_44;
};
static_assert(sizeof(Object_10) == 0x48);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
