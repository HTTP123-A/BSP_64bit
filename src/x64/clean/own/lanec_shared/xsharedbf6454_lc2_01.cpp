// xsharedbf6454_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbf6454_lc2_calls.h"

namespace game::xsharedbf6454_lc2 {
namespace {
// BF6454
void AllocatorExceptionBase_Cleanup(AllocatorExceptionBase* self) {
    self->field_0 = kTable_exception_std;
    if (self->field_8 != 0) release(pointer<void>(self->field_4));
}

x32::Rep rows[] = {
    {0xBF6454, "lanec_shared", "AllocatorExceptionBase_Cleanup", GAME_MEMBER(AllocatorExceptionBase_Cleanup)},
};
const bool installed = install(rows);
}  // namespace
}
