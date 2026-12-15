// common.h - calls typed once
#pragma once
#include "../gui_common.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- calls typed once

inline void showScreen(Screen* screen) {
    screen->active = 1;
    screen->shown = 1;
    game::frontEndScreenCommitVisibility(screen);
    vcall<void, 0x18>(screen);                                                                          // Enter
}

inline void endThumbDrag(GuiScroller* scroller) { game::guiScrollerEndThumbDrag(scroller); }
inline void stopAutoScroll(GuiScroller* scroller) { game::guiScrollerSetAutoScroll(scroller, 0, 0.0f, 0); }
inline void detachContent(GuiScroller* scroller) { game::guiScrollerAttachContent(scroller, 0); }

}  // namespace gui::menu_parts
