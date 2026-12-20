// xships484f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships484f10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships484f10e {
namespace {
// 484F10
Object_2* function_484F10(Object_1* self, Object_2* object, s32 arg2, Object_3* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 488E30
Object_5* function_488E30(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_5>(allocate(72u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* record18 = &allocate2->field_8;
    if (record18) exe::Record18_Copy(record18, arg3);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_484F10), "auto_ships", "function_484F10", GAME_MEMBER(function_484F10)},
    {EXE_ROW(fn::ships::fn_488E30), "auto_ships", "function_488E30", GAME_STDCALL(function_488E30)},
};
extern "C" const x32::Fn k3a_00484F10 = GAME_MEMBER(function_484F10); extern "C" void k3_00484F10(x32::Cpu& c) { k3a_00484F10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
