// xcontainers774dc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers774dc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout774dc0e {
namespace {
// 7750E0
Object_11* NativeStringList_CopyConstruct(Object_11* self, Object_12* object) {
    auto* result = exe::function_76E990();
    self->field_4.address = addressOf(result);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_7745A0(self, self, *result, object, *child_4, object, child_4, object);
    return self;
}

// 776540
void NestedStringList_Clear(Object_28* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            auto* object = &child_0->field_8;
            exe::function_774050(object);
            exe::free(object->field_4);
            object->field_4 = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 7767F0
Object_31* NestedStringList_AllocateNode(s32 arg1, s32 arg2, Object_12* object) {
    auto* allocate2 = as<Object_31>(allocate(20u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) exe::function_7750E0(object2, object);
    return allocate2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_7750E0), "auto_shared_containers", "NativeStringList_CopyConstruct", GAME_MEMBER(NativeStringList_CopyConstruct)},
    {EXE_ROW(fn::network::fn_776540), "auto_shared_containers", "NestedStringList_Clear", GAME_MEMBER(NestedStringList_Clear)},
    {EXE_ROW(fn::network::fn_7767F0), "auto_shared_containers", "NestedStringList_AllocateNode", GAME_STDCALL(NestedStringList_AllocateNode)},
};
extern "C" const x32::Fn k3a_007750E0 = GAME_MEMBER(NativeStringList_CopyConstruct); extern "C" void k3_007750E0(x32::Cpu& c) { k3a_007750E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
