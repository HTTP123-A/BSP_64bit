// listbox.cpp - lists of rows: which row is chosen, which can be chosen, showing and moving rows. A row is a widget; its userData says what it stands for.
#include "list_parts.h"
#include "own/input/device_owner/state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_listbox";
Rows::Node* nodeAt(ListBox* w, s32 index) {                               // head = there is no such row
    Rows::Node* node = w->rows.head->next.get();
    for (; node != w->rows.head.get() && index != 0; --index) node = node->next.get();
    return node;
}
Widget* rowInUse(const ListBox* w) { return chosenRow(w); }
s32 chosenData(const ListBox* w) { const Widget* row = chosenRow(w); return row ? static_cast<s32>(row->userData) : -1; }
s32 chosenIndex(const ListBox* w) {
    s32 index = 0;
    for (const Rows::Node* node = w->rows.head->next.get(); node != w->rows.head.get(); node = node->next.get(), ++index) if (node == w->chosen.get()) return index;
    return -1;
}
bool hasUsableRow(const ListBox* w) {
    for (const Ref<Widget>& row : w->rows) if (!row->isDisabled) return true;
    return false;
}
void chooseRow(ListBox* w, Widget* row) {
    if (!row) return;
    if (!row->isDisabled)
        for (Rows::Node* node = w->rows.head->next.get(); node != w->rows.head.get(); node = node->next.get())
            if (node->value.get() == row) { choose(w, node); break; }
    redrawRows(w);
}
void chooseIndex(ListBox* w, s32 index) {                                 // nothing, when that row cannot be chosen
    chooseNone(w);
    Rows::Node* node = nodeAt(w, index);
    if (node != w->rows.head.get() && !node->value->isDisabled) choose(w, node);
    redrawRows(w);
}
void chooseSilently(ListBox* w, s32 index) {                              // without telling the listener
    const Ref<void> listener = w->rowListener;
    w->rowListener.address = 0;
    call(exe::fn::listbox::selectRow, w, {index});
    w->rowListener = listener;
}
void enableRow(ListBox* w, s32 index, bool on) {
    Rows::Node* node = nodeAt(w, index);
    if (node != w->rows.head.get()) node->value->isDisabled = !on;
}
void addRow(ListBox* w, Widget* row, u32 data, u32 a, u32 b) { row->userData = data; callVia<u32>(k3_00A9D750, ::game::exe::fn::guiListbox::insertRow, w, {row, a, b}); }
void moveUp(ListBox* w, s32 count) {                                      // the last rows go down by half their height each
    Rows::Node* node = w->rows.head.get();
    for (; count > 0; --count) {
        node = node->previous.get();
        Widget* row = node->value.get();
        row->position.y = static_cast<float>(static_cast<double>(row->size.y) * 0.5 + row->position.y);
        recompose(row);
    }
}
void loaded(ListBox* w) {
    widgetLoaded(w);
    callVirtual(w, 31);                                                   // places the rows
    if (w->rows.count != 0) choose(w, w->rows.head->next.get());
    redrawRows(w);
}
void setRowListener(ListBox* w, u32 listener) { w->rowListener.address = listener; }
void setInputFilter(ListBox* w, u32 filter) { w->inputFilter = filter; }
void setFlags(ListBox* w, u8 keepsRows, u8 centresRows, u8 staysActive) { w->keepsRows = keepsRows; w->centresRows = centresRows; w->staysActive = staysActive; }
void clearChoice(ListBox* w) { chooseNone(w); setActive(w, false); }
void useOnly(ListBox* w, ListBox* a, ListBox* b) {                        // one of three lists is used now
    if (a != w) clearChoice(a);
    if (b != w) clearChoice(b);
    setActive(w, true);
}
void setShare(ListBox* w, float width, bool layRows) {
    w->rowWidth = width;
    if (layRows) for (const Ref<Widget>& row : w->rows) callVia<u32>(k3_00A9BB70, ::game::exe::fn::guiListbox::layoutItem, w, {row, 1});
}
// in a list that is not in use all rows are drawn as out of use, but for the chosen one
void setListActive(ListBox* w, u32 on) {
    call(::game::exe::fn::guiWidget::setActive, w, {on});
    if (static_cast<u8>(on) || w->staysActive == static_cast<u8>(on)) return;
    for (Rows::Node* node = w->rows.head->next.get(); node != w->rows.head.get(); node = node->next.get())
        lookOfRow(w, node, node == w->chosen.get() ? RowLook::kChosen : RowLook::kOutOfUse);
}
void showList(ListBox* w, u32 on) {
    call(::game::exe::fn::guiWidget::setVisible, w, {on});
    if (w->highlightNumber != -1) callVirtual(highlightOf(w), 13, {on});
}
void applyState(void*, Widget* part, s32 state) {                         // how one part of a row looks
    if (kindOf(part) == kText) {
        if (field<s32>(part, 0xEC) == 1 && callVia<bool>(k3_00425850, ::game::exe::fn::nativeString::equalsCStringInsensitive, &field<String>(part, 0xF4), {Text("globals.live")})) setColour(part, {1, 1, 1, 1});
        else callVirtual(part, 32, {state});
    } else if (kindOf(part) == kIcon) setFrame(part, state);
}
void destroyList(ListBox* w) {
    w->table = ::game::exe::vtable::MenuList;
    w->names.destroy();
    call(::game::exe::fn::guiWidgetChildList::destroyStorage, &w->allRows);
    call(::game::exe::fn::guiWidgetChildList::destroyStorage, &w->rows);
    call(exe::fn::menu::destroyWidget, w);
}
Rows* rowsOf(ListBox* w) { return &w->rows; }
s32 deviceKeyPressed(const void* device, u32 key) { return input::historyOf(device).pressed(key); }   // asked by the list of the mouse, button 1

x32::Rep rows[] = {
    MENU_ROW(0xA9C920, chosenIndex),
    MENU_ROW(0xA9C990, chosenData),
    MENU_ROW(0xA9CA00, rowInUse),
    MENU_ROW(0xA9BA40, hasUsableRow),
    MENU_ROW(0xA9C740, chooseRow),
    MENU_ROW(0xA9C7C0, chooseIndex),
    MENU_ROW(0xA9C8F0, chooseSilently),
    MENU_ROW(0xA9C380, enableRow),
    MENU_ROW(0xA9DA30, addRow),
    MENU_ROW(0xA9CC50, moveUp),
    MENU_ROW(0xA9C050, loaded),
    MENU_ROW(0xA9AC40, setRowListener),
    MENU_ROW(0xA9AC70, setInputFilter),
    MENU_ROW(0xA9AC90, setFlags),
    MENU_ROW(0xA9AC50, rowsOf),
    MENU_ROW(0xA9CDC0, clearChoice),
    MENU_ROW2(0xA9CDF0, useOnly),
    MENU_ROW(0xA9CEB0, setShare),
    MENU_ROW(0xA9CD20, setListActive),
    MENU_ROW(0xA9CCE0, showList),
    MENU_ROW(0xA9B340, applyState),
    MENU_ROW(0xA9E130, destroyList),
    MENU_ROW(0x67C170, deviceKeyPressed),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00A9AC50 = &x32::FnT<decltype(&::menu::rowsOf)>::adapt<x32::CC_THISCALL, &::menu::rowsOf>; extern "C" void k3_00A9AC50(x32::Cpu& c) { k3a_00A9AC50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9AC90 = &x32::FnT<decltype(&::menu::setFlags)>::adapt<x32::CC_THISCALL, &::menu::setFlags>; extern "C" void k3_00A9AC90(x32::Cpu& c) { k3a_00A9AC90(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9B340 = &x32::FnT<decltype(&::menu::applyState)>::adapt<x32::CC_THISCALL, &::menu::applyState>; extern "C" void k3_00A9B340(x32::Cpu& c) { k3a_00A9B340(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C380 = &x32::FnT<decltype(&::menu::enableRow)>::adapt<x32::CC_THISCALL, &::menu::enableRow>; extern "C" void k3_00A9C380(x32::Cpu& c) { k3a_00A9C380(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C740 = &x32::FnT<decltype(&::menu::chooseRow)>::adapt<x32::CC_THISCALL, &::menu::chooseRow>; extern "C" void k3_00A9C740(x32::Cpu& c) { k3a_00A9C740(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C7C0 = &x32::FnT<decltype(&::menu::chooseIndex)>::adapt<x32::CC_THISCALL, &::menu::chooseIndex>; extern "C" void k3_00A9C7C0(x32::Cpu& c) { k3a_00A9C7C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C8F0 = &x32::FnT<decltype(&::menu::chooseSilently)>::adapt<x32::CC_THISCALL, &::menu::chooseSilently>; extern "C" void k3_00A9C8F0(x32::Cpu& c) { k3a_00A9C8F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C920 = &x32::FnT<decltype(&::menu::chosenIndex)>::adapt<x32::CC_THISCALL, &::menu::chosenIndex>; extern "C" void k3_00A9C920(x32::Cpu& c) { k3a_00A9C920(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9C990 = &x32::FnT<decltype(&::menu::chosenData)>::adapt<x32::CC_THISCALL, &::menu::chosenData>; extern "C" void k3_00A9C990(x32::Cpu& c) { k3a_00A9C990(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9CA00 = &x32::FnT<decltype(&::menu::rowInUse)>::adapt<x32::CC_THISCALL, &::menu::rowInUse>; extern "C" void k3_00A9CA00(x32::Cpu& c) { k3a_00A9CA00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9CC50 = &x32::FnT<decltype(&::menu::moveUp)>::adapt<x32::CC_THISCALL, &::menu::moveUp>; extern "C" void k3_00A9CC50(x32::Cpu& c) { k3a_00A9CC50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9CDC0 = &x32::FnT<decltype(&::menu::clearChoice)>::adapt<x32::CC_THISCALL, &::menu::clearChoice>; extern "C" void k3_00A9CDC0(x32::Cpu& c) { k3a_00A9CDC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9CDF0 = &x32::FnT<decltype(&::menu::useOnly)>::adapt<x32::CC_FASTCALL, &::menu::useOnly>; extern "C" void k3_00A9CDF0(x32::Cpu& c) { k3a_00A9CDF0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9CEB0 = &x32::FnT<decltype(&::menu::setShare)>::adapt<x32::CC_THISCALL, &::menu::setShare>; extern "C" void k3_00A9CEB0(x32::Cpu& c) { k3a_00A9CEB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9DA30 = &x32::FnT<decltype(&::menu::addRow)>::adapt<x32::CC_THISCALL, &::menu::addRow>; extern "C" void k3_00A9DA30(x32::Cpu& c) { k3a_00A9DA30(c); }   // K3 direct target (batch 6: adapter of this module)
