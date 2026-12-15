#pragma once
#include "../auto/auto_support.h"

namespace game::h9a5f50 {
#pragma pack(push, 1)
struct Vec2;
struct Unit;
struct PilotControl;
struct WeaponSlot;
struct Weapons;
struct GameTuning;
struct BotApproachTargetRef;
struct BotApproachDepthCharge;
struct Vec2 {
    float x, z;
};
static_assert(sizeof(Vec2) == 0x8);
struct Unit {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
};
static_assert(sizeof(Unit) == 0x108);
struct PilotControl {
    u8 unknown_0[0x54];
    s32 weaponIndex;
    u8 unknown_58[0x33C];
    float maxSpread;
    u8 unknown_398[0x15];
    u8 field_3AD;
    u8 unknown_3AE[0x22];
    Ref<Unit> leader;
};
static_assert(sizeof(PilotControl) == 0x3D4);
struct WeaponSlot {
    u8 unknown_0[0x4];
    s32 rounds;
    s32 roundsOther;
    u8 unknown_C[0x4];
    u8 usesOther;
    u8 unknown_11[0x23];
};
static_assert(sizeof(WeaponSlot) == 0x34);
struct Weapons {
    u8 unknown_0[0x1E8];
    WeaponSlot slots[1];
};
static_assert(sizeof(Weapons) == 0x21C);
struct GameTuning {
    u8 unknown_0[0x49C];
    float field_49C;
    u8 unknown_4A0[0x1C];
    float field_4BC;
};
static_assert(sizeof(GameTuning) == 0x4C0);
struct BotApproachTargetRef {
    u32 field_0;
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachDepthCharge {
    u8 unknown_0[0x4];
    Ref<Unit> unit;
    u8 unknown_8[0x4];
    Ref<PilotControl> control;
    u8 unknown_10[0x24];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x4];
    float reach;
    float distance;
    float heading;
    float turn;
    float seconds;
    float field_58;
    float field_5C;
    float field_60;
    float fallSeconds;
    float turnSize;
    float field_6C;
    float lostSeconds;
    u8 hasDepthCharges;
    u8 inReach;
    u8 unknown_76[0x6];
    BotApproachTargetRef target;
    u8 unknown_80[0x14];
    Ref<Weapons> weapons;
    u8 unknown_98[0x58];
    Vec3 dropPlace;
};
static_assert(sizeof(BotApproachDepthCharge) == 0xFC);
#pragma pack(pop)
}
