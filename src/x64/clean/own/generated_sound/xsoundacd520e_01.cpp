// xsoundacd520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundacd520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsoundacd520e {
namespace {
// ACD520
void GuiSoundPool_FreeThunk(GuiSoundPool* self) {
    exe::GuiSoundPool_Free(game::exe::var::data::data_F8C0EC, self);
}

// ACD7F0
s32 GuiSound_AllocatePoolBlock() {
    return exe::GuiSoundPool_Allocate(game::exe::var::data::data_F8C0EC);
}

// ACD800
s32 GuiSound_DescribeProperties(GuiSound* self, Object_3* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_4 local{};
    local.field_0 = 0;
    s32 value_FC = self->field_FC;
    if (value_FC == 0) value_FC = game::exe::var::data::data_F8C134;
    local.field_4 = value_FC;
    callVirtual(object, 3, {0, kText_SoundEfx, local.field_0, local.field_4});
    local.field_0 = 0;
    s32 value_104 = self->field_104;
    if (value_104 == 0) value_104 = game::exe::var::data::data_F8C134;
    local.field_4 = value_104;
    return callVirtual<s32>(object, 3, {0, kText_Category, local.field_0, local.field_4});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::GuiSoundPool_FreeThunk), "auto_sound", "GuiSoundPool_FreeThunk", GAME_MEMBER(GuiSoundPool_FreeThunk)},
    {EXE_ROW(fn::hud::BSP_GuiSound_AllocatePoolBlock), "auto_sound", "GuiSound_AllocatePoolBlock", GAME_STDCALL(GuiSound_AllocatePoolBlock)},
    {EXE_ROW(fn::sound::GuiSound_DescribeProperties), "auto_sound", "GuiSound_DescribeProperties", GAME_MEMBER(GuiSound_DescribeProperties)},
};
extern "C" const x32::Fn k3a_00ACD7F0 = GAME_STDCALL(GuiSound_AllocatePoolBlock); extern "C" void k3_00ACD7F0(x32::Cpu& c) { k3a_00ACD7F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
