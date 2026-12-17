#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_torpedo_prepare_release_gated {
#pragma pack(push, 1)
struct BotStateTorpedoPrepare;
struct Object_2;
struct BotApproachTorpedo;
struct Unit;

struct BotStateTorpedoPrepare {
    u8 unknown_0[0x4];
    Ref<BotApproachTorpedo> botApproachTorpedo_4;
};
static_assert(sizeof(BotStateTorpedoPrepare) == 0x8);
struct Object_2 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct BotApproachTorpedo {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
    u8 unknown_8[0x24];
    s32 field_2C;
};
static_assert(sizeof(BotApproachTorpedo) == 0x30);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0xB60];
    float field_C68;
};
static_assert(sizeof(Unit) == 0xC6C);
#pragma pack(pop)
}
