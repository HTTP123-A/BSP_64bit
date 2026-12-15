// xships74a160e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships74a160e {
#pragma pack(push, 1)
struct Object_1;
struct LandingShip;
struct SessionMessage;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct FrontEndManager;
struct InGameHudRootScreen;
struct LimboScreen;

struct Object_1 {
    u8 unknown_0[0x4C];
    u32 field_4C;
};
static_assert(sizeof(Object_1) == 0x50);
struct LandingShip {
    u8 unknown_0[0x1200];
    s32 field_1200;
    s32 field_1204;
    s32 field_1208;
};
static_assert(sizeof(LandingShip) == 0x120C);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_4 {
    u8 items_0[76];
    u32 field_4C;
};
static_assert(sizeof(Object_4) == 0x50);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xB];
    u16 field_1C;
    u16 field_1E;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0x4];
    Ref<InGameHudRootScreen> screens;
    u8 unknown_44[0xA4];
    Ref<LimboScreen> limboScreen_E8;
};
static_assert(sizeof(FrontEndManager) == 0xEC);
struct InGameHudRootScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRootScreen) == 0x4);
struct LimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LimboScreen) == 0x4);
#pragma pack(pop)
}
