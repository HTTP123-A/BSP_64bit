// by hand: fix_rest, 15.12.2026; the judge: proven
#include "multi_menu_refresh_online_player_list_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_multi_menu_refresh_online_player_list {
namespace {
// 689310
void construct(CharacterString& text) {
    text.capacity = 15;
    text.length = 0;
    text.inside[0] = 0;
}

void destroy(CharacterString& text) {
    if (text.capacity >= 16) exe::free(text.outside);
    construct(text);
}

const char* textOf(const CharacterString& text) { return text.capacity >= 16 ? text.outside.get() : text.inside; }

bool same(const CharacterString& a, const CharacterString& b) {
    return exe::STL_UnsignedByteSequence_Compare(textOf(a), textOf(b), std::min(a.length, b.length)) == 0 && a.length == b.length;
}

// 689310
void MultiMenu_RefreshOnlinePlayerList() {
    struct {                                                              // the order on the stack
        PlayerList players;
        CharacterString ownName;
        u32 unused[2];
        OnlinePlayerInfo own;
        CharacterString secondName;
    } frame{};
    construct(frame.ownName);
    construct(frame.secondName);
    callVirtual(g_F8A2FC.get(), 28, {&frame.ownName, &frame.secondName, 1});
    construct(frame.own.name);
    frame.own.field_2C = 0;
    frame.own.field_30 = 0;
    frame.own.field_38 = 0;
    frame.own.field_39 = 0;
    frame.own.field_3A = 1;
    frame.own.field_3B = 0;
    callVirtual(g_F8A2FC.get(), 31, {&frame.players});

    // nobody reads the entry found here any more; the list is only asked for
    auto* end = frame.players.head.get();
    for (auto* node = end->next.get(); node != end; node = node->next.get())
        if (same(frame.ownName, node->info.name)) exe::OnlinePlayerInfo_Assign(&frame.own, &node->info);
    g_E08701 = 1;
    callVirtual(g_F8A2FC.get(), 104, {0});
    exe::STL_List_ClearStrings(&frame.players);
    exe::free(frame.players.head);
    frame.players.head.address = 0;
    destroy(frame.own.name);
    destroy(frame.secondName);
    destroy(frame.ownName);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_MultiMenu_RefreshOnlinePlayerList), "net_multi_menu_refresh_online_player_list", "MultiMenu_RefreshOnlinePlayerList", GAME_STDCALL(MultiMenu_RefreshOnlinePlayerList)},
};
extern "C" const x32::Fn k3a_00689310 = GAME_STDCALL(MultiMenu_RefreshOnlinePlayerList); extern "C" void k3_00689310(x32::Cpu& c) { k3a_00689310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
