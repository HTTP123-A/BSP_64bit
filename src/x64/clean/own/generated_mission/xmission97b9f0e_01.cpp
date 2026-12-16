// xmission97b9f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission97b9f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission97b9f0e {
namespace {
// 97B9F0
String* function_97B9F0(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::function_978EF0(advance(self, 8), arg2);
    return self;
}

// 97BA70
Object_3* function_97BA70(s32 arg1, s32 arg2, s32 arg3, Object_2* object, s32 arg5) {
    auto* allocate2 = as<Object_3>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_Tree_CopyConstruct(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 97C8A0
CommandEventSubscription* CommandEventSubscription_Construct(CommandEventSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_CommandEventSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->target = kTable_KillSubscription;
    auto* result2 = as<Object_10>(exe::function_96BA00());
    object2->field_4.address = addressOf(result2);
    result2->field_F = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_30;
    self->command = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object3->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->field_40;
    self->status = kTable_HitSubscription;
    auto* allocate182 = exe::RawTreeNode_Allocate18();
    object4->field_4.address = addressOf(allocate182);
    allocate182->field_15 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_97B9F0), "auto_mission", "function_97B9F0", GAME_MEMBER(function_97B9F0)},
    {EXE_ROW(fn::mission::function_97BA70), "auto_mission", "function_97BA70", GAME_STDCALL(function_97BA70)},
    {EXE_ROW(fn::mission::CommandEventSubscription_Construct), "auto_mission", "CommandEventSubscription_Construct", GAME_MEMBER(CommandEventSubscription_Construct)},
};
extern "C" const x32::Fn k3a_0097B9F0 = GAME_MEMBER(function_97B9F0); extern "C" void k3_0097B9F0(x32::Cpu& c) { k3a_0097B9F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
