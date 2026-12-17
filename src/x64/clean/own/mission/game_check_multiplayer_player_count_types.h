#pragma once
#include "../auto/auto_support.h"

namespace game::mission_game_check_multiplayer_player_count {
#pragma pack(push, 1)
struct MenuPromptScreen;
struct Player;
struct Mission;
struct Session;
struct Game;
struct ParticipantSlot {
    u8 unknown_0[0x28];
    s32 side;
    u8 unknown_2C[0xEC];
};
static_assert(sizeof(ParticipantSlot) == 0x118);
struct Player {
    u8 unknown_0[9];
    u8 unused;
    u8 unknown_A[0x11];
    u8 surrendered;
    u8 unknown_1C[0xC];
    s32 side;
};
struct Mission {
    u8 unknown_0[0x988];
    s32 playerCount;
};
struct Session {
    u8 unknown_0[0x4D];
    u8 running;
};
struct WarningManager;
struct NarrativeList;
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x24];
    Ref<Mission> mission;
    u8 unknown_600[0x148];
    ParticipantSlot slots[8];
    u8 unknown_1008[0x8C4];
    Ref<Player> players[8];
    u8 unknown_18EC[0x5F9];
    u8 field_1EE5;
    u8 unknown_1EE6[0xFE];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x53];
    Ref<WarningManager> warningManager;
    u8 unknown_21E4[4];
    Ref<NarrativeList> subtitles;
};
static_assert(offsetof(Game, players) == 0x18CC && offsetof(Game, subtitles) == 0x21E8);
#pragma pack(pop)
}
