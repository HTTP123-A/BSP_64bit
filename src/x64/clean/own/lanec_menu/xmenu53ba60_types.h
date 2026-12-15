// xmenu53ba60_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu53ba60 {
#pragma pack(push, 1)
struct FrameStatsScreen;
struct HudFreeCameraScreen;
struct DebugTextList;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct LegacySboString;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Bad_alloc_std;
struct HudWeaponGroupArray;
struct Object_16;
struct Observer;
struct HudScreen2E;
struct Object_19;
struct Object_20;

struct FrameStatsScreen {
    u8 unknown_0[0xC];
    u32 minFps18;
};
static_assert(sizeof(FrameStatsScreen) == 0x10);
struct HudFreeCameraScreen {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x20);
struct DebugTextList {
    u8 unknown_0[0x8];
    Ref<Object_20> field_8;
    u8 unknown_C[0x8];
    Ref<Object_4> field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<void> selected;
    u8 firstShown;
    u8 unknown_25[0x3];
    u32 field_28;
    u8 unknown_2C[0xC];
    u32 field_38;
    u8 unknown_3C[0xC];
    u32 field_48;
};
static_assert(sizeof(DebugTextList) == 0x4C);
struct Object_4 {
    u8 items_0[1];
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_6 {
    Ref<Object_6> field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Object_6 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct LegacySboString {
    Ref<Object_10> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_8 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    s32 field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct Object_10 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_11 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    Ref<Object_12> field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    Ref<Object_10> field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 field_0;
    u8 unknown_1[0x3];
    LegacySboString field_4;
    s32 field_20;
};
static_assert(sizeof(Object_13) == 0x24);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct HudWeaponGroupArray {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(HudWeaponGroupArray) == 0x18);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct HudScreen2E {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(HudScreen2E) == 0x18);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
