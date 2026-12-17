#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_message_formation_set_write {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
    s32 field_28;
    s32 position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
