// xcontainers75b200_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers75b200_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout75b200 {
namespace {
// 75B830
Object_5* STL_UninitCopy8(Object_4* self, Object_4* object, Object_5* object2, u32, u32, u32) {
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
    {EXE_ROW(fn::network::STL_UninitCopy8), "lanec_shared_containers", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
};
const bool installed = install(rows);
}  // namespace
}
