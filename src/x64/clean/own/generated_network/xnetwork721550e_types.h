// xnetwork721550e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork721550e {
#pragma pack(push, 1)
struct ControllerSnapshot;
struct BitCursor;
struct SessionMessage;
struct Gun;
struct SessionMessage104;
struct SessionMessage105;

struct ControllerSnapshot {
    u8 unknown_0[0x40];
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 field_47;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(ControllerSnapshot) == 0x50);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x10C];
    u8 field_110;
    u8 field_111;
    u32 field_112;
    u8 field_116;
    u8 unknown_117[0x1];
    s32 field_118;
    s32 field_11C;
    u8 field_120;
    u8 unknown_121[0x3];
};
static_assert(sizeof(SessionMessage) == 0x124);
struct Gun {
    u8 unknown_0[0x1C];
    u8 paletteModelsRemaining;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(Gun) == 0x24);
struct SessionMessage104 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionMessage104) == 0x24);
struct SessionMessage105 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionMessage105) == 0x24);
#pragma pack(pop)
}
