// xmenu98c890e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu98c890e {
#pragma pack(push, 1)
struct Object_2;
struct HardwareInfo;
struct Object_3;
struct Localization;
struct HardwareRegistry;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_12;
struct StdBasicStreambuf;
struct Object_15;

struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct HardwareInfo {
    u8 unknown_0[0x14];
    Ref<s32> field_14;
    s32 field_18;
    u8 unknown_1C[0x8];
    s32 field_24;
    u8 unknown_28[0xC10];
    s32 field_C38;
    Object_2 field_C3C;
    u8 unknown_C40[0x10];
};
static_assert(sizeof(HardwareInfo) == 0xC50);
struct Object_3 {
    u8 unknown_0[0xE0CFF4];
    Ref<HardwareInfo> hardwareInfo_E0CFF4;
    s32 field_E0CFF8;
};
static_assert(sizeof(Object_3) == 0xE0CFFC);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct HardwareRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareRegistry) == 0x4);
struct Object_6 {
    s32 field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct Object_7 {
    u8 unknown_0[0x4];
    Object_8 field_4;
    u8 unknown_5[0x13];
    u32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_9 {
    u32 items_0[1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u32 items_0[6];
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u32 items_0[1];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_13 {
    Ref<Object_13> field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Object_13 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct StdBasicStreambuf {
    u8 unknown_0[0x10];
    Ref<u32> field_10;
    u8 unknown_14[0xC];
    Ref<Ref<Object_15>> field_20;
    u8 unknown_24[0xC];
    Ref<s32> field_30;
    u8 unknown_34[0x8];
    s32 field_3C;
    u8 unknown_40[0xC];
    s32 field_4C;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
