#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_send_game_setup_message {
#pragma pack(push, 1)
struct SessionTransport { u8 unknown_0[0x4]; };
struct Session {
    u8 unknown_0[0x188];
    Ref<SessionTransport> transport;
};
static_assert(sizeof(Session) == 0x18C);
struct GameSetupMessage {
    u32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 part;                                                             // 0 .. 5 one text of list number part, 6 all numbers
    u8 bytes[0x100];
    s32 counts[6];                                                        // part 6: how many of the bytes belong to which list
    u8 unknown_134[0x4];
};
static_assert(sizeof(GameSetupMessage) == 0x138);
struct TextList { u32 allocator; Ref<String> first, last, limit; };
struct FlagList { s32 count; u32 allocator; Ref<u32> first, last, limit; };    // vector<bool>
struct NumberList { u32 allocator; Ref<s32> first, last, limit; };
struct FlagPlace { Ref<FlagList> list; Ref<u32> word; u32 bit; };         // its iterator
#pragma pack(pop)
}
