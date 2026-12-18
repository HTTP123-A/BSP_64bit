// leaderboard_read.cpp - asks the online service for the friends leaderboard: the ids of the known players plus the active
// player are handed over; when the service answers "buffer too small" (code 122) the game makes a reply buffer of the size it
// wants and asks again.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace network_leaderboard_read {
namespace {
using namespace ::game;

#pragma pack(push, 1)
struct PlayerSlot { u32 idLow, idHigh; u8 unknown08[0xBC]; };
struct Leaderboard {
    u8 unknown0000[0x22DE];
    PlayerSlot players[98];
    u8 unknown6DE6[0x7034 - 0x6DE6];
    u32 playerCount;
    u32 reply[7];                                               // the reply book-keeping, cleared when a new buffer is made
    Ref<void> replyBuffer;
    u32 state;
};
#pragma pack(pop)
static_assert(offsetof(Leaderboard, players) == 0x22DE && sizeof(PlayerSlot) == 0xC4 && offsetof(Leaderboard, playerCount) == 0x7034);
static_assert(offsetof(Leaderboard, reply) == 0x7038 && offsetof(Leaderboard, replyBuffer) == 0x7054 && offsetof(Leaderboard, state) == 0x7058);

// the request's locals as the exe keeps them: the service writes the size of the reply into 'replySize'
struct Request { u32 replySize; u32 caller; u32 one; u16 zero; };
static_assert(offsetof(Request, caller) == 4 && offsetof(Request, one) == 8 && offsetof(Request, zero) == 12);
struct PlayerId { u32 low, high; };

constexpr u32 kFrameBytes = 964;                                  // sub esp,948 + esi, edi + two pushed words
constexpr s32 kPlayerIdsAt = -808;                            // the id list, 8 bytes a player
constexpr s32 kRequestAt = -948;
constexpr u32 kInsufficientBuffer = 122;
constexpr u32 kStateWaiting = 2;

// 4BC580
u32 begin(Leaderboard* self, u32 caller, u32 unused2, u32 unused3) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    PlayerId* ids = &frameWord<PlayerId>(entry, kPlayerIdsAt);
    Request& request = frameWord<Request>(entry, kRequestAt);

    if (self->replyBuffer.address != 0) {
        call(::game::exe::fn::crt::free, 0, {self->replyBuffer.address});
        self->replyBuffer.address = 0;
    }
    self->state = kStateWaiting;
    for (u32 i = 0; i < self->playerCount; ++i) {
        ids[i].low = self->players[i].idLow;
        ids[i].high = self->players[i].idHigh;
    }
    const u32 count = self->playerCount;
    ids[count].low = call(::game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, global<u32>(::game::exe::var::users));
    ids[count].high = cpu().edx;
    request.caller = caller;
    request.one = 1;
    request.zero = 0;
    request.replySize = 0;
    u32 answer = call(::game::exe::fn::network::fn_A4D404, 0, {0, count + 1, ids, 1, &request.caller, &request.replySize, 0, 0});
    if (answer == kInsufficientBuffer) {
        self->replyBuffer.address = call(::game::exe::fn::memory::takeBytes, 0, {request.replySize});
        for (u32& word : self->reply) word = 0;
        answer = call(::game::exe::fn::network::fn_A4D404, 0, {0, self->playerCount + 1, ids, 1, &request.caller, &request.replySize, self->replyBuffer.address, 0});
    }
    return answer;
}

x32::Rep rows[] = {
    {0x4BC580, "network_leaderboard_read", "begin", GAME_MEMBER(begin)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_004BC580 = GAME_MEMBER(begin); extern "C" void k3_004BC580(x32::Cpu& c) { k3a_004BC580(c); }   // K3 direct target
}  // namespace
}  // namespace network_leaderboard_read
