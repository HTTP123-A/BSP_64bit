// xships82e5a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82e5a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82e5a0e {
namespace {
// 82E5A0
ShipIdleRecord* ShipIdleRecord_CopyConstruct(ShipIdleRecord* self, Object_2* object) {
    exe::STL_Tree_CopyConstruct(self, object);
    exe::STL_Tree_CopyConstruct_49DEC0(&self->field_C, advance(object, 12));
    self->field_18 = object->field_18;
    return self;
}

// 82E990
void function_82E990(Object_3* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_5& local2 = argumentObject<Object_5>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, at<u32>(self, 8));
                const s32 value2 = s32(u32(value_42) + arg1 * 16);
                Object_4 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value2);
                exe::function_82DD80(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_Vector_InsertN(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipIdleRecord_CopyConstruct), "auto_ships", "ShipIdleRecord_CopyConstruct", GAME_MEMBER(ShipIdleRecord_CopyConstruct)},
    {EXE_ROW(fn::ships::fn_82E990), "auto_ships", "function_82E990", GAME_MEMBER(function_82E990)},
};
extern "C" const x32::Fn k3a_0082E5A0 = GAME_MEMBER(ShipIdleRecord_CopyConstruct); extern "C" void k3_0082E5A0(x32::Cpu& c) { k3a_0082E5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E990 = GAME_MEMBER(function_82E990); extern "C" void k3_0082E990(x32::Cpu& c) { k3a_0082E990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
