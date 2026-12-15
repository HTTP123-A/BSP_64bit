// xai7b6a40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai7b6a40e {
#pragma pack(push, 1)
struct Object_2;
struct BotApproachRocket;
struct BotStateRegistry;
struct Object_5;
struct BotTaskRocket;
struct Unit;
struct StateMachine;
struct Object_8;
struct Object_9;
struct WeaponDirector;
struct CommandTarget;
struct Object_12;
struct PilotBot;
struct Observer;
struct LegacySboString;
struct Object_16;

struct Object_2 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct BotApproachRocket {
    Ref<s32> field_0;
};
static_assert(sizeof(BotApproachRocket) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct BotTaskRocket {
    s32 point;
    u8 unknown_4[0x30C];
    Ref<Object_5> field_310;
    u8 unknown_314[0x90];
    float field_3A4;
    float field_3A8;
    float field_3AC;
    Object_2 field_3B0;
    u8 field_3C8;
    u8 unknown_3C9[0x2F];
    BotApproachRocket field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_9> field_404;
    u8 unknown_408[0x60];
    s32 field_468;
    u8 unknown_46C[0x64];
    BotStateRegistry field_4D0;
    u8 unknown_4D4[0x10];
    Object_5 field_4E4;
    u8 unknown_4E8[0x38];
    Object_5 field_520;
    u8 unknown_524[0x150];
    Object_5 field_674;
};
static_assert(sizeof(BotTaskRocket) == 0x678);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct StateMachine {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(StateMachine) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_12) == 0x10);
struct PilotBot {
    u8 unknown_0[0x18];
    float field_18;
    float field_1C;
    float field_20;
    Object_2 field_24;
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(PilotBot) == 0x40);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
#pragma pack(pop)
}
