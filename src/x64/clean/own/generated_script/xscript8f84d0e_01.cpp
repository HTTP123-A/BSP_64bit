// xscript8f84d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8f84d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8f84d0e {
namespace {
// 8F84D0
SpawnRefFrame* SpawnRefFrame_ConstructFromMatrix(SpawnRefFrame* self, s32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_0 = kTable_SpawnRefFrame;
    exe::Matrix_Copy4x4X87(&self->field_18, arg1);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::spawnRefFrame::constructFromMatrix), "auto_script", "SpawnRefFrame_ConstructFromMatrix", GAME_MEMBER(SpawnRefFrame_ConstructFromMatrix)},
};
extern "C" const x32::Fn k3a_008F84D0 = GAME_MEMBER(SpawnRefFrame_ConstructFromMatrix); extern "C" void k3_008F84D0(x32::Cpu& c) { k3a_008F84D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
