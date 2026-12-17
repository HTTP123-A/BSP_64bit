#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_pump_receive_queue {
#pragma pack(push, 1)
struct Session;
struct GamePeer;
struct PowerUpManager;
struct Game;
struct Object_9;
struct Object_10;
struct PlayerRecord;
struct MessageManager;
struct SessionMessage;
struct TacticalLibrary;
struct MetricsSystem;
struct MusicDirector;

struct MessageSender {
    u8 unknown_0[0xC];
    s32 field_C;
};
struct SessionMessage {
    u8 unknown_0[0x8];
    Ref<MessageSender> sender;
    s32 tick;
    u8 kind;
    u8 unknown_11[0x3];
    Ref<PlayerRecord> player;
    union {
        struct { s32 value, field_1C; };
        u8 flag;
        String text;
    };
    s32 field_20;
    u32 field_24;
    u8 unknown_28[0x8];
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
};
static_assert(sizeof(SessionMessage) == 0x38);
struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<GamePeer> transport;
    Ref<GamePeer> fallbackTransport;
    u8 unknown_190[0xBC];
    Ref<Ref<SessionMessage>> queue;
    s32 queueLength;
    u8 unknown_254[0x4];
    Ref<Ref<SessionMessage>> nextInQueue;
    u8 unknown_25C[0x18];
    u8 field_274;
    u8 unknown_275[0x3];
};
static_assert(sizeof(Session) == 0x278);
struct GamePeer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GamePeer) == 0x4);
struct PowerUpManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerUpManager) == 0x4);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x4C];
    s32 field_624;
    u8 unknown_628[0x1BB4];
    Ref<MessageManager> messageManager_21DC;
    u8 unknown_21E0[0x4];
    Ref<SessionMessage> dialogue;
};
static_assert(sizeof(Game) == 0x21E8);
struct Object_9 {
    u8 unknown_0[0x70];
    Ref<TacticalLibrary> tacticalLibrary_70;
};
static_assert(sizeof(Object_9) == 0x74);
struct Object_10 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_10) == 0x78);
struct PlayerRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlayerRecord) == 0x4);
struct MessageManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MessageManager) == 0x4);
struct TacticalLibrary {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibrary) == 0x4);
struct MetricsSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MetricsSystem) == 0x4);
struct MusicDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MusicDirector) == 0x4);
#pragma pack(pop)
}
