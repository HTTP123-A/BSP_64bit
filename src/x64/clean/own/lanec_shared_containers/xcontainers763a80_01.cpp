// xcontainers763a80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers763a80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout763a80 {
namespace {
// 764C20
void STL_UninitFillN8(Object_8* self, s32 i, Object_9* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 7653F0
// to polish: 4 places without a name
void STL_CopyBackward8(Object_10* object, Object_10* object2, s32 arg3) {
    if (object != object2) {
        Object_11* object3 = pointer<Object_11>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 766790
// to polish: 2 places without a name
Object_13* PairVector_EraseRange(Object_12* self, Object_13* object, s32 arg2, Object_14* object2, s32 arg4, Object_14* object3) {
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = object2 + (s32(addressOf(child_8) - addressOf(object3)) >> 3);
        Object_15* object5 = pointer<Object_15>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; ++object3) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3)) + 4) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::STL_UninitFillN8), "lanec_shared_containers", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {EXE_ROW(fn::network::STL_CopyBackward8), "lanec_shared_containers", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::network::fn_766790), "lanec_shared_containers", "PairVector_EraseRange", GAME_MEMBER(PairVector_EraseRange)},
};
extern "C" const x32::Fn k3a_00766790 = GAME_MEMBER(PairVector_EraseRange); extern "C" void k3_00766790(x32::Cpu& c) { k3a_00766790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
