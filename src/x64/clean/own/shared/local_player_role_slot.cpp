// local_player_role_slot.cpp - the role slot test of a unit (the exe name: isLocalPlayersRoleSlot): false for slots 8 and up
// and for a slot whose player is present (in the other mode: when the view's player is present); true otherwise.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_local_player_role_slot {
namespace {
using namespace ::game;

struct RoleUnit { u8 unknown000[0x1AC]; s32 roleSlot; };
static_assert(offsetof(RoleUnit, roleSlot) == 0x1AC);
struct Player { u8 unknown00[0xC8]; u8 present; };
static_assert(offsetof(Player, present) == 0xC8);
struct Game { u8 unknown0000[0x18CC]; Ref<Player> players[8]; u8 unknown18EC[0x6F8]; u32 perSlotPlayers; };
static_assert(offsetof(Game, players) == 0x18CC && offsetof(Game, perSlotPlayers) == 0x1FE4);
struct ViewPlayer { u8 unknown0[5]; u8 present; };
struct View { u8 unknown00[0x54]; Ref<ViewPlayer> player; };
static_assert(offsetof(View, player) == 0x54);

// 779B60
// the answer is al; the rest of eax is the last pointer the exe loaded (callers read al only)
u32 isLocalPlayersRoleSlot(const RoleUnit* self) {
    const auto answer = [](u32 eax, bool yes) { return (eax & ~0xFFu) | (yes ? 1u : 0u); };
    const s32 slot = self->roleSlot;
    if (slot >= 8) return answer(cpu().eax, false);
    const u32 gameAddress = global<u32>(::game::exe::var::theGame);
    const Game* game = x32::gp<const Game>(gameAddress);
    if (!game) return answer(gameAddress, true);
    if (game->perSlotPlayers != 0) {
        const Player* player = game->players[slot].get();
        return answer(addressOf(player), !player || player->present == 0);
    }
    const u32 viewAddress = global<u32>(::game::exe::var::view);
    const View* view = x32::gp<const View>(viewAddress);
    if (!view || !view->player) return answer(viewAddress, true);
    return answer(view->player.address, view->player.get()->present == 0);
}

x32::Rep rows[] = {
    {0x779B60, "shared_local_player_role_slot", "isLocalPlayersRoleSlot", GAME_MEMBER(isLocalPlayersRoleSlot)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace shared_local_player_role_slot
