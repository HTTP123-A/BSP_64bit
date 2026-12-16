// xweapons729600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons729600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons729600e {
namespace {
// 729600
void GunShotDecision_Destruct(GunShotDecision* self) {
    self->field_0 = kTable_GunShotDecision;
    auto* child_8 = self->field_8.get();
    if (child_8) {
        callVirtual(child_8, 0, {1});
        self->field_8.address = 0;
    }
    const s32 value_C = self->field_C;
    if (value_C != 0) exe::free(value_C);
}

// 72A3B0
// to polish: 11 places without a name
void NativeVector14_Reserve(GunBarrelTable* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    auto* object = as<Object_5>(advance(new_, 8));
    const s32 value = -8 - s32(addressOf(new_));
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 20) != pointer<Object_5>(0x8)) {
            auto* object2 = as<Object_6>(advance(self->field_0.get(), i * 20 + value + s32(addressOf(object))));
            at<s32>(object, i * 20 + -8) = kTable_GunBarrelTable;
            at<u16>(object, i * 20 + -4) = object2->field_4;
            at<s32>(object, i * 20) = object2->field_8;
            at<s32>(object, i * 20 + 4) = object2->field_C;
            at<s32>(object, i * 20 + 8) = object2->field_10;
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        call(u32(at<s32>(pointer<u8>(at<s32>(child_0, j * 20)), 0)), advance(child_0, j * 20), {0});
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 72AC70
GunBarrelTable* function_72AC70(GunBarrelTable* self, u32 arg1) {
    self->field_0.address = addressOf(pointer<Object_4>(kTable_GunBarrelTable));
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        exe::free(value_C);
        self->field_C = 0;
    }
    const s32 value_10 = self->field_10;
    if (value_10 != 0) {
        exe::free(value_10);
        self->field_10 = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunShotDecision_Destruct), "auto_weapons", "GunShotDecision_Destruct", GAME_MEMBER(GunShotDecision_Destruct)},
    {EXE_ROW(fn::other::BSP_NativeVector14_Reserve_0072a3b0), "auto_weapons", "NativeVector14_Reserve", GAME_MEMBER(NativeVector14_Reserve)},
    {EXE_ROW(fn::weapons::function_72AC70), "auto_weapons", "function_72AC70", GAME_MEMBER(function_72AC70)},
};
extern "C" const x32::Fn k3a_00729600 = GAME_MEMBER(GunShotDecision_Destruct); extern "C" void k3_00729600(x32::Cpu& c) { k3a_00729600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072A3B0 = GAME_MEMBER(NativeVector14_Reserve); extern "C" void k3_0072A3B0(x32::Cpu& c) { k3a_0072A3B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
