// xmenuaa0020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaa0020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaa0020e {
namespace {
// AA0D30
void Localization_RegisterTableName(Localization* self, s32 arg1) {
    // Only the growing append constructs a checked end iterator.
    const u32 first = self->field_8;
    const u32 last = self->field_C;
    if (!first || u32(s32(last - first) >> 3) >= u32(s32(self->tableNamesLimit - first) >> 3))
        checked::checkIteratorRange(first, last);
    exe::STL_CheckedNativeStringVector_Append(&self->field_4, arg1);
}

// AA3C60
GuiButton* GuiButton_CopyConstruct(GuiButton* self, Object_28* object) {
    exe::GuiWidget_CopyConstruct(self, object);
    self->down = kTable_GuiButton;
    self->field_EC = object->field_EC;
    auto* string = &object->field_F4;
    auto* string2 = &self->labelName;
    self->field_F0 = object->field_F0;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::localization::registerTableName), "auto_menu", "Localization_RegisterTableName", GAME_MEMBER(Localization_RegisterTableName)},
    {EXE_ROW(fn::menu::GuiButton_CopyConstruct), "auto_menu", "GuiButton_CopyConstruct", GAME_MEMBER(GuiButton_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00AA0D30 = GAME_MEMBER(Localization_RegisterTableName); extern "C" void k3_00AA0D30(x32::Cpu& c) { k3a_00AA0D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
