#pragma once
#include "../auto/auto_support.h"

namespace game::h5d73a0 {
#pragma pack(push, 1)
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x148];
    Ref<GuiWidget> field_148;
    Ref<GuiWidget> field_14C;
    u8 unknown_150[0x100];
    Ref<GuiWidget> rows[8];
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x270);
struct LobbyPlayer {
    u8 unknown_0[0x8];
    u8 present;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
    u8 ready;
    u8 unknown_D[0xF];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 side;
    s32 skill;
    u8 unknown_30[0x28];
    char name[0x20];
    char tag[0x8];
    u32 xuidLow, xuidHigh;
    u8 unknown_88[0x1];
    u8 field_89;
    u8 unknown_8A[0x6];
    u8 rank;
    u8 unknown_91[0x3];
    s32 voice;                                                            // 1 has a microphone, 2 speaks elsewhere
    u8 unknown_98[0x38];
    u32 ownedLow, ownedHigh;
};
static_assert(sizeof(LobbyPlayer) == 0xD8);
struct Game {
    u8 unknown_0[0x18C8];
    s32 field_18C8;
    Ref<LobbyPlayer> players[8];
    s32 ownPlayer;
    u8 unknown_18F0[0x608];
    u32 peers;
    u8 unknown_1EFC[0x164];
    u32 neededLow, neededHigh;
    u8 unknown_2068[0x18];
    u32 muted;
    u8 unknown_2084[0x108];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Color { float red, green, blue, alpha; };
#pragma pack(pop)
}
