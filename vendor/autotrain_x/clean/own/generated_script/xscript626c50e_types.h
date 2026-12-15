// xscript626c50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript626c50e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct CharacterString;
struct Logic_error_std;
struct HudShipScreen45;
struct Object_13;
struct GuiWidget;
struct Object_15;
struct Object_16;
struct AwardTracker;
struct LuaObject;
struct LuaStateOwner;
struct MissionScoring;
struct Object_21;

struct Object_1 {
    s32 field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x1E4];
    s32 field_1E4;
    u8 unknown_1E8[0x1C];
    u32 field_204;
    u8 unknown_208[0x8];
    u32 field_210;
    u8 unknown_214[0x8];
    u32 field_21C;
    u8 unknown_220[0x8];
    u32 field_228;
    u8 unknown_22C[0x8];
    u32 field_234;
    u8 unknown_238[0x8];
    u32 field_240;
    u8 unknown_244[0xC];
    s32 field_250;
};
static_assert(sizeof(Object_2) == 0x254);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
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
struct HudShipScreen45 {
    u8 unknown_0[0x30];
    float field_30;
    u8 unknown_34[0xC4];
    Ref<GuiWidget> guiWidget_F8;
    u16 field_FC;
    u8 unknown_FE[0x1B];
    u8 field_119;
    u8 unknown_11A[0x6A];
    Ref<Object_15> field_184;
};
static_assert(sizeof(HudShipScreen45) == 0x188);
struct Object_13 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_15 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_15) == 0x178);
struct Object_16 {
    u8 unknown_0[0x2B4];
    s32 field_2B4;
};
static_assert(sizeof(Object_16) == 0x2B8);
struct AwardTracker {
    u8 unknown_0[0x4];
    u8 blocks;
    u8 unknown_5[0x3];
};
static_assert(sizeof(AwardTracker) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct MissionScoring {
    u8 unknown_0[0x1A0C];
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(MissionScoring) == 0x1A10);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
#pragma pack(pop)
}
