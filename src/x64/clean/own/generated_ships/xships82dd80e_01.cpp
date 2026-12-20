// xships82dd80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82dd80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82dd80e {
namespace {
// 82DD80
Object_2* function_82DD80(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_82CDE0(arg5, self->field_8, arg3);
        exe::function_82C830(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 82DDE0
s32 function_82DDE0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNVector(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 82E1F0
ShipIdleRecord* ShipIdleRecord_Construct(ShipIdleRecord* self) {
    auto* result = exe::function_4858D0();
    self->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    auto* object = &self->field_C;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_44 = object->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_82DD80), "auto_ships", "function_82DD80", GAME_MEMBER(function_82DD80)},
    {EXE_ROW(fn::ships::fn_82DDE0), "auto_ships", "function_82DDE0", GAME_MEMBER(function_82DDE0)},
    {EXE_ROW(fn::ships::BSP_ShipIdleRecord_Construct), "auto_ships", "ShipIdleRecord_Construct", GAME_MEMBER(ShipIdleRecord_Construct)},
};
extern "C" const x32::Fn k3a_0082DD80 = GAME_MEMBER(function_82DD80); extern "C" void k3_0082DD80(x32::Cpu& c) { k3a_0082DD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082DDE0 = GAME_MEMBER(function_82DDE0); extern "C" void k3_0082DDE0(x32::Cpu& c) { k3a_0082DDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E1F0 = GAME_MEMBER(ShipIdleRecord_Construct); extern "C" void k3_0082E1F0(x32::Cpu& c) { k3a_0082E1F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
