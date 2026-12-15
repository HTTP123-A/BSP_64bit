// xmenu98f760e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu98f760e {
#pragma pack(push, 1)
struct StdBasicStreambuf;
struct Vtable_D1D46C;
struct LegacySboString;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct HardwareInfo;
struct Localization;
struct OnlineSignin;
struct MediaList;
struct CG;

struct StdBasicStreambuf {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x8];
    Ref<Ref<u8>> field_20;
    Ref<Ref<u8>> field_24;
    u8 unknown_28[0x8];
    Ref<s32> field_30;
    Ref<s32> field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    u8 unknown_40[0x1];
    u8 field_41;
    u8 unknown_42[0x2];
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    Ref<Ref<u8>> field_4C;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct Vtable_D1D46C {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Vtable_D1D46C) == 0x28);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_7> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_8> field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct HardwareInfo {
    u8 unknown_0[0x4];
    s32 memoryMb2c;
    s32 cpuMhz30;
    s32 cpuName34;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0xC18];
    s32 field_C38;
};
static_assert(sizeof(HardwareInfo) == 0xC3C);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct OnlineSignin {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(OnlineSignin) == 0x2C);
struct MediaList {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MediaList) == 0xC);
struct CG {
    s32 vtable;
    MediaList field_4;
    float which;
};
static_assert(sizeof(CG) == 0x14);
#pragma pack(pop)
}
