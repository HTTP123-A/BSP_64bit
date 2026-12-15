// xscenebf632f_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf632f_lc2_calls.h"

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
    {0xBF632F, "lanec_scene", "AllocatorExceptionBase_DefaultConstruct", GAME_MEMBER(AllocatorExceptionBase_DefaultConstruct)},
};
const bool installed = install(rows);
}  // namespace
}
