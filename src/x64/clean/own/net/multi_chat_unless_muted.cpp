// multi_chat_unless_muted.cpp - a chat message of a multiplayer game is shown unless the local player has muted its sender.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace net_multi_chat_unless_muted {
namespace {
using namespace ::game;

struct Player { u8 unknown00[0x80]; u32 idLow, idHigh; };
static_assert(offsetof(Player, idLow) == 0x80 && offsetof(Player, idHigh) == 0x84);
struct Game { u8 unknown0000[0x18CC]; Ref<Player> players[8]; s32 localSlot; u8 unknown18F0[0x790]; u8 muteTable; };
static_assert(offsetof(Game, players) == 0x18CC && offsetof(Game, localSlot) == 0x18EC && offsetof(Game, muteTable) == 0x2080);

// 5D0770
// the mute table is asked with the local player's id (-1, -1 without one) and the sender's id (the last two arguments);
// the second argument is not passed on. The answer is the last call's eax
u32 addUnlessMuted(void* self, u32 message, u32 unused, u32 a3, u32 a4, u32 a5, u32 senderLow, u32 senderHigh) {
    (void)unused;
    ExeFrame frame(4);                                          // push esi: the callees find the stack as under the exe
    Game* game = x32::gp<Game>(owners::game<u32>());
    u32 low = ~0u, high = ~0u;
    const s32 slot = game->localSlot;
    if (slot >= 0 && slot <= 7) {
        const Player* local = game->players[slot].get();
        low = local->idLow;
        high = local->idHigh;
    }
    u32 muted;
    {
        ExeFrame withEdi(4);                                    // push edi around the first call
        muted = call(::game::exe::fn::sound::BSP_VoiceMuteTable_IsMuted, &game->muteTable, {low, high, senderLow, senderHigh});
    }
    if (muted & 0xFF) return muted;
    return call(::game::exe::fn::other::BSP_MultiChatScreen_AddMessage, self, {message, a3, a4, a5});
}

x32::Rep rows[] = {
    {0x5D0770, "net_multi_chat_unless_muted", "addUnlessMuted", GAME_MEMBER(addUnlessMuted)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_005D0770 = GAME_MEMBER(addUnlessMuted); extern "C" void k3_005D0770(x32::Cpu& c) { k3a_005D0770(c); }   // K3 direct target
}  // namespace
}  // namespace net_multi_chat_unless_muted
