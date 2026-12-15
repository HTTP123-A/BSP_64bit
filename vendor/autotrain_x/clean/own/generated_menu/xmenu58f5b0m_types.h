// xmenu58f5b0m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu58f5b0m {
#pragma pack(push, 1)
struct Object_2;
struct MainMenu;
struct Object_4;
struct Object_6;
struct MissionRecord;
struct GuiWidget;
struct Object_8;
struct SizedStoragePool;
struct HudMapScreen;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_15;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_4> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct MainMenu {
    u8 unknown_0[0x64];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    u8 unknown_70[0x258];
    Ref<GuiWidget> guiWidget_2C8;
    Object_2 field_2CC;
    Object_2 field_2DC;
    Ref<char> field_2EC;
};
static_assert(sizeof(MainMenu) == 0x2F0);
struct Object_4 {
    Ref<char> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    u8 unknown_0[0x38];
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x114];
};
static_assert(sizeof(Object_6) == 0x154);
struct MissionRecord {
    u8 unknown_0[0xB8];
    Object_6 sides[1];
};
static_assert(sizeof(MissionRecord) == 0x20C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    u8 unknown_0[0x64];
    s32 field_64;
};
static_assert(sizeof(Object_8) == 0x68);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct HudMapScreen {
    u8 unknown_0[0x544];
    Ref<Object_11> iconArray;
    s32 field_548;
};
static_assert(sizeof(HudMapScreen) == 0x54C);
struct Object_11 {
    Ref<Ref<Object_12>> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    Ref<Object_14> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    Object_13 field_8;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
