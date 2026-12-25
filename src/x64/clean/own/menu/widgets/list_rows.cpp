// list_rows.cpp - lists: putting rows in, taking them out, placing them, pages of a long list, reading a list from a layout file and copying it.
#include "list_parts.h"
#include "text_parts.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_list_rows";
constexpr double kLayoutWidth = 960.0;                                    // the pages are drawn for this width in pixels
constexpr double kGapSideBySide = 0.02f;                                  // between two rows that stand side by side, share of the picture
constexpr float kTextIndent = -0.009375f;                                 // 9 pixels: the pointer finds a row that starts at the left a bit further left ?

// ---- the looks of a row: a row is a text or an icon, or a group of them
void showRowAs(ListBox* w, Rows*, Rows::Node* node, s32 look) {
    Widget* row = node->value.get();
    if (kindOf(row) != kGroup) { call(exe::fn::hud::BSP_GuiListbox_ApplyWidgetState, w, {row, look}); return; }
    for (const Ref<Widget>& part : row->children) call(exe::fn::hud::BSP_GuiListbox_ApplyWidgetState, w, {part, look});
}
void makeAsWide(const ListBox* w, TextWidget* text) {
    text->unknown1F0 = 0;
    if (w->rowWidth == 0) return;
    const Vec2 size{w->rowWidth, text->size.y};
    callVirtual(text, 22, {&size});
    if (text->alignment == 0) text->hitOffset = {kTextIndent, 0};
}
bool makeRowAsWide(ListBox* w, Widget* row, bool really) {                // -> there is a text in the row; its first one gets the width
    TextWidget* text = nullptr;
    if (kindOf(row) == kText) text = static_cast<TextWidget*>(row);
    else for (const Ref<Widget>& part : row->children) if (kindOf(part.get()) == kText) { text = static_cast<TextWidget*>(part.get()); break; }
    if (text && really) makeAsWide(w, text);
    return text != nullptr;
}
void makeRowsAsWide(ListBox* w, bool likeTheWidest, bool layRows) {       // false: every row is as wide as its text again
    w->rowWidth = 0;
    if (!likeTheWidest) return;
    Widget* highlight = highlightOf(w);
    if (highlight)                                                        // it measures the rows. A list without one leaves them alone, the game wrote to address 0
        for (const Ref<Widget>& row : w->rows) {
            callRegisters(exe::fn::menu::fitHighlight, row, highlight, {0.0f});
            if (highlight->size.x > w->rowWidth) w->rowWidth = highlight->size.x;
        }
    call(exe::fn::hud::BSP_GuiListbox_SetField124, w, {w->rowWidth, layRows});
}

// ---- where the rows stand
void moveToHeight(Widget* row, float y) { call(exe::fn::hud::BSP_GuiWidget_SetLocalY, row, {y}); }
void placeRows(ListBox* w) {
    if (w->keepsRows) return;
    const WorkingPrecision kept;
    float at = 0;                                                         // to the right or downwards
    for (const Ref<Widget>& row : w->rows) {
        if (w->isHorizontal) {
            call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, row, {at, 0.0f});
            const float width = static_cast<float>(static_cast<const TextWidget*>(row.get())->textWidth / kLayoutWidth);
            at = static_cast<float>(kept(width + kGapSideBySide) + at);
        } else {
            call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, row, {0.0f, at});
            at = static_cast<float>(kept(static_cast<double>(row->size.y) + w->lineDistance) + at);
        }
    }
    if (!w->centresRows) return;
    at = static_cast<float>(-static_cast<double>(at) * 0.5);
    for (const Ref<Widget>& row : w->rows) {
        moveToHeight(row.get(), at);
        at = static_cast<float>(kept(static_cast<double>(row->size.y) + w->lineDistance) + at);
    }
}
// rows make room at a place: those above it go up, the others down. A list that hangs from its top only moves the rows behind the place, by half a row
void openGap(ListBox* w, s32 index, float distance, bool alsoAbove) {
    constexpr float kLeastDistance = 0.001f;
    if (!w->centresRows && !alsoAbove) { call(exe::fn::hud::BSP_GuiListbox_ScrollBy, w, {w->rows.count - index}); return; }
    if (w->rows.head->next.address == w->rows.head.address) return;       // no rows. The game read the height of the end of the list
    if (!(distance > kLeastDistance)) distance = static_cast<float>(w->rows.head->next->value->size.y * 0.25);
    s32 i = 0;
    for (const Ref<Widget>& row : w->rows) {
        const float step = i++ < index ? -distance : distance;
        moveToHeight(row.get(), static_cast<float>(static_cast<double>(row->position.y) + step));
    }
}

// ---- rows come and go
struct RowPlace { Ref<Rows> in; Ref<Rows::Node> node; };
void insertRow(ListBox* w, Widget* row, const RowPlace* at, bool behind) {                         // no place = at the end
    show(row, true);
    if (!at) {
        call(exe::fn::menu::attach, w, {row, 0});
        Ref<Widget> item;
        setRef(item, row);
        w->rows.append(item);
    } else {
        RowPlace place = *at;
        if (behind) place.node = place.node->next;
        call(exe::fn::menu::attach, w, {row, &place});
        Ref<Widget> item;
        setRef(item, row);
        w->rows.insert(place.node.get(), item);
    }
    if (w->rows.count == 1) {                                             // the first row of all is chosen, if it can be
        Rows::Node* first = w->rows.head->next.get();
        choose(w, first->value->isDisabled ? w->rows.head.get() : first);
        redrawRows(w);
    }
    callVirtual(w, kPlaceRows);
}
void deleteRows(ListBox* w) {
    const Ref<void> listener = w->rowListener;                            // hears nothing of rows that are half gone
    w->rowListener.address = 0;
    for (const Ref<Widget>& row : w->rows) if (row) deleteWidget(row.get());
    w->rows.clear();
    chooseNone(w);
    w->announced.address = 0;
    w->rowListener = listener;
    redrawRows(w);
}

// ---- the page of a long list is put together anew: its rows are taken out (they live on in allRows) and those from firstOfPage on come in
void rebuildPage(ListBox* w) {
    const Ref<void> listener = w->rowListener;
    w->rowListener.address = 0;
    Widget* before = chosenRow(w);
    while (w->rows.count != 0) {
        Ref<Widget> row = w->rows.head->next->value;
        show(row, false);
        call(exe::fn::hud::BSP_GuiWidget_ListRemoveMatchingValues, &w->rows, {&row});
        chooseNone(w);
        w->announced.address = 0;
        redrawRows(w);
        callVirtual(w, kPlaceRows);
    }
    const Rows::Node* node = w->allRows.head->next.get();
    const Rows::Node* end = w->allRows.head.get();
    for (s32 i = 0; i < w->firstOfPage && node != end; ++i) node = node->next.get();                 // a page behind the last row is empty; there the game called the fault of its C library, which ends the program
    for (s32 i = 0; i < w->rowsOfPage && node != w->allRows.head.get(); ++i, node = node->next.get()) call(exe::fn::guiListbox::insertRow, w, {node->value, 0, 0});
    if (before) call(exe::fn::hud::BSP_GuiListbox_SelectRow, w, {before});
    w->rowListener = listener;
    redrawRows(w);
    show(w->backArrow, true);
    show(w->onArrow, true);
}

// ---- the layout file
Property no() { return {kYesNoProperty, 0}; }
bool hasPart(void* reader, Property name) { return callVirtual<bool>(reader, 5, {name.type, name.word}); }
void readList(ListBox* w, void* reader) {
    call(exe::fn::menu::readWidget, w, {reader});
    readProperty(reader, "DontMoveTheItems", Property::at(kYesNoProperty, &w->keepsRows), no());
    readProperty(reader, "AutoControl", Property::at(kYesNoProperty, &w->staysActive), no());
    readProperty(reader, "NewHighlightIndex", Property::at(kWholeProperty, &w->highlightNumber), 1);
    readProperty(reader, "CenterVertical", Property::at(kYesNoProperty, &w->centresRows), no());
    w->names.clear();
    const Text lineDistance("LineDistance"), heightPlus("HeightPlus"), items("Items");
    if (hasPart(reader, Property::at(kTextProperty, lineDistance.characters))) readProperty(reader, "LineDistance", Property::at(kNumberProperty, &w->lineDistance), 0.0f);
    if (hasPart(reader, Property::at(kTextProperty, heightPlus.characters))) readProperty(reader, "HeightPlus", Property::at(kNumberProperty, &w->highlightHeight), 0.0f);
    if (hasPart(reader, Property::at(kTextProperty, items.characters))) {
        callVirtual(reader, 1, {kTextProperty, items.characters});
        for (s32 i = 1; hasPart(reader, i); ++i) {                        // numbered from 1
            OwnedString name;
            callVirtual(reader, 4, {kWholeProperty, i, kTextProperty, &name});
            w->names.append(name);
        }
        callVirtual(reader, 2);
    }
    for (s32 i = 0; i < w->names.size(); ++i) call(exe::fn::guiListbox::insertRow, w, {call<Widget*>(exe::fn::widget::findChild, w, {&w->names[i], 1}), 0, 0});
    callVirtual(w, kRedrawRows, {1});
}
void writeList(const ListBox* w, void* writer) {
    call(exe::fn::menu::writeWidget, w, {writer});
    writeProperty(writer, "DontMoveTheItems", {kYesNoProperty, w->keepsRows}, no());
    writeProperty(writer, "AutoControl", {kYesNoProperty, w->staysActive}, no());
    writeProperty(writer, "CenterVertical", {kYesNoProperty, w->centresRows}, no());
    writeProperty(writer, "LineDistance", w->lineDistance, 0.0f);
    writeProperty(writer, "HeightPlus", w->highlightHeight, 0.0f);
    if (w->names.isEmpty()) return;
    const Text items("Items");
    callVirtual(writer, 1, {kTextProperty, items.characters});
    for (s32 i = 0; i < w->names.size(); ++i) {
        const String& name = w->names[i];
        callVirtual(writer, 3, {kWholeProperty, i + 1, kTextProperty, name.characters ? name.characters.address : exe::var::strings::empty});
    }
    callVirtual(writer, 2);
}

// ---- a copy knows the same rows and the same listener. Its chosen row still points into the list it was made from: the maker chooses anew
ListBox* constructCopy(ListBox* w, const ListBox* from) {
    call(exe::fn::menu::copyWidget, w, {from});
    w->table = exe::vtable::MenuList;
    w->rowsPassed = from->rowsPassed;
    w->highlightPlace = from->highlightPlace;
    call(exe::fn::hud::STL_WidgetList_CopyConstruct_00aa57c0, &w->rows, {&from->rows});
    w->chosenIn = from->chosenIn;
    w->chosen = from->chosen;
    w->announced = from->announced;
    w->rowListener = from->rowListener;
    w->highlightNumber = from->highlightNumber;
    w->keepsRows = from->keepsRows;
    w->centresRows = from->centresRows;
    w->staysActive = from->staysActive;
    w->isHorizontal = from->isHorizontal;
    w->hasOwnHighlight = from->hasOwnHighlight;
    w->choosesAnyRow = from->choosesAnyRow;
    w->rowWidth = from->rowWidth;
    w->highlightHeight = from->highlightHeight;
    w->highlightOffset = from->highlightOffset;
    w->pointerNeedsActiveRow = from->pointerNeedsActiveRow;
    w->lineDistance = from->lineDistance;
    w->needsButtonDown = from->needsButtonDown;
    w->tellsSecondButton = from->tellsSecondButton;
    w->inputFilter = from->inputFilter;
    w->hasPages = from->hasPages;
    w->runsRound = from->runsRound;
    w->takesPointer = from->takesPointer;
    call(exe::fn::hud::STL_WidgetList_CopyConstruct_00aa57c0, &w->allRows, {&from->allRows});
    w->rowsOfPage = from->rowsOfPage;
    w->backArrow = from->backArrow;
    w->onArrow = from->onArrow;
    w->firstOfPage = from->firstOfPage;
    w->arrowWait = from->arrowWait;
    call(exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, &w->names, {&from->names});
    return w;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::guiListbox::applyRowState, showRowAs),
    MENU_ROW(exe::fn::guiListbox::layoutItem, makeRowAsWide),
    MENU_ROW(exe::fn::render::BSP_GuiListbox_ResetHighlight, makeRowsAsWide),
    MENU_ROW(exe::fn::menu::GuiListbox_LayoutRows, placeRows),
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_ScrollToItem, openGap),
    MENU_ROW(exe::fn::guiListbox::insertRow, insertRow),
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_ClearRows, deleteRows),
    MENU_ROW(exe::fn::hud::BSP_GuiListbox_RebuildPage, rebuildPage),
    MENU_ROW(exe::fn::menu::GuiListbox_ReadProperties, readList),
    MENU_ROW(exe::fn::menu::GuiListbox_DescribeProperties, writeList),
    MENU_ROW(exe::fn::menu::GuiListbox_CopyConstruct, constructCopy),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00A9BA90 = game::entryOf<x32::CC_THISCALL, &::menu::showRowAs>(); extern "C" void k3_00A9BA90(x32::Cpu& c) { k3a_00A9BA90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9BB70 = game::entryOf<x32::CC_THISCALL, &::menu::makeRowAsWide>(); extern "C" void k3_00A9BB70(x32::Cpu& c) { k3a_00A9BB70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9CF30 = game::entryOf<x32::CC_THISCALL, &::menu::makeRowsAsWide>(); extern "C" void k3_00A9CF30(x32::Cpu& c) { k3a_00A9CF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D360 = game::entryOf<x32::CC_THISCALL, &::menu::openGap>(); extern "C" void k3_00A9D360(x32::Cpu& c) { k3a_00A9D360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D750 = game::entryOf<x32::CC_THISCALL, &::menu::insertRow>(); extern "C" void k3_00A9D750(x32::Cpu& c) { k3a_00A9D750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9BEC0 = game::entryOf<x32::CC_THISCALL, &::menu::deleteRows>(); extern "C" void k3_00A9BEC0(x32::Cpu& c) { k3a_00A9BEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D870 = game::entryOf<x32::CC_THISCALL, &::menu::rebuildPage>(); extern "C" void k3_00A9D870(x32::Cpu& c) { k3a_00A9D870(c); }   // K3 direct target
