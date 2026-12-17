// by hand: fix_rest, 15.12.2026; the judge: proven
#include "multi_game_lobby_screen_destruct_calls.h"

namespace game::net_multi_game_lobby_screen_destruct {
namespace {
// 5E0DB0
void deleteAll(Widgets& widgets) {
    for (u32 i = 0; widgets.first && i < u32(widgets.last.get() - widgets.first.get()); ++i) {
        auto& widget = widgets.first.get()[i];
        if (!widget) continue;
        callVirtual(widget.get(), 1 /* dtor */, {1});
        widget.address = 0;
    }
    widgets.last = widgets.first;
}

void release(Widgets& widgets) {
    if (widgets.first) exe::free(widgets.first);
    widgets.first.address = widgets.last.address = 0;
    widgets.end = 0;
}

void empty(s32 page, GuiScroller* scroller) {
    exe::function_AA83F0(page);
    exe::GuiScroller_SetScrollRange(scroller, 0);
    exe::GuiScroller_AttachContent(scroller, 0);
}

// 5E0DB0
void MultiGameLobbyScreen_Destruct(MultiGameLobbyScreen* self) {
    self->base = game::exe::var::rdata::rdata_CF23E4;
    self->lobbyPage = game::exe::var::rdata::rdata_CF23D0;
    self->lobbySettingsPage = game::exe::var::rdata::rdata_CF23B0;
    exe::MultiChatScreen_ClearLogs(g_E198B4->multiChatScreen_54);
    empty(self->field_134, &self->field_158);
    empty(self->field_B4, &self->field_CC);
    deleteAll(self->maps);
    deleteAll(self->players);
    exe::GuiManager_RemoveAndDestroyPage(exe::GuiManager_GetOrCreate(0), self->field_14);
    exe::GuiManager_RemoveAndDestroyPage(exe::GuiManager_GetOrCreate(0), self->field_18);
    if (self->firstMapEntry) {
        for (auto* entry = self->firstMapEntry.get(); entry != self->lastMapEntry.get(); ++entry) exe::LobbyMapEntry_Destruct(entry);
        exe::free(self->firstMapEntry);
    }
    self->firstMapEntry.address = 0;
    self->lastMapEntry.address = 0;
    self->field_2EC = 0;
    release(self->players);
    release(self->field_234);
    release(self->maps);
    self->lobbyPage = game::exe::vtable::ListListener;
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_Destruct), "net_multi_game_lobby_screen_destruct", "MultiGameLobbyScreen_Destruct", GAME_MEMBER(MultiGameLobbyScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
