// xnetwork5736a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5736a0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct SessionRecord;
struct Object_5;
struct GuiScroller;
struct Object_7;
struct Object_8;
struct MultiSessionBrowserScreen;
struct Object_9;
struct GuiManager;
struct Object_11;
struct Object_12;
struct SessionFilter;
struct SizedStoragePool;
struct XenonSystemManager;

struct Object_1 {
    Ref<SessionRecord> sessionRecord_0;
    Ref<SessionRecord> sessionRecord_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionRecord {
    s32 kind04;
    s32 field_4;
    s32 field_8;
    Object_3 field_C;
    s32 xuid98;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u32 field_20;
    s32 field_24;
    u32 field_28;
    u32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
};
static_assert(sizeof(SessionRecord) == 0xA8);
struct Object_5 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<SessionRecord> sessionRecord_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct MultiSessionBrowserScreen {
    s32 base;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x18];
    s32 filterList;
    s32 field_2C;
    u8 unknown_30[0x24];
    Object_5 field_54;
    u8 unknown_5C[0xC4];
    GuiScroller firstScroller;
    u8 unknown_124[0x8];
    GuiScroller field_12C;
    u8 unknown_130[0x4C];
    GuiScroller secondScroller;
    u8 unknown_180[0x8];
    GuiScroller field_188;
    u8 unknown_18C[0x58];
    GuiScroller field_1E4;
    u8 unknown_1E8[0x88];
    float field_270;
    s32 field_274;
    Object_7 field_278;
    float field_284;
    u8 field_288;
    u8 unknown_289[0x3];
    s32 field_28C;
    Object_8 field_290;
    Object_8 field_2A0;
    s32 field_2B0;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2B4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct SessionFilter {
    u8 unknown_0[0xA0];
    u32 field_A0;
};
static_assert(sizeof(SessionFilter) == 0xA4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
