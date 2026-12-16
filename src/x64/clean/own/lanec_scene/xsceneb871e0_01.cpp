// xsceneb871e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb871e0_calls.h"

namespace game::xsceneb871e0 {
namespace {
// B871E0
GroupFactory* GroupFactory_ScalarDelete(GroupFactory* self, u32 arg1) {
    self->field_0 = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B876C0
Object_3* STL_PairRange_UninitializedCopy(Object_2* self, Object_2* object, Object_3* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::GroupFactory_ScalarDelete), "lanec_scene", "GroupFactory_ScalarDelete", GAME_MEMBER(GroupFactory_ScalarDelete)},
    {EXE_ROW(fn::scene::STL_PairRange_UninitializedCopy), "lanec_scene", "STL_PairRange_UninitializedCopy", GAME_REGISTERS(STL_PairRange_UninitializedCopy)},
};
const bool installed = install(rows);
}  // namespace
}
