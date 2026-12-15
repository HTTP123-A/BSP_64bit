// xsharedbd1780e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbd1780e {
#pragma pack(push, 1)
struct GameAllocator;
struct Event;
struct RandomState;
struct Object_4;
struct RandomThreads;
struct Object_6;

struct GameAllocator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameAllocator) == 0x4);
struct Event {
    s32 actualBindings;
    s32 actualCache;
};
static_assert(sizeof(Event) == 0x8);
struct RandomState {
    s32 index;
    u8 unknown_4[0x9C0];
    u8 guardAllowed;
    u8 guardEnabled;
    u8 unknown_9C6[0x2];
};
static_assert(sizeof(RandomState) == 0x9C8);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct RandomThreads {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomThreads) == 0x4);
struct Object_6 {
    s32 field_0;
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
