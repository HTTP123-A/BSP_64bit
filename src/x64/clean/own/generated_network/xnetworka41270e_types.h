// xnetworka41270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka41270e {
#pragma pack(push, 1)
struct BSP;
struct MNetworkClientXLive;
struct Object_3;
struct MNetworkServerXLive;
struct SessionTarget;
struct NetworkConsoleSend;

struct BSP {
    Ref<Object_3> model;
};
static_assert(sizeof(BSP) == 0x4);
struct MNetworkClientXLive {
    s32 field_0;
    u8 unknown_4[0xC4];
    BSP field_C8;
    u8 unknown_CC[0x870];
    Ref<SessionTarget> sessionTarget_93C;
    u8 unknown_940[0x98];
    s32 field_9D8;
};
static_assert(sizeof(MNetworkClientXLive) == 0x9DC);
struct Object_3 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct MNetworkServerXLive {
    u32 table;
    u8 unknown_4[0xA0];
    BSP field_A4;
};
static_assert(sizeof(MNetworkServerXLive) == 0xA8);
struct SessionTarget {
    s32 field_0;
};
static_assert(sizeof(SessionTarget) == 0x4);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
