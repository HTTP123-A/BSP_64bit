// by hand: fix_network, 15.12.2026; the judge: proven
#include "h4bc580_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4bc580 {
namespace {
// 4BC580
void Game_BeginFriendsLeaderboardRead(Game* self, s32 view, u32, u32) {
    if (self->statsResults != 0) {
        exe::free(self->statsResults);
        self->statsResults = 0;
    }
    self->request = 2;
    Xuid players[101]{};
    for (u32 i = 0; i < self->friendCount; ++i) players[i] = self->friends[i].xuid;
    const u32 friendCount = self->friendCount;
    const u64 own = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
    players[friendCount] = {u32(own), u32(own >> 32)};
    StatsSpec spec{};
    spec.view = view;
    spec.columnCount = 1;
    u32 bytes = 0;
    if (exe::XUserReadStats(0, friendCount + 1, players, 1, &spec, &bytes, 0, 0) != 122 /* the buffer is too small: bytes says how large */) return;
    self->statsResults = exe::operator_new(bytes);
    std::memset(self->statsOverlapped, 0, sizeof(self->statsOverlapped));
    exe::XUserReadStats(0, self->friendCount + 1, players, 1, &spec, &bytes, self->statsResults, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Game_BeginFriendsLeaderboardRead), "auto_network", "Game_BeginFriendsLeaderboardRead", GAME_MEMBER(Game_BeginFriendsLeaderboardRead)},
};
extern "C" const x32::Fn k3a_004BC580 = GAME_MEMBER(Game_BeginFriendsLeaderboardRead); extern "C" void k3_004BC580(x32::Cpu& c) { k3a_004BC580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
