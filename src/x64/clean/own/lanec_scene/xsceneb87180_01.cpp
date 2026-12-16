// xsceneb87180_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb87180_calls.h"

namespace game::xsceneb87180 {
namespace {
// B87180
PlainNodeFactory* PlainNodeFactory_ScalarDelete(PlainNodeFactory* self, u32 arg1) {
    self->field_0 = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B871B0
ModelFactory* ModelFactory_ScalarDelete(ModelFactory* self, u32 arg1) {
    self->field_0 = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PlainNodeFactory_ScalarDelete), "lanec_scene", "PlainNodeFactory_ScalarDelete", GAME_MEMBER(PlainNodeFactory_ScalarDelete)},
    {EXE_ROW(fn::scene::ModelFactory_ScalarDelete), "lanec_scene", "ModelFactory_ScalarDelete", GAME_MEMBER(ModelFactory_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
