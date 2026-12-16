// xoceanb96b60_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanb96b60_calls.h"

namespace game::xoceanb96b60 {
namespace {
// B96B60
void Pair8_FillN(Pair8* self, s32 i, Object_2* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// B96E50
void TaggedLeaf_NoOpPop04(u32) {

}

// B96E60
void ocean_default_slot4() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::Pair8_FillN), "lanec_ocean", "Pair8_FillN", GAME_REGISTERS(Pair8_FillN)},
    {EXE_ROW(fn::ocean::TaggedLeaf_NoOpPop04), "lanec_ocean", "TaggedLeaf_NoOpPop04", GAME_STDCALL(TaggedLeaf_NoOpPop04)},
    {EXE_ROW(fn::ocean::ocean_default_slot4), "lanec_ocean", "ocean_default_slot4", GAME_STDCALL(ocean_default_slot4)},
};
const bool installed = install(rows);
}  // namespace
}
