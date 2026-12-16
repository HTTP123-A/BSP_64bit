// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h5e0db0_calls.h"

namespace game::h5e0db0 {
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
    self->base = kTable_MultiGameLobbyScreen;
    self->lobbyPage = kTable_MultiGameLobbyScreen_;
    self->lobbySettingsPage = kTable_MultiGameLobbyScreen__;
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
    self->lobbyPage = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_Destruct), "auto_network", "MultiGameLobbyScreen_Destruct", GAME_MEMBER(MultiGameLobbyScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
