// xnetwork4b5ca0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork4b5ca0e {
#pragma pack(push, 1)
struct SessionMessage83;
struct BitCursor;
struct SessionMessage12;
struct SessionMessage19;
struct Session;
struct Object_6;
struct NetworkSession;
struct Bad_alloc_std;
struct Exception_std;
struct Object_11;
struct Game;

struct SessionMessage83 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u32 field_20;
};
static_assert(sizeof(SessionMessage83) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(SessionMessage12) == 0x8);
struct SessionMessage19 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage19) == 0x1C);
struct Session {
    u8 unknown_0[0x18C];
    Ref<Object_6> fallbackTransport;
    u8 unknown_190[0xED];
    u8 field_27D;
    u8 unknown_27E[0x2];
};
static_assert(sizeof(Session) == 0x280);
struct Object_6 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_6) == 0xA0);
struct NetworkSession {
    u8 unknown_0[0xF4];
    s32 field_F4;
    u8 unknown_F8[0x1A4];
    u8 field_29C;
    u8 unknown_29D[0x3];
};
static_assert(sizeof(NetworkSession) == 0x2A0);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_11 {
    s32 field_0;
    u8 unknown_4[0x114];
    u32 field_118;
};
static_assert(sizeof(Object_11) == 0x11C);
struct Game {
    u8 unknown_0[0x614];
    s32 gameMode;
    u8 unknown_618[0xA1C];
    Object_11 field_1034;
};
static_assert(sizeof(Game) == 0x1150);
#pragma pack(pop)
}
