// list_choice.cpp - lists: the choice moves with the keys and the mouse, and the listener is told.
#include "list_parts.h"
#include "own/input/input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_list_choice";
constexpr float kArrowWaitSeconds = 0.1f;                                 // a mouse button that is held turns one page in this time
enum MenuAction : s32 { kMenuUp = 70, kMenuDown = 71, kMenuTake = 74 };   // actions of the controls

bool isEnd(const ListBox* w) { return w->chosen.address == w->rows.head.address; }
void playSound(bool a, bool b) { callRegisters(global<u32>(exe::var::menu::afterInput), a, b); }    // (1, 0) another row is chosen, (0, 1) a row is taken

// ---- the look of the rows follows the choice, the listener hears of a new one
void announceChoice(ListBox* w, bool always) {
    if (!always && w->announced.get() == chosenRow(w) && !w->hasPages) return;
    if (w->rowListener) callVirtual(w->rowListener.get(), kRowChosen, {chosenRow(w), w});
    if (w->rows.count != 0 && !isEnd(w)) playSound(true, false);
    setRef(w->announced, chosenRow(w));
}
void chooseByData(ListBox* w, s32 data) {                                 // the first row that stands for it. None, if there is none or it is out of use
    chooseNone(w);
    for (Rows::Node* node = w->rows.head->next.get(); node != w->rows.head.get(); node = node->next.get()) {
        if (static_cast<s32>(node->value->userData) != data) continue;
        if (!node->value->isDisabled) choose(w, node);
        break;
    }
    redrawRows(w);
}

// ---- up and down
bool mayStop(const ListBox* w) { return !w->chosen->value->isDisabled || w->choosesAnyRow; }
void tellEndReached(ListBox* w, bool atTop) { if (w->rowListener) callVirtual(w->rowListener.get(), kEndReached, {atTop, !atTop, w}); }
void turnPage(ListBox* w, s32 rows) {
    w->firstOfPage += rows;
    call(exe::fn::hud::BSP_GuiListbox_RebuildPage, w);
}
void goDown(ListBox* w) {
    if (isEnd(w)) choose(w, w->rows.head->next.get());                    // nothing chosen: the second row is the next, as in the game
    do {
        w->chosen = w->chosen->next;
        if (!isEnd(w)) continue;
        const s32 most = w->allRows.count - w->rowsOfPage;                // the last page starts here
        if (static_cast<u32>(w->allRows.count) > static_cast<u32>(w->rowsOfPage) && w->rowsPassed != most) ++w->rowsPassed;
        if (!w->hasPages) { choose(w, w->rows.head->next.get()); continue; }
        if (w->firstOfPage >= most) {
            w->chosen = w->chosen->previous;
            tellEndReached(w, false);
            break;
        }
        turnPage(w, 1);
        choose(w, w->rows.head->previous.get());
    } while (!mayStop(w));
    if (w->hasPages) while (!isEnd(w) && !mayStop(w)) w->chosen = w->chosen->previous;             // no row can be chosen: none is. The game read the end of the list as a row
}
void goUp(ListBox* w) {
    do {
        if (w->chosen.address == w->rows.head->next.address) {
            if (w->rowsPassed != 0) --w->rowsPassed;
            if (!w->hasPages) chooseNone(w);
            else if (w->firstOfPage <= 0) { tellEndReached(w, true); break; }
            else {
                turnPage(w, -1);
                choose(w, w->rows.head->next->next.get());                // the row that was the first so far
            }
        }
        w->chosen = w->chosen->previous;
    } while (!mayStop(w));
    if (w->hasPages) while (!isEnd(w) && !mayStop(w)) w->chosen = w->chosen->next;
}
void moveChoice(ListBox* w, u32 down) {
    if (!w->runsRound) { callVirtual(w, kMoveChoiceNoRound, {down}); return; }
    if (!callVirtual<bool>(w, kHasUsableRow)) chooseNone(w);
    else if (static_cast<u8>(down)) goDown(w);
    else goUp(w);
    redrawRows(w);
}

// ---- the mouse is over a row (or an arrow of the list) or has left it: row = null
void tellOfRow(ListBox* w, RowEvent event) {
    if (w->rowListener && chosenRow(w) && !chosenRow(w)->isDisabled) callVirtual(w->rowListener.get(), event, {chosenRow(w), w});
    playSound(false, true);
}
bool mouseTakes() {                                                       // the button that takes a row was pressed
    alignas(4) u8 pressed[4] = {};
    callRegisters(global<u32>(exe::var::menu::mouseTakes), pressed, 0);
    return pressed[0] != 0;
}
void* mouseDevice() { return call<void*>(exe::fn::menu::device, owners::inputDevices<hot::Ref<void>>().get(), {input::kMouse, 0}); }
void pointerOverRow(ListBox* w, Widget* row) {
    if (!w->takesPointer || w->isDisabled || (w->pointerNeedsActiveRow && (!row || !row->isActive))) return;
    const void* mouse = mouseDevice();
    if (!mouse) return;
    if (callVirtualFloat(mouse, input::kValueOf, {input::kMouseWheel}) != 0) return;                  // the wheel moves the rows under a mouse that stands still
    const bool isDown = callVirtual<bool>(mouse, input::kIsDown, {0});
    if (!isDown && w->needsButtonDown) return;
    if (w->hasPages && (row == w->backArrow.get() || row == w->onArrow.get())) {
        if (!isDown || !(w->arrowWait <= 0)) return;
        callVirtual(w, kMoveChoice, {row != w->backArrow.get()});
        w->arrowWait = kArrowWaitSeconds;
        return;
    }
    if (mouseTakes()) {
        if (chosenRow(w) != row) {
            call(exe::fn::hud::BSP_GuiListbox_SelectRow, w, {row});
            redrawRows(w);
        }
        tellOfRow(w, kRowTaken);
    }
    if (!w->tellsSecondButton) return;
    void* again = mouseDevice();
    if (again && call<bool>(exe::fn::hud::BSP_GuiListbox_IsRowActivatable, again, {1})) tellOfRow(w, kRowSecondButton);
}
void usualInput(u8* up, u8* down, u8* take) {                             // what the player wants from a list that has no way of its own to ask
    *up = actionRepeats(kMenuUp);
    *down = actionRepeats(kMenuDown);
    *take = actionRepeats(kMenuTake);
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_RefreshSelection, announceChoice),
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_SelectFirstItem, chooseByData),
    MENU_ROW(exe::fn::menu::GuiListbox_Navigate, moveChoice),
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_HandlePointerActivity, pointerOverRow),
    MENU_ROW2(exe::fn::camera::BSP_GuiListbox_ReadDefaultInput, usualInput),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00A9C860 = game::entryOf<x32::CC_THISCALL, &::menu::chooseByData>(); extern "C" void k3_00A9C860(x32::Cpu& c) { k3a_00A9C860(c); }   // K3 direct target
