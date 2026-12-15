// xai99a830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai99a830e {
#pragma pack(push, 1)
struct PilotBot;
struct BotTask;
struct PilotPlan;
struct Observer;
struct Object_5;
struct Object_7;
struct Unit;
struct PlaneSquadron;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct PlaneNeighbours;
struct PilotControl;

struct PilotBot {
    float field_0;
    float field_4;
    u8 field_8;
    u8 unknown_9[0x7];
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0xA];
    s32 field_1C;
    u8 unknown_20[0x30];
    Ref<Unit> unit_50;
    u8 unknown_54[0x4];
    Ref<Object_9> field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    float field_70;
    float field_74;
    float field_78;
    u8 field_7C;
    u8 unknown_7D[0x3];
    float field_80;
    u32 field_84;
    u8 unknown_88[0x1EC];
    Ref<Object_11> field_274;
    u8 unknown_278[0x7C];
    Ref<Object_12> field_2F4;
};
static_assert(sizeof(PilotBot) == 0x2F8);
struct BotTask {
    u8 unknown_0[0x25C];
    s32 field_25C;
    u8 unknown_260[0x94];
    Ref<Unit> unit_2F4;
    u8 unknown_2F8[0x4];
    Ref<PilotControl> pilotControl_2FC;
    u8 unknown_300[0xF4];
    Ref<PilotBot> pilotBot_3F4;
};
static_assert(sizeof(BotTask) == 0x3F8);
struct PilotPlan {
    u8 unknown_0[0x14];
    Ref<Observer> headingMode2cc;
    float pitchMode2d0;
};
static_assert(sizeof(PilotPlan) == 0x1C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_7 {
    u32 table;
};
static_assert(sizeof(Object_7) == 0x4);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 unknown_5E[0x2];
    u8 dying;
    u8 isInMovie;
    u8 unknown_62[0x122];
    u8 cannotLaunch;
    u8 unknown_185[0x5A7];
    Object_7 field_72C;
    u8 unknown_730[0x1D0];
    s32 field_900;
    u8 unknown_904[0xD0];
    Ref<PlaneSquadron> squadron;
    u8 unknown_9D8[0x280];
    s32 field_C58;
    u8 unknown_C5C[0x19C];
    s32 field_DF8;
};
static_assert(sizeof(Unit) == 0xDFC);
struct PlaneSquadron {
    u8 unknown_0[0x61];
    u8 isInMovie;
    u8 unknown_62[0x36E];
    Ref<Unit> carrier;
};
static_assert(sizeof(PlaneSquadron) == 0x3D4);
struct Object_9 {
    Ref<PilotBot> pilotBot_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    Ref<Unit> unit_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0xC50];
    Ref<PlaneNeighbours> planeNeighbours_C50;
};
static_assert(sizeof(Object_12) == 0xC54);
struct PlaneNeighbours {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneNeighbours) == 0x4);
struct PilotControl {
    u8 unknown_0[0x3D0];
    Ref<Unit> unit_3D0;
};
static_assert(sizeof(PilotControl) == 0x3D4);
#pragma pack(pop)
}
