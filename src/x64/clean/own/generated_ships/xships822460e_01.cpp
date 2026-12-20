// xships822460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships822460e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships822460e {
namespace {
// 822460
void function_822460(Object_1* self, u32 arg1, Object_2* object) {
    Ref<Object_2> local2{};
    local2.address = addressOf(object);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 2) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 2)) {
                checked::checkIteratorRange(self->field_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                Object_3 local{};
                local.field_4 = value_42;
                const s32 value2 = value_42 + s32(arg1 * 4);
                checked::checkIteratorPoint(self, value2);
                exe::function_81DB50(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 2;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_Vector_InsertN(self, self, value_82, s32(arg1) - value3, &local2);
    }
    auto* local22 = local2.get();
    if (local22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local22, 4)}) == 0) callVirtual(local22, 0);
}

// 829180
// to polish: 6 places without a name
void ShipIndexedPointArray_ReserveCapacity(ShipIndexedPointArray* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    const s32 new_ = exe::operator_new(capacity * 16);
    Object_5* object = pointer<Object_5>(new_ + 8);
    const s32 value = -8 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 16) != pointer<Object_5>(0x8)) {
            auto* object2 = as<Object_6>(advance(object, i * 16 + value + self->field_0));
            at<float>(object, i * 16 + -8) = object2->field_0;
            at<float>(object, i * 16 + -4) = object2->field_4;
            at<float>(object, i * 16) = object2->field_8;
            at<s32>(object, i * 16 + 4) = object2->field_C;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = capacity;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_822460), "auto_ships", "function_822460", GAME_MEMBER(function_822460)},
    {EXE_ROW(fn::ships::BSP_ShipIndexedPointArray_ReserveCapacity), "auto_ships", "ShipIndexedPointArray_ReserveCapacity", GAME_MEMBER(ShipIndexedPointArray_ReserveCapacity)},
};
extern "C" const x32::Fn k3a_00829180 = GAME_MEMBER(ShipIndexedPointArray_ReserveCapacity); extern "C" void k3_00829180(x32::Cpu& c) { k3a_00829180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00822460 = GAME_MEMBER(function_822460); extern "C" void k3_00822460(x32::Cpu& c) { k3a_00822460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
