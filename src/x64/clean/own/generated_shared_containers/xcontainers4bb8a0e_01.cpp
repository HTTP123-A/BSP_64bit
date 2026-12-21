// xcontainers4bb8a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcontainers4bb8a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4bb8a0e {
namespace {
// 4BCD20
s32 LocalisedEntryVector_ElementAddress(Object_4* self, s32 arg1) {
    checked::checkIndex<96>(self, u32(arg1));
    return s32(u32(self->field_4) + u32(arg1) * 96);
}

// 4C0FD0
void List_ClearNodes(Object_17* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free_BF65AC(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 4C3430
Object_20* TMPL_RefPtrRange_Copy(Ref<Object_19>* to, Ref<Object_19>* to2, Object_20* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4BCD20), "auto_shared_containers", "LocalisedEntryVector_ElementAddress", GAME_MEMBER(LocalisedEntryVector_ElementAddress)},
    {EXE_ROW(fn::network::fn_4C0FD0), "auto_shared_containers", "List_ClearNodes", GAME_MEMBER(List_ClearNodes)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Copy), "auto_shared_containers", "TMPL_RefPtrRange_Copy", GAME_CDECL(TMPL_RefPtrRange_Copy)},
};
extern "C" const x32::Fn k3a_004BCD20 = GAME_MEMBER(LocalisedEntryVector_ElementAddress); extern "C" void k3_004BCD20(x32::Cpu& c) { k3a_004BCD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0FD0 = GAME_MEMBER(List_ClearNodes); extern "C" void k3_004C0FD0(x32::Cpu& c) { k3a_004C0FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C3430 = GAME_CDECL(TMPL_RefPtrRange_Copy); extern "C" void k3_004C3430(x32::Cpu& c) { k3a_004C3430(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
