// xscenebf2c40_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf2c40_lc2_calls.h"

namespace game::xscenebf2c40_lc2 {
namespace {
// BF2C40
ErrorReporter* ErrorReporter_Construct(ErrorReporter* self) {
    auto* object = &self->field_C;
    self->field_0 = kTable_ErrorReporter;
    self->field_8 = 1;
    auto* allocateHeadNode = exe::ErrorContextMap_AllocateHeadNode();
    object->field_4.address = addressOf(allocateHeadNode);
    allocateHeadNode->field_1D = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ErrorReporter_Construct), "lanec_scene", "ErrorReporter_Construct", GAME_MEMBER(ErrorReporter_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
