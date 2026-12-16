// xsounda78150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda78150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda78150e {
namespace {
// A78150
StreamedDialogLogicalProfileA* StreamedDialogLogicalProfileA_Construct(StreamedDialogLogicalProfileA* self, s32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 1.0f;
    self->field_28 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 1.0f;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_4D = 0;
    self->field_4E = 0;
    self->field_50 = arg1;
    self->field_54 = 1.0f;
    self->field_0 = kTable_StreamedDialogLogicalProfileA;
    self->field_58 = 1;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogLogicalProfileA_Construct), "auto_sound", "StreamedDialogLogicalProfileA_Construct", GAME_MEMBER(StreamedDialogLogicalProfileA_Construct)},
};
extern "C" const x32::Fn k3a_00A78150 = GAME_MEMBER(StreamedDialogLogicalProfileA_Construct); extern "C" void k3_00A78150(x32::Cpu& c) { k3a_00A78150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
