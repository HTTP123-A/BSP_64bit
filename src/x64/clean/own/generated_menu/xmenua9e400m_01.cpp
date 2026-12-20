// xmenua9e400m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua9e400m_calls.h"

namespace game::xmenua9e400m {
namespace {
// The exe's checked iterators (_invalid_parameter_noinfo, 00BF6713): erase(begin(), end()) of a vector whose first is past its last stops the game
// before the erase frees anything (gate1095: A9E400 freed made-up blocks without it).
void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }
// A9E400
// to polish: 3 places without a name
s32 GuiListbox_ReadProperties(GuiListbox* self, Object_3* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    callVirtual(object, 3, {0, kText_DontMoveTheItems, 3, &self->field_11C, 3, 0});
    callVirtual(object, 3, {0, kText_AutoControl, 3, advance(&self->field_11C, 2), 3, 0});
    callVirtual(object, 3, {0, kText_NewHighlightIndex, 1, &self->field_118, 1, 1});
    callVirtual(object, 3, {0, kText_CenterVertical, 3, advance(&self->field_11C, 1), 3, 0});
    const s32 value_8 = self->field_16C.field_8;
    auto* object2 = &self->field_16C;
    const s32 value_4 = object2->field_4;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    if (u32(value_4) > u32(value_8)) checkedIteratorFailed();                      // A9E567 A9E578
    exe::STL_CheckedNativeStringVector_EraseRange(object2, advance(&string, 8), object2, value_4, object2, value_8);
    if (callVirtual<bool>(object, 5, {0, kText_LineDistance})) {
        callVirtual(object, 3, {0, kText_LineDistance, 2, &self->field_13C, 2, 0});
    }
    if (callVirtual<bool>(object, 5, {0, kText_HeightPlus})) callVirtual(object, 3, {0, kText_HeightPlus, 2, &self->field_128, 2, 0});
    if (callVirtual<bool>(object, 5, {0, kText_Items})) {
        callVirtual(object, 1, {0, kText_Items});
        for (s32 i = 1; callVirtual<bool>(object, 5, {1, i}); ++i) {
            string.length = 0;
            string.characters.address = 0;
            callVirtual(object, 4, {1, i, 0, &string});
            exe::STL_CheckedNativeStringVector_Append(object2, &string);
            string.destroy();
        }
        callVirtual(object, 2);
    }
    const s32 value_42 = object2->field_4;
    if (value_42 != 0 && object2->field_8 - value_42 >> 3 != 0) {
        u32 value = 0u;
        for (;;) {
            const s32 value_43 = object2->field_4;
            if (value_43 == 0 || value >= u32(object2->field_8 - value_43 >> 3)) break;
            exe::GuiListbox_InsertRow(self, exe::GuiWidget_FindChildByName(self, object2->field_4 + s32(value * 8), 1), 0, 0);
            ++value;
        }
    }
    return callVirtual<s32>(self, 32 /* RefreshSelection */, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiListbox_ReadProperties), "auto_menu", "GuiListbox_ReadProperties", GAME_MEMBER(GuiListbox_ReadProperties)},
};
const bool installed = install(rows);
}  // namespace
}
