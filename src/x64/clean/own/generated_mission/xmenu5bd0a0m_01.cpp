// xmenu5bd0a0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5bd0a0m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5bd0a0m {
namespace {
// 5D8700
void MultiGameLobby_OnPlayerRowActivate(MultiGameLobby* self) {
    g_E08958 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
    String string{};
    string.construct(pointer<char>(kText_player_name_Text));
    String* string2 = pointer<String>(exe::GuiWidget_FindChildByName(self->guiWidget_250[g_E08958], &string, 1) + 244);
    as<String>(&g_E195D4)->assign(*string2);
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobby_OnPlayerRowActivate), "auto_mission", "MultiGameLobby_OnPlayerRowActivate", GAME_MEMBER(MultiGameLobby_OnPlayerRowActivate)},
};
extern "C" const x32::Fn k3a_005D8700 = GAME_MEMBER(MultiGameLobby_OnPlayerRowActivate); extern "C" void k3_005D8700(x32::Cpu& c) { k3a_005D8700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
