// xnetwork75e7d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75e7d0 {
#pragma pack(push, 1)
struct Session;
struct BitCursor;
struct SessionMessage20;
struct SessionMessage07;
struct SessionMessage;
struct SessionMessage38;
struct SessionMessage39;
struct SessionMessage40;

struct Session {
    s32 mode;
    u8 unknown_4[0xC];
    u8 phase248;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Session) == 0x14);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage20 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage20) == 0x1C);
struct SessionMessage07 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SessionMessage07) == 0x14);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct SessionMessage38 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage38) == 0x4);
struct SessionMessage39 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(SessionMessage39) == 0x20);
struct SessionMessage40 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage40) == 0x4);
#pragma pack(pop)
}
