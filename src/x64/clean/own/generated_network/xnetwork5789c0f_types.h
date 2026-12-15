// xnetwork5789c0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5789c0f {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct MultiSessionBrowserScreen;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct GuiText;
struct GuiWidget;
struct Object_13;
struct Object_14;
struct Object_15;
struct MultiLobbyOptionRegistry;
struct SizedStoragePool;
struct Object_18;
struct GuiListbox;
struct Object_20;
struct Object_21;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<char> sessionRecord_4;
    Ref<char> sessionRecord_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x20];
    Ref<Object_9> field_2C;
    Ref<GuiListbox> sessionTab;
    u8 unknown_34[0x58];
    float field_8C;
    u8 unknown_90[0x58];
    Ref<GuiWidget> guiWidget_E8;
    u8 unknown_EC[0xF8];
    GuiScroller field_1E4;
    u8 unknown_1E8[0x84];
    Ref<GuiWidget> guiWidget_26C;
    u8 unknown_270[0x20];
    Object_3 field_290;
    u8 unknown_29C[0x4];
    Object_3 field_2A0;
    u8 unknown_2AC[0x4];
    Ref<Object_4> field_2B0;
    Ref<Object_10> field_2B4;
    Ref<Object_10> field_2B8;
    Ref<Object_10> field_2BC;
    Ref<Object_10> field_2C0;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2C4);
struct Object_4 {
    u8 unknown_0[0xE1947C];
    u8 field_E1947C;
    u8 unknown_E1947D[0x3];
};
static_assert(sizeof(Object_4) == 0xE19480);
struct Object_6 {
    s32 field_0;
    Ref<GuiText> guiText_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<MultiLobbyOptionRegistry> multiLobbyOptionRegistry_0;
    Ref<Object_15> field_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    char field_30;
    u8 unknown_31[0xA3];
};
static_assert(sizeof(Object_8) == 0xD4);
struct Object_9 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_9) == 0x88);
struct Object_10 {
    u32 table;
};
static_assert(sizeof(Object_10) == 0x4);
struct GuiText {
    u32 table;
};
static_assert(sizeof(GuiText) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x30];
    float hitOffset;
    float field_34;
    u8 unknown_38[0x3F];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_14> field_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0xC];
    Object_14 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x8];
    s32 field_38;
    u8 unknown_3C[0x18];
    Ref<MultiLobbyOptionRegistry> multiLobbyOptionRegistry_54;
    u8 unknown_58[0x30];
    u32 field_88;
    u32 field_8C;
};
static_assert(sizeof(Object_15) == 0x90);
struct MultiLobbyOptionRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiLobbyOptionRegistry) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_18 {
    u8 unknown_0[0x728];
    u32 field_728;
    u32 field_72C;
};
static_assert(sizeof(Object_18) == 0x730);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x7E];
    s32 rowCount;
};
static_assert(sizeof(GuiListbox) == 0x108);
struct Object_20 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
