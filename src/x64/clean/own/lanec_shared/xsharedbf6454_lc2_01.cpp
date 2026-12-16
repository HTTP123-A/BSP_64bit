// xsharedbf6454_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbf6454_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbf6454_lc2 {
namespace {
// BF6454
void AllocatorExceptionBase_Cleanup(AllocatorExceptionBase* self) {
    self->field_0 = kTable_exception_std;
    if (self->field_8 != 0) release(pointer<void>(self->field_4));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AllocatorExceptionBase_Cleanup), "lanec_shared", "AllocatorExceptionBase_Cleanup", GAME_MEMBER(AllocatorExceptionBase_Cleanup)},
};
extern "C" const x32::Fn k3a_00BF6454 = GAME_MEMBER(AllocatorExceptionBase_Cleanup); extern "C" void k3_00BF6454(x32::Cpu& c) { k3a_00BF6454(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
