// xmenu5bd0a0m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5bd0a0m {
#pragma pack(push, 1)
struct MissionRecord;
struct Object_3;
struct Object_4;
struct MultiGameLobby;
struct GuiListbox;
struct GuiWidget;

struct MissionRecord {
    s32 playTime;
    s32 completed;
    String ranking;
    String difficulty;
    String field_18;
    String scene;
    String field_28;
    String mission;
    String ship;
    String command;
    String total;
    String field_50;
    String actionPoints;
    s32 briefingWord0;
    s32 planePoints;
    s32 briefingWord2;
    float field_6C;
    float shipPoints;
    float field_74;
    u32 unlockRequirements;
    u8 unknown_7C[0xC];
    u32 actionMedals;
    u8 unknown_8C[0xC];
    String field_98;
    Ref<Object_3> field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    u32 sides;
    u8 unknown_BC[0x2A4];
    u8 field_360;
    u8 unknown_361[0x3];
    float field_364;
    float field_368;
    float field_36C;
    float field_370;
    float field_374;
    float field_378;
    float field_37C;
    float field_380;
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    float field_3AC;
    float field_3B0;
    float field_3B4;
    float field_3B8;
    float field_3BC;
    float field_3C0;
    float field_3C4;
    float field_3C8;
    float field_3CC;
    float field_3D0;
    float field_3D4;
    float field_3D8;
    float field_3DC;
    float field_3E0;
    float field_3E4;
    float field_3E8;
    float field_3EC;
    float field_3F0;
    float field_3F4;
    float field_3F8;
    float field_3FC;
    float field_400;
    float field_404;
    float field_408;
    float field_40C;
    float field_410;
    float field_414;
    float field_418;
    float field_41C;
    float field_420;
    u8 field_424;
    u8 unknown_425[0x3];
    u32 field_428;
};
static_assert(sizeof(MissionRecord) == 0x42C);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct MultiGameLobby {
    u8 unknown_0[0xA8];
    Ref<GuiListbox> guiListbox_A8;
    u8 unknown_AC[0x1A4];
    Ref<GuiWidget> guiWidget_250[1];
};
static_assert(sizeof(MultiGameLobby) == 0x254);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
