// xmenua9da60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua9da60e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct GuiListbox;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct StringMap;
struct Object_12;
struct Localization;
struct Object_13;
struct WideString;
struct SizedStoragePool;
struct Object_16;
struct Object_17;
struct LuaObject;
struct LuaStateOwner;
struct Object_20;
struct Object_21;
struct Bad_alloc_std;
struct Object_23;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct GuiListbox {
    u8 unknown_0[0xEC];
    s32 field_EC;
    u8 unknown_F0[0xC];
    Object_2 items;
    u8 unknown_104[0x4];
    Object_3 selection;
    u8 unknown_110[0x4];
    Ref<Object_7> field_114;
    u32 field_118;
    u32 field_11C;
    u8 unknown_120[0x8];
    u32 field_128;
    u8 unknown_12C[0x10];
    u32 field_13C;
    u8 unknown_140[0x8];
    u8 isPaged;
    u8 field_149;
    u8 unknown_14A[0xA];
    u32 itemCount;
    u32 pageSize;
    u8 unknown_15C[0x8];
    s32 firstOfPage;
    u8 unknown_168[0x4];
    Object_4 field_16C;
};
static_assert(sizeof(GuiListbox) == 0x178);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_6) == 0x78);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct StringMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringMap) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Localization {
    u8 items_0[20];
    StringMap field_14;
    u8 unknown_18[0x400C];
    Ref<u16> field_4024;
    s32 field_4028;
    u8 unknown_402C[0x8];
    Ref<u16> field_4034;
    s32 field_4038;
};
static_assert(sizeof(Localization) == 0x403C);
struct Object_13 {
    u32 field_0;
    Ref<u16> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct WideString {
    Ref<Localization> length;
    Ref<SizedStoragePool> text;
    Ref<Localization> localization_8;
    Ref<Localization> localization_C;
};
static_assert(sizeof(WideString) == 0x10);
struct SizedStoragePool {
    u8 config[2];
    u8 unknown_2[0x2];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_16 {
    u8 items_0[2];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_21> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_16> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u16 field_0;
};
static_assert(sizeof(Object_21) == 0x2);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
