// xsharedbedb60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbedb60e {
#pragma pack(push, 1)
struct FrameClock;
struct FrameClockBase;
struct Object_3;
struct Object_4;

struct FrameClock {
    s32 accumulated;
    u8 unknown_4[0x2C];
    u32 previous;
    u8 unknown_34[0x35];
    u8 fixedCounter;
    u8 unknown_6A[0x2];
};
static_assert(sizeof(FrameClock) == 0x6C);
struct FrameClockBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameClockBase) == 0x4);
struct Object_3 {
    Ref<s32> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
