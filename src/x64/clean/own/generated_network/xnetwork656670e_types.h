// xnetwork656670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork656670e {
#pragma pack(push, 1)
struct SessionMessageA9;
struct WideString;
struct Object_4;
struct MultiMenu;
struct InterfaceManager;
struct SingletonLifetime;
struct Object_7;
struct Object_8;
struct GuiManager;
struct CharacterString;
struct Logic_error_std;
struct OnlinePlayerInfo;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;

struct SessionMessageA9 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessageA9) == 0x28);
struct WideString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WideString) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct MultiMenu {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x18];
    s32 board;
    u8 unknown_24[0x34];
    Object_4 field_58;
    s32 field_64;
};
static_assert(sizeof(MultiMenu) == 0x68);
struct InterfaceManager {
    u8 unknown_0[0x5C];
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(InterfaceManager) == 0x64);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_7> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct OnlinePlayerInfo {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 field_2B;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(OnlinePlayerInfo) == 0x3C);
struct Object_13 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 field_2B;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(Object_13) == 0x3C);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
