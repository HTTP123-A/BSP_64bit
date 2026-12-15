// xplanes99a980e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes99a980e {
#pragma pack(push, 1)
struct PilotBot;
struct Object_2;
struct Plane;
struct PilotCommand;
struct Object_5;
struct BotApproachLand;
struct Object_8;
struct BotTaskLand;
struct PlaneSquadron;
struct PlaneFlightController;
struct PlaneUnit;
struct Vt00D21148;
struct BotStateRegistry;
struct Object_15;
struct Object_16;
struct TakeoffTask;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Bad_alloc_std;

struct PilotBot {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PilotBot) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Plane {
    u8 unknown_0[0xBC4];
    float field_BC4;
};
static_assert(sizeof(Plane) == 0xBC8);
struct PilotCommand {
    u8 unknown_0[0x2F0];
    Ref<Object_5> field_2F0;
};
static_assert(sizeof(PilotCommand) == 0x2F4);
struct Object_5 {
    u8 unknown_0[0xC68];
    s32 field_C68;
};
static_assert(sizeof(Object_5) == 0xC6C);
struct BotApproachLand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachLand) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct BotTaskLand {
    u8 unknown_0[0x2E4];
    s32 field_2E4;
    u8 unknown_2E8[0x28];
    Ref<Object_8> field_310;
    u8 unknown_314[0xE4];
    BotApproachLand field_3F8;
    u8 unknown_3FC[0x8];
    Ref<PlaneSquadron> planeSquadron_404;
    u8 unknown_408[0x1C];
    s32 field_424;
    u8 unknown_428[0x84];
    s32 field_4AC;
    u8 unknown_4B0[0x128];
    Object_8 field_5D8;
    u8 unknown_5DC[0x1C];
    Object_8 field_5F8;
    u8 unknown_5FC[0x24];
    Object_8 field_620;
    u8 unknown_624[0x28];
    Object_8 field_64C;
};
static_assert(sizeof(BotTaskLand) == 0x650);
struct PlaneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadron) == 0x4);
struct PlaneFlightController {
    u8 unknown_0[0x18];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(PlaneFlightController) == 0x30);
struct PlaneUnit {
    u8 unknown_0[0xAB0];
    PlaneFlightController field_AB0;
};
static_assert(sizeof(PlaneUnit) == 0xAE0);
struct Vt00D21148 {
    s32 field_0;
};
static_assert(sizeof(Vt00D21148) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_15 {
    s32 field_0;
    Ref<TakeoffTask> takeoffTask_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_15) == 0x28);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct TakeoffTask {
    s32 field_0;
    u8 unknown_4[0x38];
    BotStateRegistry field_3C;
    u8 unknown_40[0x10];
    Object_15 field_50;
    Object_15 field_78;
    u8 unknown_A0[0x20];
    Object_15 field_C0;
    u8 unknown_E8[0x228];
    Ref<Object_16> field_310;
    u8 unknown_314[0xE8];
    Ref<Object_18> field_3FC;
    u8 unknown_400[0x34];
    s32 field_434;
    u8 unknown_438[0x10];
    Object_16 field_448;
    u8 unknown_44C[0x24];
    Object_16 field_470;
    u8 unknown_474[0x1C];
    Object_16 field_490;
    u8 unknown_494[0x24];
    Object_16 field_4B8;
};
static_assert(sizeof(TakeoffTask) == 0x4BC);
struct Object_17 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_17) == 0x54);
struct Object_18 {
    u8 unknown_0[0x900];
    s32 field_900;
    u8 field_904;
    u8 unknown_905[0x19B];
    float field_AA0;
};
static_assert(sizeof(Object_18) == 0xAA4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    Ref<Object_20> field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    Ref<Object_20> field_0;
};
static_assert(sizeof(Object_21) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
