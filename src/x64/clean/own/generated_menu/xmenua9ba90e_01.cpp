// xmenua9ba90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenua9ba90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua9ba90e {
namespace {
// A9D6C0
Object_14* function_A9D6C0(GuiWidget* self, Object_14* object, s32 arg2, Object_11* object2, Object_15* object3) {
    auto* listAllocateNode = exe::GuiWidget_ListAllocateNode(object2, object2->field_4, object3);
    exe::STL_xlen_throw(self, 1);
    object2->field_4.address = addressOf(listAllocateNode);
    listAllocateNode->field_4->field_0.address = addressOf(listAllocateNode);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(arg2, 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = arg2;
    return object;
}

// A9D9D0
void PointerList_AssignRange(PointerList* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::STL_List_InsertRange(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_A9D6C0), "auto_menu", "function_A9D6C0", GAME_MEMBER(function_A9D6C0)},
    {EXE_ROW(fn::menu::PointerList_AssignRange), "auto_menu", "PointerList_AssignRange", GAME_MEMBER(PointerList_AssignRange)},
};
extern "C" const x32::Fn k3a_00A9D6C0 = GAME_MEMBER(function_A9D6C0); extern "C" void k3_00A9D6C0(x32::Cpu& c) { k3a_00A9D6C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
