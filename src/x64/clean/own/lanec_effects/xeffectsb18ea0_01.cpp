// xeffectsb18ea0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb18ea0_calls.h"

namespace game::xeffectsb18ea0 {
namespace {
// B18EA0
void function_B18EA0() {

}

// B199D0
void function_B199D0() {

}

// B199E0
TextureResourceBase* function_B199E0(TextureResourceBase* self, u32 arg1) {
    self->field_0 = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::function_B18EA0), "lanec_effects", "function_B18EA0", GAME_STDCALL(function_B18EA0)},
    {EXE_ROW(fn::effects::function_B199D0), "lanec_effects", "function_B199D0", GAME_STDCALL(function_B199D0)},
    {EXE_ROW(fn::effects::function_B199E0), "lanec_effects", "function_B199E0", GAME_MEMBER(function_B199E0)},
};
const bool installed = install(rows);
}  // namespace
}
