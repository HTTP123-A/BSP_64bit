// xscenebf632f_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf632f_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebf632f_lc2 {
namespace {
// BF632F
AllocatorExceptionBase* AllocatorExceptionBase_DefaultConstruct(AllocatorExceptionBase* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_exception_std;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AllocatorExceptionBase_DefaultConstruct), "lanec_scene", "AllocatorExceptionBase_DefaultConstruct", GAME_MEMBER(AllocatorExceptionBase_DefaultConstruct)},
};
extern "C" const x32::Fn k3a_00BF632F = GAME_MEMBER(AllocatorExceptionBase_DefaultConstruct); extern "C" void k3_00BF632F(x32::Cpu& c) { k3a_00BF632F(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
