// xsoundbd0600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundbd0600e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsoundbd0600e {
namespace {
// BD0600
void PointerVector_Reserve(PointerVector* self, PointerVector* pointerVector) {
    if (pointerVector > pointer<PointerVector>(0x3FFFFFFF)) exe::STL_xlen_throw();
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (value >= addressOf(pointerVector)) return;
    const s32 allocateSlots = exe::PointerVector_AllocateSlots(pointerVector);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    const s32 value2 = value_8 - value_42 >> 2;
    if (value2 != 0) {
        const s32 value3 = value2 * 4;
        exe::memmove_s(allocateSlots, value3, value_42, value3);
    }
    const s32 value_43 = self->field_4;
    const s32 value4 = value_43 != 0 ? self->field_8 - value_43 >> 2 : 0;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = allocateSlots;
    self->field_C = allocateSlots + s32(addressOf(pointerVector)) * 4;
    self->field_8 = allocateSlots + value4 * 4;
}

// BD0960
SingletonLifetime* SingletonLifetime_Construct(SingletonLifetime* self) {
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    exe::PointerVector_Reserve(self, 256);
    self->field_10 = exe::CriticalSection_Create();
    return self;
}

// BD0D70
// to polish: 4 places without a name
void SingletonLifetime_MoveObjectAfter(SingletonLifetime* self, Object_3* object, Object_3* object2) {
    Object_5& local2 = argumentObject<Object_5>(1);
    auto* child_4 = self->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), self->field_8.address);
    auto* child_0 = local2.field_0.get();
    for (;;) {
        auto* child_8 = self->field_8.get();
        checked::checkIteratorRange(self->field_4.address, addressOf(child_8));
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(self) != 0);
        checked::checkIterator(addressOf(child_4) < self->field_8.address);
        if (child_4->field_0.get() == child_0) break;
        checked::checkIterator(addressOf(child_4) < self->field_8.address);
        child_4 = advance(child_4, 4);
    }
    checked::checkIterator(addressOf(self) != 0);
    checked::checkIterator(addressOf(child_4) < self->field_8.address);
    local2.field_0.address = child_4->field_0.address;
    auto* object3 = advance(child_4, 4);
    const s32 value = s32(self->field_8.address - addressOf(object3)) >> 2;
    if (value > 0) {
        const s32 value2 = value * 4;
        exe::memmove_s(child_4, value2, object3, value2);
    }
    self->field_8.address = addressOf(advance(self->field_8.get(), -4));
    checked::checkIteratorRange(self->field_4.address, self->field_8.address);
    auto* child_42 = self->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), self->field_8.address);
    auto* child_43 = local2.field_4.get();
    for (;;) {
        auto* child_82 = self->field_8.get();
        checked::checkIteratorRange(self->field_4.address, addressOf(child_82));
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_42 == child_82) break;
        checked::checkIterator(addressOf(self) != 0);
        checked::checkIterator(addressOf(child_42) < self->field_8.address);
        if (child_42->field_0.get() == child_43) break;
        checked::checkIterator(addressOf(child_42) < self->field_8.address);
        child_42 = advance(child_42, 4);
    }
    auto* child_83 = self->field_8.get();
    local2.field_4.address = addressOf(child_83);
    checked::checkIteratorRange(self->field_4.address, addressOf(child_83));
    Object_4 local{};
    local.field_4.address = addressOf(child_42);
    checked::checkIterator(addressOf(self) != 0);
    auto* object4 = advance(child_42, 4);
    checked::checkIteratorPoint(self, addressOf(object4));
    checked::checkIterator(addressOf(self) == addressOf(self));
    if (object4 != local2.field_4.get()) {
        local.field_4.address = addressOf(child_42);
        checked::checkIteratorPoint(self, addressOf(object4));
        exe::PointerVector_InsertOneChecked(self, &local, self, object4, &local2);
        return;
    }
    auto* child_44 = self->field_4.get();
    const u32 value3 = child_44 ? u32(s32(self->field_8.address - addressOf(child_44)) >> 2) : 0u;
    if (!child_44 || value3 >= u32(self->field_C - s32(addressOf(child_44)) >> 2)) {
        auto* child_84 = self->field_8.get();
        checked::checkIteratorRange(addressOf(child_44), addressOf(child_84));
        exe::PointerVector_InsertOneChecked(self, &local, self, child_84, &local2);
        return;
    }
    auto* child_85 = self->field_8.get();
    child_85->field_0.address = local2.field_0.address;
    self->field_8.address = addressOf(advance(child_85, 4));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PointerVector_Reserve), "auto_sound", "PointerVector_Reserve", GAME_MEMBER(PointerVector_Reserve)},
    {EXE_ROW(fn::sound::SingletonLifetime_Construct), "auto_sound", "SingletonLifetime_Construct", GAME_MEMBER(SingletonLifetime_Construct)},
    {EXE_ROW(fn::app::BSP_SingletonLifetime_MoveObjectAfter), "auto_sound", "SingletonLifetime_MoveObjectAfter", GAME_MEMBER(SingletonLifetime_MoveObjectAfter)},
};
extern "C" const x32::Fn k3a_00BD0600 = GAME_MEMBER(PointerVector_Reserve); extern "C" void k3_00BD0600(x32::Cpu& c) { k3a_00BD0600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD0D70 = GAME_MEMBER(SingletonLifetime_MoveObjectAfter); extern "C" void k3_00BD0D70(x32::Cpu& c) { k3a_00BD0D70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
