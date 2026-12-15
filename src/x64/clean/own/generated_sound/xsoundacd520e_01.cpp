// xsoundacd520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundacd520e_calls.h"

namespace game::xsoundacd520e {
namespace {
// ACD520
void GuiSoundPool_FreeThunk(GuiSoundPool* self) {
    exe::GuiSoundPool_Free(0xF8C0ECu, self);
}

// ACD7F0
s32 GuiSound_AllocatePoolBlock() {
    return exe::GuiSoundPool_Allocate(0xF8C0ECu);
}

// ACD800
s32 GuiSound_DescribeProperties(GuiSound* self, Object_3* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_4 local{};
    local.field_0 = 0;
    s32 value_FC = self->field_FC;
    if (value_FC == 0) value_FC = 0xf8c134;
    local.field_4 = value_FC;
    callVirtual(object, 3, {0, kText_SoundEfx, local.field_0, local.field_4});
    local.field_0 = 0;
    s32 value_104 = self->field_104;
    if (value_104 == 0) value_104 = 0xf8c134;
    local.field_4 = value_104;
    return callVirtual<s32>(object, 3, {0, kText_Category, local.field_0, local.field_4});
}

x32::Rep rows[] = {
    {0xACD520, "auto_sound", "GuiSoundPool_FreeThunk", GAME_MEMBER(GuiSoundPool_FreeThunk)},
    {0xACD7F0, "auto_sound", "GuiSound_AllocatePoolBlock", GAME_STDCALL(GuiSound_AllocatePoolBlock)},
    {0xACD800, "auto_sound", "GuiSound_DescribeProperties", GAME_MEMBER(GuiSound_DescribeProperties)},
};
const bool installed = install(rows);
}  // namespace
}
