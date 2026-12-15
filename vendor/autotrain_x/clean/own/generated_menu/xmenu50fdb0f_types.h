// xmenu50fdb0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu50fdb0f {
#pragma pack(push, 1)
struct Object_2;
struct TacticalLibraryScreen;
struct GuiManager;
struct Object_5;
struct Object_6;
struct AwardTable;
struct Object_7;
struct Object_9;
struct Object_11;
struct Object_10;
struct SizedStoragePool;
struct Object_13;
struct Object_14;

struct Object_2 {
    u8 unknown_0[0x8];
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct TacticalLibraryScreen {
    u8 unknown_0[0x6C];
    s32 models;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    u8 unknown_7C[0x18];
    s32 view;
    u8 unknown_98[0x4];
    s32 field_9C;
    s32 field_A0;
    u8 unknown_A4[0x330];
    Object_2 field_3D4;
    u8 unknown_3E0[0x74];
    s32 unlockClass;
    s32 unlockIndex;
    u8 unknown_45C[0x6C];
    s32 field_4C8;
    u8 unknown_4CC[0x10];
    s32 pages;
    s32 field_4E0;
    s32 field_4E4;
    u8 unknown_4E8[0x58];
    s32 field_540;
    s32 field_544;
    s32 field_548;
    s32 field_54C;
    s32 field_550;
    s32 field_554;
    u8 unknown_558[0x58];
    Ref<Object_5> entry;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5B4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_5 {
    Ref<Object_6> field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    String field_28;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 field_44;
    u8 unknown_45[0x1];
    u8 field_46;
    u8 unknown_47[0x1];
    s32 field_48;
    String field_4C;
    String field_54;
    String field_5C;
    String field_64;
};
static_assert(sizeof(Object_5) == 0x6C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct AwardTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTable) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    AwardTable field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    Ref<Object_6> field_0;
    float field_4;
    u8 unknown_8[0xC];
    Ref<Object_6> field_14;
    u8 unknown_18[0x10];
    String field_28;
    u8 unknown_30[0x10];
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_9) == 0x48);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    u8 unknown_0[0x14];
    Object_11 field_14;
};
static_assert(sizeof(Object_10) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
