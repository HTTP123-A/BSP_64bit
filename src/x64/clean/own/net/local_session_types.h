#pragma once
#include "../auto/auto_support.h"

// the words of the game's session (Game+1EF0) and of a session message that the local session reads and writes
namespace game::net_local_session {
#pragma pack(push, 1)
struct Peer;
struct ObserverNode;
struct SessionMessage;

struct Peer {                                 // an observer of a sender: whom a host message goes to
    u8 unknown_0[0x50];
    s32 id;
};
struct ObserverNode {                         // a node of the sender's observer list (+2A4)
    Ref<ObserverNode> next;
    u8 unknown_4[0x4];
    Ref<Peer> peer;
};
struct SessionMessage {
    u8 unknown_0[0xC];
    s32 tick;                                 // the fixed step it is for
    u8 kind;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 source;                               // the session id of its sender (+174)
    u8 unknown_1A[0x2];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Session {                              // the session (Game+1EF0); a sender is a session too
    u8 unknown_0[0xF4];
    s32 role;                                 // 0 alone, 1 host (a skirmish alone is a host without peers)
    u8 unknown_F8[0x7C];
    u16 id;
    u8 unknown_176[0xD6];
    Ref<Ref<SessionMessage>> queue;           // the ordered list of messages waiting for their step
    s32 queueLength;
    u32 queueRoom;
    Ref<Ref<SessionMessage>> nextInQueue;     // where a send goes while the list is drained, 0 = at the end
    u8 unknown_25C[0x48];
    u8 unknown_2A4[0x4];
    Ref<ObserverNode> observers;              // head node of the observer list
    u8 unknown_2AC[0x27C];
    s32 field_528;
};
static_assert(sizeof(Session) == 0x52C);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x1918];
    Session session;
};
static_assert(sizeof(Game) == 0x241C);
// the exe's bit writer with its bytes inside, and the reader over them (76E520 builds both on its stack)
constexpr u32 kStreamBytes = 0x400;
struct BitWriter {
    u32 data, room, cursor, bits;
    u8 bytes[kStreamBytes];
};
struct BitReader {
    u32 table, data, room, cursor, bits;
    u8 ownsData;
    u8 unknown_15[0x3];
};
#pragma pack(pop)
}  // namespace game::net_local_session
