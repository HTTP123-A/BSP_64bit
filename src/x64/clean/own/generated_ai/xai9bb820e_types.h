// xai9bb820e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bb820e {
#pragma pack(push, 1)
struct BotTaskBarrelRoll;
struct Object_2;
struct BotTaskFlikFlak;
struct BotTask;
struct Object_5;
struct BotTaskSplitS;
struct Object_7;
struct BotTaskRocket;
struct Object_9;
struct BotTaskPullUp;

struct BotTaskBarrelRoll {
    s32 field_0;
    u8 unknown_4[0x400];
    u32 field_404;
    u32 field_408;
};
static_assert(sizeof(BotTaskBarrelRoll) == 0x40C);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotTaskFlikFlak {
    s32 field_0;
    u8 unknown_4[0x3F4];
    s32 field_3F8;
    float field_3FC;
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(BotTaskFlikFlak) == 0x404);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct BotTaskSplitS {
    s32 field_0;
    u8 unknown_4[0x3F4];
    Ref<Object_7> field_3F8;
    u32 field_3FC;
    u32 field_400;
};
static_assert(sizeof(BotTaskSplitS) == 0x404);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct BotTaskRocket {
    u8 unknown_0[0x3F8];
    s32 field_3F8;
    s32 field_3FC;
    s32 field_400;
};
static_assert(sizeof(BotTaskRocket) == 0x404);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct BotTaskPullUp {
    s32 field_0;
    u8 unknown_4[0x400];
    u8 field_404;
    u8 unknown_405[0x3];
    u8 field_408;
    u8 unknown_409[0x3];
};
static_assert(sizeof(BotTaskPullUp) == 0x40C);
#pragma pack(pop)
}
