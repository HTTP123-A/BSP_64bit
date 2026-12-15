// xnetworka49220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka49220e {
#pragma pack(push, 1)
struct XLiveVoice;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct XenonSystemManager;
struct Platform;

struct XLiveVoice {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x64];
    u16 field_6C;
    u8 unknown_6E[0x2];
    s32 field_70;
    s32 field_74;
    Ref<Object_4> field_78;
    u32 field_7C;
    Ref<Object_2> field_80;
    s32 field_84;
    u8 unknown_88[0x3C];
    s32 field_C4;
    u8 unknown_C8[0x3C];
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    u8 unknown_110[0x4];
    s32 field_114;
    s32 field_118;
};
static_assert(sizeof(XLiveVoice) == 0x11C);
struct Object_3 {
    u32 field_0;
    s32 field_4;
    s32 items_8[1];
    u8 unknown_C[0xC];
    s32 items_18[1];
    u8 unknown_1C[0xC];
    s32 items_28[1];
    u8 unknown_2C[0xC];
};
static_assert(sizeof(Object_3) == 0x38);
struct Object_2 {
    Object_3 items_0[1];
    u32 field_38;
};
static_assert(sizeof(Object_2) == 0x3C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Ref<Object_7> field_8;
    s32 field_C;
    Ref<s32> field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_8) == 0x28);
struct Object_9 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Platform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Platform) == 0x4);
#pragma pack(pop)
}
