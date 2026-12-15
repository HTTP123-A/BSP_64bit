// xai9aec50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9aec50e {
#pragma pack(push, 1)
struct BotTaskDropKamikaze;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotApproachKamikaze;
struct Object_6;
struct BotTaskKamikaze;
struct Unit;
struct BotStateKamikazeGoTowards;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct WeaponDirector;
struct CommandTarget;
struct Object_17;

struct BotTaskDropKamikaze {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateFollow {
    u32 table;
    Ref<BotApproachKamikaze> botApproachKamikaze_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
    float field_20;
};
static_assert(sizeof(BotStateFollow) == 0x24);
struct BotApproachKamikaze {
    s32 speedRatio24;
    Ref<Unit> profile;
    u8 unknown_8[0x4];
    Ref<Object_13> precisionMul24;
    u8 unknown_10[0x1C];
    float planarDist54;
    u8 unknown_30[0x8];
    float eta60;
    u8 unknown_3C[0xC];
    s32 field_48;
    float field_4C;
    u8 unknown_50[0x8];
    s32 field_58;
    u8 field_5C;
    u8 field_5D;
    u8 unknown_5E[0x22];
    Ref<Object_12> field_80;
    u8 unknown_84[0x58];
    BotStateRegistry field_DC;
    u8 unknown_E0[0x10];
    BotStateMoveTo field_F0;
    u8 unknown_F4[0x38];
    BotStateFollow field_12C;
    u8 unknown_150[0x74];
    BotStateFollow field_1C4;
    u8 unknown_1E8[0x74];
    BotStateFollow field_25C;
    BotStateFollow field_280;
};
static_assert(sizeof(BotApproachKamikaze) == 0x2A4);
struct Object_6 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct BotTaskKamikaze {
    s32 field_0;
    u8 unknown_4[0x2E0];
    s32 field_2E4;
    u8 unknown_2E8[0x28];
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachKamikaze field_3F8;
};
static_assert(sizeof(BotTaskKamikaze) == 0x69C);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct BotStateKamikazeGoTowards {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    u8 unknown_8[0x10];
    float field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(BotStateKamikazeGoTowards) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u8 unknown_8[0x34];
    float field_3C;
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
};
static_assert(sizeof(Object_10) == 0x4C);
struct Object_11 {
    u8 unknown_0[0xC24];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Object_11) == 0xC28);
struct Object_12 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_12) == 0x60);
struct Object_14 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x6];
    float field_18;
    float field_1C;
    u8 unknown_20[0xD];
    u8 field_2D;
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_14) == 0x34);
struct Object_13 {
    u8 unknown_0[0x370];
    s32 field_370;
    u8 unknown_374[0x8];
    u8 items_37C[50];
    u8 unknown_3AE[0x2];
};
static_assert(sizeof(Object_13) == 0x3B0);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_17) == 0x1C);
#pragma pack(pop)
}
