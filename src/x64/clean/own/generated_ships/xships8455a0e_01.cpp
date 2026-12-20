// xships8455a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships8455a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships8455a0e {
namespace {
// 8455A0
void Shipyard_ClearObservedUnitRecords(Shipyard* self, s32 arg1) {
    auto* child_4 = self->field_770.field_4.get();
    auto* object = &self->field_770;
    bool leave = false;
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) {
            leave = true;
            break;
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        if (child_4->field_C == arg1) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 16);
    }
    Object_3* object2{};
    Object_5* child_42{};
    if (!leave) {
        child_4->field_C = 0;
        child_42 = self->field_780.field_4.get();
        object2 = &self->field_780;
    }
    else {
        child_42 = self->field_780.field_4.get();
        object2 = &self->field_780;
    }
    checked::checkIteratorRange(addressOf(child_42), at<u32>(object2, 8));
    for (;;) {
        auto* child_82 = object2->field_8.get();
        checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_82));
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_42 == child_82) return;
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
        if (child_42->field_30 == arg1) break;
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
        child_42 = advance(child_42, 76);
    }
    child_42->field_4 = 0;
    child_42->field_8 = 0;
    child_42->field_30 = 0;
}

// 8457E0
void Shipyard_ConsumeStock(Shipyard* self, s32 arg1, s32 arg2) {
    auto* child_4 = self->field_770.field_4.get();
    auto* object = &self->field_770;
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        if (child_4->field_4->field_70 == arg1) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 32);
    }
    const s32 value_8 = child_4->field_8;
    if (value_8 > arg2) {
        child_4->field_8 = value_8 - arg2;
        return;
    }
    child_4->field_8 = 0;
}

// 8459C0
s32 function_8459C0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNShipyardHangars(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Shipyard_ClearObservedUnitRecords), "auto_ships", "Shipyard_ClearObservedUnitRecords", GAME_MEMBER(Shipyard_ClearObservedUnitRecords)},
    {EXE_ROW(fn::shipyard::consumeStock), "auto_ships", "Shipyard_ConsumeStock", GAME_MEMBER(Shipyard_ConsumeStock)},
    {EXE_ROW(fn::ships::fn_8459C0), "auto_ships", "function_8459C0", GAME_MEMBER(function_8459C0)},
};
extern "C" const x32::Fn k3a_008459C0 = GAME_MEMBER(function_8459C0); extern "C" void k3_008459C0(x32::Cpu& c) { k3a_008459C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
