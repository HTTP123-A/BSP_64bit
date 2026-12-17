// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_client_apply_select_player_calls.h"

namespace game::net_session_client_apply_select_player {
namespace {
// 7705A0
// to polish: 13 places without a name
void Session_ClientApplySelectPlayer(s32 extra, s32 arg1, s32 arg2) {
    if (arg1 >= 0) {
        auto* game2 = g_E188A8.get();
        exe::Game_BindParticipantRecordToSlot(game2, advance(game2, arg1 * 280 + 1864), arg2);
        auto* game3 = g_E188A8.get();
        if (arg1 == game3->localSlot) {
            exe::Game_SetLocalPlayerSlot(game3, arg2);
            auto* menuManager = g_E198B4.get();
            if (menuManager && menuManager->multiGameLobby_48) {
                exe::MultiGameLobby_OnLocalSlotChanged(menuManager->multiGameLobby_48);
                menuManager = g_E198B4.get();
            }
            if (g_E198AC && menuManager && exe::MenuManager_HasScreen(menuManager, 11, 0)) {
                exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
            }
        }
    }
    else {
        if (g_E198AC) {
            auto* menuManager2 = g_E198B4.get();
            if (menuManager2 && exe::MenuManager_HasScreen(menuManager2, 11, 0)) {
                exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
            }
        }
        auto* game4 = g_E188A8.get();
        if (game4->localPlayer == arg2) {
            exe::Game_SetLocalPlayerSlot(game4, -1);
            game4 = g_E188A8.get();
        }
        String string{};
        exe::NativeString_Assign(&string, at<s32>(game4, arg2 * 4 + 6348) + 88);
        exe::Game_RestoreMissionParticipantRecord(g_E188A8, arg2);
        auto* game5 = g_E188A8.get();
        const s32 state = game5->state;
        auto* characters = string.characters.get();
        if (state == 13 || state == 10 || state == 16) {
            auto* p = characters ? characters : pointer<char>(game::exe::var::data::data_F1B03C);
            const s32 value = at<s32>(game5, arg2 * 4 + 6348) + 88 - s32(addressOf(p));
            s32 p2{};
            do {
                p2 = *p;
                p[value] = u8(p2);
                ++p;
            } while (u8(p2) != 0);
        }
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), characters, sizedStoragePool, 1);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_7705A0(Cpu& c) { enterPrivate(c, 2, [&] { return Session_ClientApplySelectPlayer(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_Session_ClientApplySelectPlayer), "net_session_client_apply_select_player", "Session_ClientApplySelectPlayer", enter_7705A0},
};
const bool installed = install(rows);
}  // namespace
}
