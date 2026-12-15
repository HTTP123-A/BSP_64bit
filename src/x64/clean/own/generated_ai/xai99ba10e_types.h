// xai99ba10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai99ba10e {
#pragma pack(push, 1)
struct Math;
struct PilotAvoidBands;
struct PilotBot;
struct Object_4;
struct Object_6;
struct PilotPlan;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct BotTaskGun;
struct BotTask;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Vector3;
struct Object_18;
struct Object_19;
struct WeaponDirector;
struct TargetDescriptor;
struct Object_22;

struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct PilotAvoidBands {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotAvoidBands) == 0x4);
struct PilotBot {
    float field_0;
    float field_4;
    u8 unknown_8[0x54];
    float field_5C;
    float field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    Ref<Object_13> field_68;
    u8 unknown_6C[0x5C];
    PilotAvoidBands field_C8;
    u8 unknown_CC[0xC4];
    PilotAvoidBands field_190;
    u8 unknown_194[0xC4];
    float field_258;
    u8 unknown_25C[0x94];
    Ref<Object_8> field_2F0;
};
static_assert(sizeof(PilotBot) == 0x2F4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct PilotPlan {
    s32 owner25c;
    Object_6 pitchTarget2bc;
    u8 unknown_10[0xB4];
    s32 field_C4;
    u8 unknown_C8[0xF0];
    float field_1B8;
    u8 unknown_1BC[0x9C];
    float field_258;
    s32 field_25C;
    float field_260;
    float field_264;
    s32 field_268;
    u8 unknown_26C[0x4C];
    float field_2B8;
    u8 unknown_2BC[0x24];
    s32 field_2E0;
    u8 unknown_2E4[0x8];
    float field_2EC;
    Ref<Object_7> field_2F0;
    s32 field_2F4;
    Ref<Object_7> field_2F8;
};
static_assert(sizeof(PilotPlan) == 0x2FC);
struct Object_7 {
    u8 unknown_0[0x538];
    s32 field_538;
    u8 unknown_53C[0x498];
    Ref<Object_7> field_9D4;
};
static_assert(sizeof(Object_7) == 0x9D8);
struct Object_9 {
    u32 table;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 unknown_0[0x72C];
    Object_9 field_72C;
    u8 unknown_730[0x380];
    PilotPlan field_AB0;
};
static_assert(sizeof(Object_8) == 0xDAC);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct BotTaskGun {
    u8 unknown_0[0x2C];
    float f2c;
    float f30;
    float f34;
    float f38;
};
static_assert(sizeof(BotTaskGun) == 0x3C);
struct BotTask {
    u32 table;
    PilotPlan ownerBot;
    s32 field_300;
    float field_304;
    float field_308;
    s32 field_30C;
    Ref<Object_16> field_310;
    BotTaskGun field_314;
    u8 unknown_350[0x3C];
    PilotBot field_38C;
};
static_assert(sizeof(BotTask) == 0x680);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x2C];
    s32 field_34;
};
static_assert(sizeof(Object_13) == 0x38);
struct Object_14 {
    u8 unknown_0[0x8C];
    Ref<Object_15> field_8C;
};
static_assert(sizeof(Object_14) == 0x90);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x2F];
    Ref<Object_7> field_34;
};
static_assert(sizeof(Object_15) == 0x38);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct TargetDescriptor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetDescriptor) == 0x4);
struct Object_22 {
    u8 unknown_0[0x220];
    float field_220;
    s32 field_224;
    s32 field_228;
    s32 field_22C;
    float field_230;
};
static_assert(sizeof(Object_22) == 0x234);
#pragma pack(pop)
}
