// by hand: fix_network, 15.12.2026; the judge: weak
#include "h6888e0_calls.h"

namespace game::h6888e0 {
namespace {
// 6888E0
void MultiMenu_Destroy(MultiMenu* self) {
    self->field_0 = kTable_MultiMenu;
    ScreenList screens{};
    for (const Ref<FrontEndScreen> screen : self->screens) exe::ScreenList_PushBack(&screens, &screen);
    for (u32 i = screens.first.address; i != screens.last.address; i += 4) {
        FrontEndScreen* const screen = at<Ref<FrontEndScreen>>(i, 0).get();
        if (!screen) continue;
        if (screen->field_5 != 0) callVirtual(screen, 7 /* BaseExit */);
        screen->field_4 = 0;
        screen->field_5 = 0;
        exe::FrontEndScreen_CommitVisibility(screen);
    }
    for (u32 i = screens.first.address; i != screens.last.address; i += 4) {
        FrontEndScreen* const screen = at<Ref<FrontEndScreen>>(i, 0).get();
        if (screen) callVirtual(screen, 3, {1});                          // deletes it
    }
    g_E198B4 = 0;
    if (screens.first) exe::free(screens.first);
    if (self->field_5C != 0) exe::free(self->field_5C);
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    exe::FrontEndManager_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MultiMenu_Destroy), "auto_network", "MultiMenu_Destroy", GAME_MEMBER(MultiMenu_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
