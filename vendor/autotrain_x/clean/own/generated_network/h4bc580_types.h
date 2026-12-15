#pragma once
#include "../auto/auto_support.h"

namespace game::h4bc580 {
#pragma pack(push, 1)
struct Xuid { u32 low, high; };
struct Friend {                                                           // XONLINE_FRIEND of xonline.h
    Xuid xuid;
    u8 unknown_8[0xBC];
};
static_assert(sizeof(Friend) == 0xC4);
struct StatsSpec {                                                        // XUSER_STATS_SPEC
    u32 view, columnCount;
    u16 columns[64];
};
static_assert(sizeof(StatsSpec) == 0x88);
struct Game {
    u8 unknown_0[0x22DE];
    Friend friends[100];
    u8 unknown_6F6E[0xC6];
    u32 friendCount;
    s32 statsOverlapped[7];                                               // XOVERLAPPED
    s32 statsResults;
    s32 request;
};
static_assert(sizeof(Game) == 0x705C);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
#pragma pack(pop)
}
