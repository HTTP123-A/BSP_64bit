// xai996e10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai996e10e {
#pragma pack(push, 1)
struct BotConditionTurnTo;
struct Object_2;
struct BotCondition;
struct BotTargetCondition;
struct BotTaskGun;
struct PilotBot;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct BotConditionTurnTo {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x14];
    u32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
};
static_assert(sizeof(BotConditionTurnTo) == 0x2C);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotCondition {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x14];
    u32 field_1C;
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
};
static_assert(sizeof(BotCondition) == 0x2C);
struct BotTargetCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTargetCondition) == 0x4);
struct BotTaskGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskGun) == 0x4);
struct PilotBot {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x18];
    Ref<Object_13> field_50;
    u8 unknown_54[0x4];
    Ref<Object_9> field_58;
    s32 field_5C;
    u8 unknown_60[0x4];
    Ref<s32> field_64;
    u32 field_68;
    u32 field_6C;
    u8 unknown_70[0x2C];
    float field_9C;
    u8 unknown_A0[0x18];
    float field_B8;
    u8 unknown_BC[0x1B4];
    u8 field_270;
    u8 unknown_271[0x3];
    Ref<Object_7> field_274;
    u8 unknown_278[0x6C];
    s32 field_2E4;
    u8 unknown_2E8[0xC];
    Ref<Object_8> field_2F4;
    u8 unknown_2F8[0xC];
    float field_304;
    float field_308;
    u8 unknown_30C[0x8];
    BotTaskGun field_314;
};
static_assert(sizeof(PilotBot) == 0x318);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0xC24];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Object_8) == 0xC28);
struct Object_9 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
