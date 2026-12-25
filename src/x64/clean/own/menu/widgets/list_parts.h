// list_parts.h - a list of rows (GuiListbox). A row is a widget; its userData says what it stands for.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "widget_parts.h"

namespace menu {
using Rows = List<Ref<Widget>>;
struct ListBox : Widget {
    s32 rowsPassed;                                                       // ? how many rows the choice has gone past the end of a page, 0 to rows of all pages - rows of a page
    Vec3 highlightPlace;                                                  // where the highlight was put last, without its offset
    Rows rows;                                                            // of a list with pages: those of this page
    Ref<Rows> chosenIn;                                                   // always &rows: the game keeps list and node of a place together
    Ref<Rows::Node> chosen;                                               // rows.head = nothing is chosen
    Ref<Widget> announced;                                                // the chosen row the listener knows of
    Ref<void> rowListener;                                                // told when a row is taken: RowEvent
    s32 highlightNumber;                                                  // of GuiManager: 1 or 2, -1 = none
    u8 keepsRows, centresRows, staysActive, isHorizontal;                 // the file has placed the rows; they stand around the middle; they are drawn as in use without the keys; side by side
    u8 hasOwnHighlight, choosesAnyRow, gap122[2];                         // the choice may stop at a row that is out of use, too
    float rowWidth, highlightHeight;                                      // all rows are made as wide as this, 0 = each as its text; the highlight is this much higher than a row
    Vec3 highlightOffset;
    u8 pointerNeedsActiveRow, gap139[3];
    float lineDistance;                                                   // between two rows
    u8 needsButtonDown, tellsSecondButton, gap142[2];                     // the mouse counts only while its button 0 is held; the listener hears of button 1
    u32 inputFilter;                                                      // a function that says what the player does, 0 = the usual one
    u8 hasPages, runsRound, takesPointer, gap14B;                         // runsRound: behind the last row comes the first (or the next page), else the choice stops there
    Rows allRows;                                                         // of a list with pages
    s32 rowsOfPage;
    Ref<Widget> backArrow, onArrow;                                       // the icons that turn the page
    s32 firstOfPage;                                                      // number of the first row shown
    float arrowWait;                                                      // seconds until a click on an arrow counts again
    Vector<String> names;                                                 // the rows as the layout file names them
};
AT_OFFSET(ListBox, highlightPlace, 0xF0); AT_OFFSET(ListBox, rows, 0xFC); AT_OFFSET(ListBox, chosen, 0x10C); AT_OFFSET(ListBox, rowListener, 0x114); AT_OFFSET(ListBox, isHorizontal, 0x11F); AT_OFFSET(ListBox, hasOwnHighlight, 0x120);
AT_OFFSET(ListBox, rowWidth, 0x124); AT_OFFSET(ListBox, highlightOffset, 0x12C); AT_OFFSET(ListBox, lineDistance, 0x13C); AT_OFFSET(ListBox, inputFilter, 0x144); AT_OFFSET(ListBox, takesPointer, 0x14A); AT_OFFSET(ListBox, allRows, 0x14C);
AT_OFFSET(ListBox, rowsOfPage, 0x158); AT_OFFSET(ListBox, onArrow, 0x160); AT_OFFSET(ListBox, arrowWait, 0x168); AT_OFFSET(ListBox, names, 0x16C); static_assert(sizeof(ListBox) == 0x17C);
enum ListSlot : int { kPlaceRows = 31, kRedrawRows = 32, kMoveChoice = 33, kMoveChoiceNoRound = 34, kHasUsableRow = 35 };         // functions of a list's table
enum RowEvent : int { kRowTaken = 1, kRowChosen = 2, kEndReached = 3, kRowSecondButton = 4 };                                     // functions of the listener: (row, list), kEndReached: (at the top, at the bottom, list)
enum class RowLook : s32 { kNormal = 0, kChosen = 1, kOutOfUse = 3 };

inline void choose(ListBox* w, Rows::Node* node) { setRef(w->chosenIn, &w->rows); setRef(w->chosen, node); }
inline void chooseNone(ListBox* w) { choose(w, w->rows.head.get()); }
inline Widget* chosenRow(const ListBox* w) { return w->chosen.address == w->rows.head.address ? nullptr : w->chosen->value.get(); }
inline void redrawRows(ListBox* w) { callVirtual(w, kRedrawRows, {0}); }
inline void lookOfRow(ListBox* w, Rows::Node* node, RowLook look) { callVia<u32>(k3_00A9BA90, ::game::exe::fn::guiListbox::applyRowState, w, {&w->rows, node, look}); }
inline Widget* highlightOf(const ListBox* w) { return call<Widget*>(::game::exe::fn::guiManager::selectHighlightWidget, guiManager(), {w->highlightNumber}); }
}  // namespace menu
