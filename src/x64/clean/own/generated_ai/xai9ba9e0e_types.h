// xai9ba9e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ba9e0e {
#pragma pack(push, 1)
struct BotTaskImmelmann;
struct Object_2;
struct BotTaskGainAltitude;
struct Object_4;
struct BotTaskRocket;
struct BotTask;
struct BotTaskConditioned;
struct Object_8;

struct BotTaskImmelmann {
    u8 unknown_0[0x3F8];
    s32 field_3F8;
};
static_assert(sizeof(BotTaskImmelmann) == 0x3FC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotTaskGainAltitude {
    s32 field_0;
    u8 unknown_4[0x3F4];
    Ref<Object_4> field_3F8;
    s32 field_3FC;
};
static_assert(sizeof(BotTaskGainAltitude) == 0x400);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct BotTaskRocket {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskRocket) == 0x4);
struct BotTask {
    s32 kind;
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskConditioned {
    s32 field_0;
    u8 unknown_4[0x3F4];
    Ref<Object_8> field_3F8;
};
static_assert(sizeof(BotTaskConditioned) == 0x3FC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
