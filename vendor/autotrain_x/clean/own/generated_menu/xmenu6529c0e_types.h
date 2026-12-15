// xmenu6529c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu6529c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Hud;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct LockedRecord;
struct Object_14;
struct Object_15;
struct HudSupportManagerScreen;
struct Object_17;
struct Object_18;
struct GuiWidget;
struct Object_20;
struct Object_21;
struct Object_22;
struct Game;

struct Object_1 {
    u8 unknown_0[0x66];
    u8 field_66;
    u8 unknown_67[0x1];
};
static_assert(sizeof(Object_1) == 0x68);
struct Object_2 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_4) == 0xC);
struct Hud {
    u8 unknown_0[0x68];
    s32 field_68;
    u8 items_6C[1];
    u8 unknown_6D[0x16F];
    u8 field_1DC;
    u8 unknown_1DD[0x3];
};
static_assert(sizeof(Hud) == 0x1E0);
struct Object_6 {
    u8 unknown_0[0x808];
    u8 field_808;
    u8 unknown_809[0x11];
    u8 field_81A;
    u8 unknown_81B[0x11];
    u8 field_82C;
    u8 unknown_82D[0x3];
};
static_assert(sizeof(Object_6) == 0x830);
struct Object_7 {
    u8 unknown_0[0x35C];
    Ref<Object_8> field_35C;
    u8 unknown_360[0x1D8];
    Ref<Object_9> field_538;
};
static_assert(sizeof(Object_7) == 0x53C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x808];
    u8 field_808;
    u8 unknown_809[0x11];
    u8 field_81A;
    u8 unknown_81B[0x11];
    u8 field_82C;
    u8 unknown_82D[0x3];
};
static_assert(sizeof(Object_9) == 0x830);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct LockedRecord {
    u8 unknown_0[0xC];
    Ref<Object_14> field_C;
    u8 unknown_10[0x40];
    s32 field_50;
};
static_assert(sizeof(LockedRecord) == 0x54);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    u8 unknown_0[0x794];
    s32 field_794;
    s32 field_798;
};
static_assert(sizeof(Object_15) == 0x79C);
struct HudSupportManagerScreen {
    u8 unknown_0[0x1B0];
    Ref<GuiWidget> guiWidget_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    Ref<GuiWidget> guiWidget_1C0;
    u8 unknown_1C4[0x4];
    Ref<GuiWidget> guiWidget_1C8;
    u8 unknown_1CC[0x10];
    u8 field_1DC;
    u8 unknown_1DD[0xBB];
    s32 field_298;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x29C);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_17) == 0x20);
struct Object_18 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    u8 unknown_20[0xEC];
    float field_10C;
    float field_110;
    float field_114;
    float field_118;
};
static_assert(sizeof(GuiWidget) == 0x11C);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    u8 unknown_8[0x20];
    Ref<Object_21> field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_20) == 0x30);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
