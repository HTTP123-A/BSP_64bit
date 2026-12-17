#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_message_16_read {
#pragma pack(push, 1)
struct SmoothedRemainderTriplet { float first, second, third; };
struct SessionMessage16 {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x4];
    SmoothedRemainderTriplet triplets[8];
};
static_assert(sizeof(SessionMessage16) == 0x78);
struct BitCursor { u32 data; s32 size; u32 current; s32 bit; };
struct Packet { u32 field_0; BitCursor reader; };
#pragma pack(pop)
}
