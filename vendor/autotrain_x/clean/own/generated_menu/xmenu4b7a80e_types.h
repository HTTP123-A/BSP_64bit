// xmenu4b7a80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4b7a80e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Game;
struct OptionsMenu;
struct Object_6;
struct Object_7;
struct LuaMachine;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct CutscenePlayerPtr;
struct CutscenePlayer;
struct MultiMenu;
struct Object_20;
struct SingletonLifetime;
struct Object_22;
struct FrontEndFrame;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<Object_1> field_8;
    u8 unknown_C[0x131];
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_1) == 0x140);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x131];
    u8 field_13D;
    u8 unknown_13E[0x2];
};
static_assert(sizeof(Object_3) == 0x140);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x1430];
    Ref<Object_7> scriptHost;
    u8 unknown_1A0C[0x780];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct OptionsMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsMenu) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u8 unknown_0[0xB4];
    Object_10 field_B4;
};
static_assert(sizeof(Object_9) == 0xC0);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    Ref<Object_13> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct CutscenePlayerPtr {
    Ref<CutscenePlayer> cutscenePlayer_0;
};
static_assert(sizeof(CutscenePlayerPtr) == 0x4);
struct CutscenePlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CutscenePlayer) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    s32 board;
    u8 unknown_24[0x14];
    s32 field_38;
};
static_assert(sizeof(MultiMenu) == 0x3C);
struct Object_20 {
    u8 unknown_0[0x4C];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(Object_20) == 0x50);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_22> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_22 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct FrontEndFrame {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndFrame) == 0x4);
#pragma pack(pop)
}
