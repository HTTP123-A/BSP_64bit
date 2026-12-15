// xnetwork75d3a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75d3a0 {
#pragma pack(push, 1)
struct Object_2;
struct Session;
struct BitCursor;
struct SessionMessage17;
struct SessionMessage04;
struct SessionMessage06;
struct SessionMessage26;
struct SessionMessage27;
struct SessionMessage28;
struct SessionMessage37;
struct SessionMessage23;
struct SessionMessage31;
struct SessionMessage10;
struct SessionMessage11;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct Session {
    s32 mode;
    u8 unknown_4[0xC];
    u8 phase248;
    u8 unknown_11[0x7];
    Object_2 nonce268;
    u8 unknown_19[0x3];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Session) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage17 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage17) == 0x4);
struct SessionMessage04 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage04) == 0x4);
struct SessionMessage06 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage06) == 0x4);
struct SessionMessage26 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage26) == 0x4);
struct SessionMessage27 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage27) == 0x4);
struct SessionMessage28 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage28) == 0x4);
struct SessionMessage37 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage37) == 0x4);
struct SessionMessage23 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage23) == 0x4);
struct SessionMessage31 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage31) == 0x4);
struct SessionMessage10 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SessionMessage10) == 0x14);
struct SessionMessage11 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage11) == 0x4);
#pragma pack(pop)
}
