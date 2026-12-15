// xai9b8420e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b8420e {
#pragma pack(push, 1)
struct BotApproach;
struct BotApproachLevelBomb;
struct BotStateFollow;
struct BotTaskLevelBomb;
struct ArchiveWriterRef;
struct Object_6;
struct Unit;
struct GameTuning;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;
struct Math;
struct Vector3;
struct BotStateRegistry;
struct BotTask;

struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachLevelBomb {
    Ref<s32> speedRatio24;
    Ref<Unit> rounds2c;
    u8 unknown_8[0x4];
    Ref<Object_8> fallTimeA4;
    u8 unknown_10[0x14];
    float planarBc;
    u8 unknown_28[0x4];
    s32 timeErrorC4;
    u8 unknown_30[0x18];
    Ref<Object_10> field_48;
    u8 unknown_4C[0x64];
    float field_B0;
    s32 field_B4;
    float field_B8;
    u8 unknown_BC[0xC];
    Ref<Unit> unit_C8;
    u8 field_CC;
    u8 field_CD;
    u8 field_CE;
    u8 unknown_CF[0x21];
    BotApproach field_F0;
};
static_assert(sizeof(BotApproachLevelBomb) == 0xF4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskLevelBomb {
    u32 table;
    u8 unknown_4[0x2E0];
    Ref<Unit> unit_2E4;
    u8 unknown_2E8[0x24];
    u32 field_30C;
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachLevelBomb field_3F8;
    u8 unknown_4EC[0x48];
    BotStateFollow field_534;
    u8 unknown_538[0x94];
    BotStateFollow field_5CC;
    u8 unknown_5D0[0x24];
    BotStateFollow field_5F4;
    u8 unknown_5F8[0x18];
    BotStateFollow field_610;
    u8 unknown_614[0x9C];
    u8 field_6B0;
    u8 unknown_6B1[0x3];
    BotStateFollow field_6B4;
    u8 unknown_6B8[0x18];
    float field_6D0;
    u8 unknown_6D4[0x4];
    BotStateFollow field_6D8;
};
static_assert(sizeof(BotTaskLevelBomb) == 0x6DC);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Unit {
    float vtable;
    u8 unknown_4[0xC];
    u8 icon;
    u8 unknown_11[0xB];
    float paletteModelsRemaining;
    u8 unknown_20[0xE];
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x6FA];
    Ref<Object_11> field_72C;
    u8 unknown_730[0x4F5];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(Unit) == 0xC28);
struct GameTuning {
    u8 unknown_0[0x4];
    float closeToCameraDist;
    u8 unknown_8[0x9];
    u8 field_11;
    u8 unknown_12[0x6];
    float deathModeChancesSpinning;
    u8 unknown_1C[0x11];
    u8 field_2D;
    u8 unknown_2E[0x3];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(GameTuning) == 0x34);
struct Object_8 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x6];
    s32 field_370;
    u8 unknown_374[0x8];
    u8 items_37C[50];
    u8 unknown_3AE[0x2];
};
static_assert(sizeof(Object_8) == 0x3B0);
struct Object_10 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_10) == 0x60);
struct Object_11 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_11) == 0x3C);
struct Object_12 {
    u8 unknown_0[0x444];
    float field_444;
    float field_448;
    float field_44C;
    u32 field_450;
};
static_assert(sizeof(Object_12) == 0x454);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Vector3 {
    double field_0;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
#pragma pack(pop)
}
