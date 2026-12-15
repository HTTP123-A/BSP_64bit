// xai9bafc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bafc0e {
#pragma pack(push, 1)
struct BotTaskPullUp;
struct EntityPose;
struct Object_3;
struct BotTaskConditioned;
struct Object_5;
struct BotTaskTightTurn;
struct BotTaskLeaveAlone;

struct BotTaskPullUp {
    s32 field_0;
    u8 unknown_4[0x2F0];
    Ref<EntityPose> entityPose_2F4;
    Ref<Object_3> field_2F8;
    u8 unknown_2FC[0xFC];
    s32 field_3F8;
    float field_3FC;
    float field_400;
    u8 field_404;
    u8 unknown_405[0x3];
};
static_assert(sizeof(BotTaskPullUp) == 0x408);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0xB60];
    float field_C64;
};
static_assert(sizeof(EntityPose) == 0xC68);
struct Object_3 {
    u8 unknown_0[0x1EC];
    float field_1EC;
};
static_assert(sizeof(Object_3) == 0x1F0);
struct BotTaskConditioned {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskConditioned) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct BotTaskTightTurn {
    s32 field_0;
    u8 unknown_4[0x404];
    u32 field_408;
};
static_assert(sizeof(BotTaskTightTurn) == 0x40C);
struct BotTaskLeaveAlone {
    s32 field_0;
    u8 unknown_4[0x3F4];
    s32 field_3F8;
    s32 field_3FC;
    s32 field_400;
    s32 field_404;
    float field_408;
    s32 field_40C;
    s32 field_410;
    u16 field_414;
    u8 unknown_416[0x2];
};
static_assert(sizeof(BotTaskLeaveAlone) == 0x418);
#pragma pack(pop)
}
