// list_parts.h - a list of rows (GuiListbox). A row is a widget; its userData says what it stands for.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "widget_parts.h"

namespace menu {
using Rows = List<Ref<Widget>>;
struct ListBox : Widget {
    GAP(EC, F0);
    Vec3 highlightPlace;                                                  // where the highlight was put last, without its offset
    Rows rows;
    Ref<Rows> chosenIn;                                                   // always &rows: the game keeps list and node of a place together
    Ref<Rows::Node> chosen;                                               // rows.head = nothing is chosen
    GAP(110, 114);
    Ref<void> rowListener;                                                // told when a row is taken
    s32 highlightNumber;                                                  // of GuiManager, -1 = none ?
    u8 keepsRows, unknown11D, staysActive, gap11F;
    u8 hasOwnHighlight, gap121[3];
    float unknown124, highlightHeight;
    Vec3 highlightOffset;
    GAP(138, 144);
    u32 inputFilter;                                                      // a function that says what the player does, 0 = the usual one
    u8 highlightIsHigh; GAP(149, 14C);
    Rows unknown14C;
    GAP(158, 168);
    float unknown168;
    Vector<String> names;
};
AT_OFFSET(ListBox, rows, 0xFC); AT_OFFSET(ListBox, chosen, 0x10C); AT_OFFSET(ListBox, rowListener, 0x114); AT_OFFSET(ListBox, hasOwnHighlight, 0x120); AT_OFFSET(ListBox, unknown124, 0x124);
AT_OFFSET(ListBox, highlightOffset, 0x12C); AT_OFFSET(ListBox, inputFilter, 0x144); AT_OFFSET(ListBox, unknown14C, 0x14C); AT_OFFSET(ListBox, unknown168, 0x168); static_assert(sizeof(ListBox) == 0x17C);
enum class RowLook : s32 { kNormal = 0, kChosen = 1, kOutOfUse = 3 };

inline void choose(ListBox* w, Rows::Node* node) { setRef(w->chosenIn, &w->rows); setRef(w->chosen, node); }
inline void chooseNone(ListBox* w) { choose(w, w->rows.head.get()); }
inline Widget* chosenRow(const ListBox* w) { return w->chosen.address == w->rows.head.address ? nullptr : w->chosen->value.get(); }
inline void redrawRows(ListBox* w) { callVirtual(w, 32, {0}); }
inline void lookOfRow(ListBox* w, Rows::Node* node, RowLook look) { callVia<u32>(k3_00A9BA90, ::game::exe::fn::guiListbox::applyRowState, w, {&w->rows, node, look}); }
inline Widget* highlightOf(const ListBox* w) { return call<Widget*>(::game::exe::fn::guiManager::selectHighlightWidget, guiManager(), {w->highlightNumber}); }
}  // namespace menu
