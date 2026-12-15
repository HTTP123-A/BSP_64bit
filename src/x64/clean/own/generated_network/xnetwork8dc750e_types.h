// xnetwork8dc750e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8dc750e {
#pragma pack(push, 1)
struct SessionMessage56;
struct BitCursor;
struct SessionMessage57;
struct Object_5;
struct Object_6;
struct Object_7;
struct SessionMessage58;
struct SessionMessage59;

struct SessionMessage56 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
    String field_20;
    u32 field_28;
    u32 field_2C;
};
static_assert(sizeof(SessionMessage56) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage57 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage57) == 0x24);
struct Object_5 {
    u8 unknown_0[0x21A4];
    s32 field_21A4;
};
static_assert(sizeof(Object_5) == 0x21A8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct SessionMessage58 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
};
static_assert(sizeof(SessionMessage58) == 0x20);
struct SessionMessage59 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(SessionMessage59) == 0x20);
#pragma pack(pop)
}
