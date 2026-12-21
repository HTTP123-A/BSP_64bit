// xcontainers7ef490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers7ef490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout7ef490e {
namespace {
// 7FBA30
void ByteListRecord_Assign(ByteListRecord* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    self->field_20 = arg1;
    self->field_24 = arg2;
    self->field_28 = arg3;
    auto* child_4 = self->field_14.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_14;
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    object->field_8 = 0;
    if (child_0 != object->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == object->field_4.get()) break;
            child_0 = child_02;
        }
    }
    if (arg5 > 0) {
        s32 value = arg5;
        for (;;) {
            auto* child_43 = object->field_4.get();
            auto* result = exe::AllocateNativeFileblockGateNode(child_43, child_43->field_4, arg4);
            exe::STL_list_GrowSizeChecked(object, 1);
            child_43->field_4.address = addressOf(result);
            ++arg4;
            const s32 value2 = value - 1;
            result->field_4->field_0.address = addressOf(result);
            if (value == 1) break;
            value = value2;
        }
    }
    self->field_2C = arg5;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ByteListRecord_Assign), "auto_shared_containers", "ByteListRecord_Assign", GAME_MEMBER(ByteListRecord_Assign)},
};
extern "C" const x32::Fn k3a_007FBA30 = GAME_MEMBER(ByteListRecord_Assign); extern "C" void k3_007FBA30(x32::Cpu& c) { k3a_007FBA30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
