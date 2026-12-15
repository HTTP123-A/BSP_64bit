// xnetwork75c520e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75c520e {
#pragma pack(push, 1)
struct SessionMessage101;
struct BitCursor;
struct SessionMessage102;
struct Object_4;
struct Object_6;
struct SessionMessage103;
struct Object_8;
struct SessionMessage;
struct SessionMessage97;
struct SessionMessage82;

struct SessionMessage101 {
    u8 unknown_0[0x24];
    s32 field_24;
};
static_assert(sizeof(SessionMessage101) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage102 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionMessage102) == 0x24);
struct Object_4 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct Object_6 {
    u8 field_0;
};
static_assert(sizeof(Object_6) == 0x1);
struct SessionMessage103 {
    u8 unknown_0[0x24];
    Object_6 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessage103) == 0x28);
struct Object_8 {
    u16 field_0;
};
static_assert(sizeof(Object_8) == 0x2);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    Object_8 name;
    u8 unknown_1A[0x2];
    Object_6 direction;
    u8 unknown_1D[0x3];
    Object_8 entries;
    u8 unknown_22[0x2];
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct SessionMessage97 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_8 field_18;
    u8 unknown_1A[0x2];
    Object_6 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(SessionMessage97) == 0x28);
struct SessionMessage82 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage82) == 0x24);
#pragma pack(pop)
}
