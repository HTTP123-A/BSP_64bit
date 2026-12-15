// xnetwork75a880e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75a880e {
#pragma pack(push, 1)
struct SessionMessage;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    float entries;
    float field_24;
    float field_28;
    float position;
    float field_30;
    float field_34;
    float field_38;
    s32 field_3C;
    s32 field_40;
    float field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x24];
    u8 field_74;
    u8 field_75;
    u8 field_76;
    u8 unknown_77[0x1];
    float field_78;
    float field_7C;
    u8 unknown_80[0x1D];
    u8 field_9D;
    u8 unknown_9E[0x2];
};
static_assert(sizeof(SessionMessage) == 0xA0);
#pragma pack(pop)
}
