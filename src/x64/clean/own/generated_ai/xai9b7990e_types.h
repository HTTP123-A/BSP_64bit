// xai9b7990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b7990e {
#pragma pack(push, 1)
struct BotApproachLevelBomb;
struct DebugDraw;
struct BotStateLevelBombPrepare;
struct BotTaskLevelBomb;
struct Object_6;
struct Unit;
struct BotStateLevelBombGoAway;
struct Object_8;
struct Object_9;
struct BotStateLevelBombAim;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct WeaponDirector;
struct CommandTarget;
struct PlaneClass;

struct BotApproachLevelBomb {
    Ref<s32> speedRatio24;
};
static_assert(sizeof(BotApproachLevelBomb) == 0x4);
struct DebugDraw {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DebugDraw) == 0x4);
struct BotStateLevelBombPrepare {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    u8 unknown_8[0x90];
    float field_98;
    float field_9C;
};
static_assert(sizeof(BotStateLevelBombPrepare) == 0xA0);
struct BotTaskLevelBomb {
    s32 field_0;
    u8 unknown_4[0x30C];
    Ref<BotStateLevelBombPrepare> botStateLevelBombPrepare_310;
    u8 unknown_314[0xE4];
    BotApproachLevelBomb field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_14> field_404;
    u8 unknown_408[0x1C];
    s32 field_424;
    u8 unknown_428[0x18];
    s32 field_440;
    u8 unknown_444[0x82];
    u8 field_4C6;
    u8 unknown_4C7[0x1];
    DebugDraw field_4C8;
    u8 unknown_4CC[0x8];
    s32 field_4D4;
    u8 unknown_4D8[0x10];
    BotStateLevelBombPrepare field_4E8;
    u8 unknown_588[0x44];
    BotStateLevelBombPrepare field_5CC;
    u8 unknown_66C[0x48];
    BotStateLevelBombPrepare field_6B4;
};
static_assert(sizeof(BotTaskLevelBomb) == 0x754);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Unit {
    u8 unknown_0[0x72C];
    Object_6 field_72C;
};
static_assert(sizeof(Unit) == 0x730);
struct BotStateLevelBombGoAway {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    u8 unknown_8[0x10];
    float field_18;
};
static_assert(sizeof(BotStateLevelBombGoAway) == 0x1C);
struct Object_8 {
    u8 unknown_0[0xC];
    Ref<Object_9> field_C;
    u8 unknown_10[0xAC];
    float field_BC;
    u8 unknown_C0[0xE];
    u8 field_CE;
    u8 unknown_CF[0x1];
};
static_assert(sizeof(Object_8) == 0xD0);
struct Object_9 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_9) == 0x36C);
struct BotStateLevelBombAim {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(BotStateLevelBombAim) == 0x1C);
struct Object_11 {
    u8 unknown_0[0xC];
    Ref<Object_12> field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x3AE];
    u8 field_3AE;
    u8 unknown_3AF[0x1];
};
static_assert(sizeof(Object_12) == 0x3B0);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
    Ref<PlaneClass> planeClass_8;
    u8 unknown_C[0x9C];
    float field_A8;
};
static_assert(sizeof(Object_13) == 0xAC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
#pragma pack(pop)
}
